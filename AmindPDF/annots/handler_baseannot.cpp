#include "pch.h"
#include "handler_baseannot.h"
#include "module_annots.h"
#include "../AmindPDF.h"		
#include "../PDSDK/include/ipdf_xml.h"
#include "annot_undo.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../dlgs_prompt.h"

int CAmdEdt_BaseAnnotSelectionHandler::m_nClipBoardFormatXML = 0;
float CAmdEdt_BaseAnnotSelectionHandler::m_fPasteOffsetX = 4.f;
float CAmdEdt_BaseAnnotSelectionHandler::m_fPasteOffsetY = 4.f;
CAmdEdt_BaseAnnotSelectionHandler::CAmdEdt_BaseAnnotSelectionHandler(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
	m_nClipBoardFormatXML = 0;

	
	
}
CAmdEdt_BaseAnnotSelectionHandler::~CAmdEdt_BaseAnnotSelectionHandler()
{

}

CStringA	CAmdEdt_BaseAnnotSelectionHandler::GetSelectionType()
{
	return "Annot";
}
BOOL CAmdEdt_BaseAnnotSelectionHandler::CanSelectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData) 
{ 
	return TRUE; 
}
void CAmdEdt_BaseAnnotSelectionHandler::DoSelectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData) {} BOOL CAmdEdt_BaseAnnotSelectionHandler::CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData) 
{ 
	return TRUE; 
}
void CAmdEdt_BaseAnnotSelectionHandler::DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	int nSels = pDocument->GetSelectionCount();
	if (nSels <= 0) {
		return;
	}


	
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	pDocument->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bModify) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
		dlg.DoModal();
		return;
	}

	pDocument->GetUndo()->BeginGroup(L"Delete Annots");

	BOOL bUpdate = FALSE;
	iAmdEdt_PageView* pView = NULL;
	for (int i = nSels-1; i >= 0; i--) {
		iAmdEdt_HandlerParam* pSelObj = pDocument->GetSelection(i);
		if (pSelObj) {
			CStringA csType = pSelObj->GetType();
			if (csType != "Annot") {
				continue;
			}

			iAmdEdt_PageView* pPageView = pSelObj->GetPageView();
			if (pPageView) {
				pView = pPageView;
				if (pPageView->GetAnnotList()) {
					IPDF_Annot* pAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					IPDF_Annot* pPopup = pAnnot->GetPopup();
					pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);

					CAmdEdt_AnnotUndo_Delete* pUndoItem = new CAmdEdt_AnnotUndo_Delete(pDocument, pPageView->GetPageViewIndex(),
						pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), pPopup ? pPopup->GetAnnotHandler() : NULL);
					pDocument->GetUndo()->AddItem(pUndoItem);

					pPageView->ClosePopup();
					




					{
						iAmdEdt_AnnotHandler* pAnnHandler = theApp.GetAnnotHandler(pSelObj);
						if (pAnnHandler) {
							pAnnHandler->OnAnnotRemoved(pPageView, pAnnot);
						}
						else {
							pPageView->ClosePopupTip(pAnnot);
						}
					}
					pPageView->GetAnnotList()->RemoveAnnot(pAnnot);
					if (pPopup) {
						pPageView->GetAnnotList()->RemoveAnnot(pPopup);
					}
					pDocument->RemoveSelection(pSelObj);
					bUpdate = TRUE;


					
				}
			}

			
		}
	}
	pDocument->GetUndo()->EndGroup();
	if (pView && bUpdate) {
		DWORD dwFlag = pView->GetModifyFlags();
		pView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
		pDocument->SetChanged(TRUE);
		pView->GetContainView()->InvalidateView();

		pView->GetContainView()->SetDemoAnnot(NULL, NULL, TRUE);
	}
}

BOOL CAmdEdt_BaseAnnotSelectionHandler::XML2Clipboard(LPBYTE pData, DWORD nLen)
{
	CWnd* pMainFrame = AfxGetMainWnd();
	if (NULL == pMainFrame) {
		return FALSE;
	}
	if (!::OpenClipboard(pMainFrame->GetSafeHwnd()))
		return FALSE;
	if (0 == m_nClipBoardFormatXML) {
		m_nClipBoardFormatXML = ::RegisterClipboardFormat(L"AmindPDFXML");
		if (0 == m_nClipBoardFormatXML) {
			::CloseClipboard();
			return FALSE;
		}
	}

	if (!::EmptyClipboard()) {
		::CloseClipboard();
		return FALSE;
	}

	HANDLE hGlobalMemory = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT | GMEM_ZEROINIT, nLen + 1);
	LPBYTE lpGlobalMemory = (LPBYTE)::GlobalLock(hGlobalMemory);

	
	for (int i = 0; i < nLen; i++) {
		*lpGlobalMemory++ = *pData++;
	}
	::GlobalUnlock(hGlobalMemory);
	::SetClipboardData(m_nClipBoardFormatXML, hGlobalMemory);
	::CloseClipboard();
	return TRUE;
}
iAmd_XmlElement* CAmdEdt_BaseAnnotSelectionHandler::GetClipboardXML()
{
	iAmd_XmlElement* pRoot = NULL;
	if (0 == m_nClipBoardFormatXML) {
		return NULL;
	}
	CWnd* pMainFrame = AfxGetMainWnd();
	if (NULL == pMainFrame) {
		return NULL;
	}
	if (!::OpenClipboard(pMainFrame->GetSafeHwnd()))
		return FALSE;

	HANDLE hClipMemory = ::GetClipboardData(m_nClipBoardFormatXML);
	DWORD dwLen = ::GlobalSize(hClipMemory);
	LPBYTE lpClipMemory = (LPBYTE)::GlobalLock(hClipMemory);
	::GlobalUnlock(hClipMemory);

	pRoot = PDSDK_ParseXmlFromBuf(lpClipMemory, dwLen);

	::CloseClipboard();
	return pRoot;
}

BOOL CAmdEdt_BaseAnnotSelectionHandler::CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{ 
	int nSels = pDocument->GetSelectionCount();
	if (nSels <= 0) {
		return FALSE;
	}
	iAmdEdt_HandlerParam* pSelObj = pDocument->GetSelection(0);
	if (pSelObj) {
		CStringA csType = pSelObj->GetType();
		if (csType == "Annot") {
			return TRUE;
		}
	}
	return FALSE; 
}

void CAmdEdt_BaseAnnotSelectionHandler::CopyOrCout(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, BOOL bCut)
{
	iAmd_XmlElement* pRoot = PDSDK_NewXmlElement("", "Annots");
	int nSels = pDocument->GetSelectionCount();
	
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_HandlerParam* pSelObj = pDocument->GetSelection(i);
		if (pSelObj) {
			CStringA csType = pSelObj->GetType();
			if (csType != "Annot") {
				continue;
			}

			
			IPDF_Annot* pAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
			if (pAnnot) {
				CStringA csAnnotType = pSelObj->GetSelectionType();
				iAmd_XmlElement* pAnnotXML = pAnnot->ToXML();
				if (pAnnotXML) {
					int index = -1;
					iAmdEdt_PageView* pPageView = pDocument->GetCurPageView(&index);
					if (pPageView ) {
						if (index >= 0) {
							pAnnotXML->SetAttrValueInt("PageIndex", index);
						}
						pAnnotXML->SetAttrValueFloat("PageWidth", pPageView->GetPDPage()->GetWidth());
						pAnnotXML->SetAttrValueFloat("PageHeight", pPageView->GetPDPage()->GetHeight());

					}
					pRoot->AddChildElement(pAnnotXML);
					
					IPDF_Annot* pPopup = pAnnot->GetPopup();
					if (pPopup) {
						iAmd_XmlElement* pPopupXML = pPopup->ToXML();
						if (pPageView) {
							if (index >= 0) {
								pPopupXML->SetAttrValueInt("PageIndex", index);
							}
							pPopupXML->SetAttrValueFloat("PageWidth", pPageView->GetPDPage()->GetWidth());
							pPopupXML->SetAttrValueFloat("PageHeight", pPageView->GetPDPage()->GetHeight());
						}
						pRoot->AddChildElement(pPopupXML);
					}
				}
			}

		}
	}

	if (pRoot->CountChildren() == 0) {
		pRoot->Release();
		return;
	}
	
	int nLen = pRoot->OutputStream(NULL, -1);
	BYTE* pData = new BYTE[nLen];
	memset(pData, 0, nLen * sizeof(BYTE));
	pRoot->OutputStream(pData, nLen);
	XML2Clipboard(pData, nLen);

	
	

	if (bCut) {
		DoDelete(pDocument, pSelData);
	}

	m_fPasteOffsetX = 4.f;
	m_fPasteOffsetY = 4.f;
}
void CAmdEdt_BaseAnnotSelectionHandler::DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	CopyOrCout(pDocument, pSelData, FALSE);
}
BOOL CAmdEdt_BaseAnnotSelectionHandler::CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{ 
	return CanCopy(pDocument, pSelData);
}
void CAmdEdt_BaseAnnotSelectionHandler::DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{
	CopyOrCout(pDocument, pSelData, TRUE);
}
BOOL CAmdEdt_BaseAnnotSelectionHandler::CanPaste(iAmdEdt_Document* pDocument)
{ 
	unsigned int per = pDocument->GetPDDoc()->GetPermission();
	if (USER_PERM_ANNOT_FORM != (per & USER_PERM_ANNOT_FORM)) {
		return FALSE;
	}
	return TRUE;
}
CStringA CAmdEdt_BaseAnnotSelectionHandler::GenerateSelectionSubType(int nType)
{
	CStringA csType = "";
	switch (nType)
	{
	case ANNOT_TYPE_TEXT:
		csType += "Annot_StickNote";
		break;
	case ANNOT_TYPE_LINK:
		csType += "Annot_Link";
		break;
	case ANNOT_TYPE_FREETEXT:
		csType += "Annot_FreeText";
		break;
	case ANNOT_TYPE_LINE:
		csType += "Annot_Line";
		break;
	case ANNOT_TYPE_SQUARE:
		csType += "Annot_Rect";
		break;
	case ANNOT_TYPE_CIRCLE:
		csType += "Annot_Ellipse";
		break;
	case ANNOT_TYPE_POLYGON:
		csType += "Annot_Polygon";
		break;
	case ANNOT_TYPE_POLYLINE:
		csType += "Annot_Polyline";
		break;
	case ANNOT_TYPE_INK:
		csType += "Annot_Ink";
		break;
	case ANNOT_TYPE_HIGHLIGHT:
	case ANNOT_TYPE_UNDERLINE:
	case ANNOT_TYPE_SQUIGGLY:
	case ANNOT_TYPE_CARET:
		csType += "Comment";
		break;
	default:
		break;
	}
	return csType;
}

void CAmdEdt_BaseAnnotSelectionHandler::DoPaste(iAmdEdt_Document* pDocument)
{
	pDocument->ClearSelection();

	iAmd_XmlElement* pRoot = GetClipboardXML();
	if (pRoot) {
		pDocument->GetUndo()->BeginGroup(L"Paste Annots");
	BOOL bUpdaetView = FALSE;
		int nChilds = pRoot->CountChildren();
		for (int i = 0; i < nChilds; i= i+2) {
			iAmd_XmlElement* pChild = pRoot->GetElement(i);
			if (pChild) {
				float width = pChild->GetAttrFloat("PageWidth");
				float height = pChild->GetAttrFloat("PageHeight");
				IPDF_Annot* pAnnot = PDSDK_NewAnnotFromXML(pChild, pDocument->GetPDDoc());
				if (pAnnot) {
					if (pDocument->GetCurPageView()) {
						float cur_width = pDocument->GetCurPageView()->GetPDPage()->GetWidth();
						float cur_height = pDocument->GetCurPageView()->GetPDPage()->GetHeight();
						float dy = cur_height - height;


						IPDF_AnnotList* pAnnots = pDocument->GetCurPageView()->GetAnnotList();
						if (pAnnots){
							pAnnots->AddAnnot(pAnnot);
							
							pDocument->GetCurPageView()->GetContainView()->OnAddAnnot(pDocument->GetCurPageView(), pAnnot);
							
							
							pAnnot->Move(m_fPasteOffsetX, m_fPasteOffsetY+dy);
							

							int nType = pAnnot->GetType();
							CAmdEdt_AnnotHandlerParam param(pAnnot, pDocument->GetCurPageView());
							CStringA csType = GenerateSelectionSubType(nType);
							param.SetSelType(csType);
							pDocument->AddSelection(&param);
							bUpdaetView = TRUE;

							

						}
						
						IPDF_Annot* pPopup = NULL;
						if (i + 1 < nChilds) {
							iAmd_XmlElement* pChild2 = pRoot->GetElement(i + 1);
							pPopup = PDSDK_NewAnnotFromXML(pChild2, pDocument->GetPDDoc());
							pAnnots->AddAnnot(pPopup);
							pAnnot->SetPopup(pPopup);

							pPopup->Move(m_fPasteOffsetX, m_fPasteOffsetY + dy);
						}
						CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pDocument, pDocument->GetCurPageView()->GetPageViewIndex(),
							pDocument->GetCurPageView()->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), pPopup ? pPopup->GetAnnotHandler() : NULL);
						pDocument->GetUndo()->AddItem(pUndoItem);
					}

					
					
				}
			}
		}
		m_fPasteOffsetX += 4.f;
		m_fPasteOffsetY -= 4.f;

		pRoot->Release();
		pDocument->GetUndo()->EndGroup();

		if (bUpdaetView) {
			pDocument->GetCurPageView()->GetContainView()->InvalidateView();
		}
	}
	
	
}
BOOL CAmdEdt_BaseAnnotSelectionHandler::CanOtherPaste(iAmdEdt_Document* pDocument)
{ 
	return FALSE; 
}
void* CAmdEdt_BaseAnnotSelectionHandler::RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData)
{ return NULL; }
void* CAmdEdt_BaseAnnotSelectionHandler::AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData)
{ return NULL; }
BOOL CAmdEdt_BaseAnnotSelectionHandler::Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{ 
	if (nKeyCode == VK_DELETE) {
		DoDelete(pDocument, pSelData);
		return TRUE;
	}

	pDocument->GetUndo()->BeginGroup(L"Move Annots");
BOOL bRet = FALSE;
	int nSels = pDocument->GetSelectionCount();
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_HandlerParam* pSelObj = pDocument->GetSelection(i);
		if (pSelObj) {
			CStringA csType = pSelObj->GetType();
			if (csType != "Annot") {
				continue;
			}

			
			IPDF_Annot* pAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
			if (pAnnot) {
				if (nKeyCode == VK_UP || nKeyCode == VK_DOWN
					|| nKeyCode == VK_PRIOR || nKeyCode == VK_NEXT
					|| nKeyCode == VK_LEFT || nKeyCode == VK_RIGHT) {
					iAmdEdt_PageView* pPageView = pDocument->GetCurPageView();
					if (NULL == pPageView) {
						continue;
					}

					CAmdEdt_AnnotUndo_Move* pUndoItem = new CAmdEdt_AnnotUndo_Move(pDocument, pPageView->GetPageViewIndex(),
						pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), NULL);
					PDSDK_FloatRect rcOrg = pAnnot->GetRect();
					switch (nKeyCode) {
						
						

					case VK_UP:
					{
						pAnnot->Move(0, 1.f);
						pUndoItem->m_dy = 1.f;
						
					}
					break;
					case VK_DOWN:
					case VK_PRIOR:
					case VK_NEXT:
					{
						pAnnot->Move(0, -1.f);
						pUndoItem->m_dy = -1.f;
					}
					break;
					case VK_LEFT:
					{
						pAnnot->Move(-1.f, 0);
						pUndoItem->m_dx = -1.f;
					}
					break;
					case VK_RIGHT:
					{
						pAnnot->Move(1.f, 0);
						pUndoItem->m_dx = 1.f;
					}
					break;
					default:
						break;
					}

					pDocument->GetUndo()->AddItem(pUndoItem);

					CRect rcAnnot;
					pPageView->PDFToView(rcOrg, rcAnnot);
					PDSDK_FloatRect rcCur = pAnnot->GetRect();
					CRect rcCurAnnot;
					pPageView->PDFToView(rcCur, rcCurAnnot);
					CRect rcInv;
					rcInv.UnionRect(rcCurAnnot, rcAnnot);
					rcInv.InflateRect(10, 10);
					pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);
					bRet = TRUE;
				}
			}
		}
	}
	pDocument->GetUndo()->EndGroup();
	return bRet;
}
BOOL CAmdEdt_BaseAnnotSelectionHandler::Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags)
{ return FALSE; }
BOOL CAmdEdt_BaseAnnotSelectionHandler::Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags)
{ return FALSE; }
BOOL CAmdEdt_BaseAnnotSelectionHandler::Selection_MouseWheel(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* pSelData, UINT nFlags, const CPoint& point)
{ return FALSE; }
void CAmdEdt_BaseAnnotSelectionHandler::DoDeselectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{}
BOOL CAmdEdt_BaseAnnotSelectionHandler::CanDeselectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData)
{ return FALSE; }