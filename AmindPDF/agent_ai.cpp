#include "pch.h"
#include "agent_ai.h"
#include "dlg_pdfagent.h"
#include "MultipleDlg.h"
#include "AmindPDF.h"
#include "AmindPDFView.h"
#include "showview.h"
#include "pdfview.h"
#include "MainFrm.h"
#include "AmindPDFDoc.h"
#include "pdfnavpanel.h"
#include "navviews/searchview.h"
#include "navviews/pagethumbview.h"
#include "Amd_Language.h"
#include "PasswordProtectionDlg.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "PasswordSaveHintDlg.h"
#include "Utilities.h"
#include "internalSDK/iAmdEdt_PageView.h"
#include "Amd_PageViewImpl.h"
#include "annots/tool_stamp.h"
#include "sign/sign_place_tool.h"
#include "resource.h"
#include "rightpanel/AmdEdt_AiChatView.h"


static CString _AiResultMsg(const wchar_t* en, const wchar_t* cn)
{
	return CString(en);
}



static CString _AiFileMissing(const CString& csPath)
{
	CString s; s.Format(L"File not found: %s", (LPCTSTR)csPath); return s;
}


static CString _AiNoMatch(const CString& csKey)
{
	CString s; s.Format(L"No matches found for \"%s\".", (LPCTSTR)csKey); return s;
}





CAmdEdt_AiAgent::CAmdEdt_AiAgent()
{

}
CAmdEdt_AiAgent::~CAmdEdt_AiAgent()
{

}
struct _JOBITEM;
typedef BOOL(*ParseFunc)(void*, _CmdItem* pItem);
struct _JOBITEM {
	LPCSTR csOpName;
	ParseFunc pFunc;
};
BOOL DoOpen(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoGotoPage(pItem);
}
BOOL DoSearch(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoSearch(pItem);
}
BOOL DoAdvSearch(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoAdvSearch(pItem);
}
BOOL DoReplace(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoReplace(pItem);
}
BOOL DoEdit(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoEdit(pItem);
}
BOOL DoAddBlankPage(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoBlankPage(pItem);
}
BOOL DoConvert(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoConvert(pItem);
}
BOOL DoDeletePages(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoDelPage(pItem);
}
BOOL DoExtactPages(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoExtractPage(pItem);
}
BOOL DoMovePages(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoMovePage(pItem);
}
BOOL DoRotatePages(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRotatePage(pItem);
}
BOOL DoInsertPages(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoInsertPage(pItem);
}
BOOL DoReplacePages(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRepalcePage(pItem);
}
BOOL DoAddBackground(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoAddBackground(pItem);
}
BOOL DoModifyBackground(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoUpdateBackground(pItem);
}
BOOL DoRemoveBackgound(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRemoveBackground(pItem);
}
BOOL DoAddWatermark(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoAddWatermark(pItem);
}
BOOL DoEditWatermark(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoUpdateWatermark(pItem);
}
BOOL DoRemoveWatermark(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRemoveWatermark(pItem);
}
BOOL DoAddHeaderFooter(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoAddHF(pItem);
}
BOOL DoModifyHeaderFooter(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoUpdateHF(pItem);
}
BOOL DoRemoveHeaderFooter(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRemoveHF(pItem);
}
BOOL DoAddBates(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoAddBates(pItem);
}
BOOL DoRemoveBates(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRemoveBates(pItem);
}
BOOL DoAddPwd(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoAddPwd(pItem);
}
BOOL DoRemovePwd(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRemovePwd(pItem);
}
BOOL DoModifyPwd(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoModifyPwd(pItem);
}
BOOL DoSetPermission(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoSetPerm(pItem);
}
BOOL DoRemovePermisssion(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRemovePerm(pItem);
}
BOOL DoRedact(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRedact(pItem);
}
BOOL DoSave(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoSave(pItem);
}
BOOL DoSaveAs(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoSaveAs(pItem);
}
BOOL DoSplitPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoSplit(pItem);
}
BOOL DoCombinPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoCombin(pItem);
}
BOOL DoExportImgs(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoExportImg(pItem);
}
BOOL DoRemoveImgs(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoRemoveImg(pItem);
}
BOOL DoTranslatePDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p= (CAmdEdt_AiAgent*) pAgent; 
	if (NULL == p) { 
		return FALSE;
	}
	return p->DoTranslatePDF(pItem);
}
BOOL DoSummarizePDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoSummarizePDF(pItem);
}
BOOL DoMindmapPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoMindmapPDF(pItem);
}
BOOL DoChatPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoChatPDF(pItem);
}
BOOL DoOCRPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoOCRPDF(pItem);
}
BOOL DoDoubleLayerPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoDoubleLayerPDF(pItem);
}
BOOL DoCompressPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoCompressPDF(pItem);
}
BOOL DoComparePDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoComparePDF(pItem);
}
BOOL DoSignPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoSignPDF(pItem);
}
BOOL DoDigitalSignPDF(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoDigitalSignPDF(pItem);
}
BOOL DoAddStamp(void* pAgent, _CmdItem* pItem)
{
	CAmdEdt_AiAgent* p = (CAmdEdt_AiAgent*)pAgent;
	if (NULL == p) return FALSE;
	return p->DoAddStamp(pItem);
}
static _JOBITEM arrJobMap[] = {
	{"open", &DoOpen},
	{"search", &DoSearch},
	{"advancedSearch", &DoAdvSearch},
	{"replace", &DoReplace},
	{"edit", &DoEdit},
	{"addBlankPage", &DoAddBlankPage},
	{"convert", &DoConvert},
	{"deletePage", &DoDeletePages},
	{"extractPage", &DoExtactPages},
	{"movePage", &DoMovePages},
	{"rotatePage", &DoRotatePages},
	{"insertPage", &DoInsertPages},
	{"replacePage", &DoReplacePages},
	{"addBackground", &DoAddBackground},
	{"modifyBackground", &DoModifyBackground},
	{"removeBackground", &DoRemoveBackgound},
	{"addWatermark", &DoAddWatermark},
	{"modifyWatermark", &DoEditWatermark},
	{"removeWatermark", &DoRemoveWatermark},
	{"addHeaderFooter", &DoAddHeaderFooter},
	{"modifyHeaderFooter", &DoModifyHeaderFooter},
	{"removeHeaderFooter", &DoRemoveHeaderFooter},
	{"addBatesNumber", &DoAddBates},
	{"removeBatesNumber", &DoRemoveBates},
	{"addPassword", &DoAddPwd},
	{"remvoePassword", &DoRemovePwd},
	{"modifyPassword", &DoModifyPwd},
	{"setPermission", &DoSetPermission},
	{"modifyPermission", &DoSetPermission},
	{"removePermission", &DoRemovePermisssion},
	{"setCipherText", &DoRedact},
	{"saveFile", &DoSave},
	{"exportFile", &DoSaveAs},
	{"splitPDF", &DoSplitPDF},
	{"mergePDF", &DoCombinPDF},
	{"exportImages", &DoExportImgs},
	{"removeImages", &DoRemoveImgs},
	{"translatePDF", &DoTranslatePDF},
	{"summarizePDF", &DoSummarizePDF},
	{"mindmapPDF", &DoMindmapPDF},
	{"chatPDF", &DoChatPDF},
	{"ocrPDF", &DoOCRPDF},
	{"doubleLayerPDF", &DoDoubleLayerPDF},
	{"compressPDF", &DoCompressPDF},
	{"comparePDF", &DoComparePDF},
	{"signPDF", &DoSignPDF},
	{"digitalSignPDF", &DoDigitalSignPDF},
	{"addStamp", &DoAddStamp}
};

BOOL CAmdEdt_AiAgent::DoJob(_CmdItem* pCmdItem)
{
	int nItems = sizeof(arrJobMap) / sizeof(_JOBITEM);
	for (int i = 0; i < nItems; i++) {
		if (pCmdItem->m_csCmdName.Compare(arrJobMap[i].csOpName) == 0) {
			return arrJobMap[i].pFunc(this, pCmdItem);
		}
	}
	return FALSE;
}


BOOL CAmdEdt_AiAgent::DoGotoPage(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmdEdt_PDFView* pView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	if (pView) {
		if (pCmdItem->m_nCoverPage >= 0) {
			pView->SetCoverPage(pCmdItem->m_nCoverPage);
		}
		if (pCmdItem->m_iPage >= 0 && pView->GetCurPageView() != pCmdItem->m_iPage){
			pView->GotoPage(pCmdItem->m_iPage);
		}
		int nFacing = 1;
		if (pCmdItem->m_nDisplayMode > 0 && pCmdItem->m_nDisplayMode != pView->GetLayoutShowMode(nFacing)) {
			pView->ChangeShowMode(pCmdItem->m_nDisplayMode, 2);
		}
		if (pCmdItem->m_nZoomMode > 0) {
			if (pCmdItem->m_nZoomMode != pView->GetZoomMode()) {
				pView->ZoomTo((_ZOOMMODE)pCmdItem->m_nZoomMode, 1.0f);
			}
		}
		else {
			if (pCmdItem->m_fZoomFactor > 0.f && pCmdItem->m_fZoomFactor != pView->GetZoomFactor()) {
				pView->ZoomTo(ZOOM_MODE_ACTUAL_SCALE, pCmdItem->m_fZoomFactor);
			}
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoSearch(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pMFrm->GetCurActiveAmdView()->GetPDFView()->GetParent();
	CAmdEdt_NavPanelView* pNavView = pShowView->GetNavPanelView();
	pNavView->DoSearch(pCmdItem->m_csFindWhat);
	int nHits = pNavView->GetSearchResultCount(1200);
	if (nHits == 0) {
		SetResultMsg(_AiNoMatch(pCmdItem->m_csFindWhat));
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoAdvSearch(_CmdItem* pCmdItem){
	

		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pMFrm->GetCurActiveAmdView()->GetPDFView()->GetParent();
		CAmdEdt_NavPanelView* pNavView = pShowView->GetNavPanelView();
		CString csFolder;
		if (pCmdItem->m_arrSrcPDF.GetSize() > 0) {
			csFolder = pCmdItem->m_arrSrcPDF.GetAt(0);
		}
		BOOL bCurDoc = FALSE;
		if (csFolder.IsEmpty()) {
			if (!pCmdItem->m_bAllOpenedDoc) {
				bCurDoc = TRUE;
			}
		}
		pNavView->DoAdvSearch(pCmdItem->m_csFindWhat, bCurDoc, pCmdItem->m_bAllOpenedDoc, csFolder);
		return TRUE;

}
BOOL CAmdEdt_AiAgent::DoReplace(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pMFrm->GetCurActiveAmdView()->GetPDFView()->GetParent();
	CAmdEdt_NavPanelView* pNavView = pShowView->GetNavPanelView();
	pNavView->DoReplace(pCmdItem->m_csFindWhat, pCmdItem->m_csReplace);
	int nReplaced = pNavView->GetReplaceCount();
	if (nReplaced == 0) {
		SetResultMsg(_AiNoMatch(pCmdItem->m_csFindWhat));
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoEdit(_CmdItem* pCmdItem){

	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pMFrm->GetCurActiveAmdView()->GetPDFView()->GetParent();
	if (pShowView) {
		CAmdEdt_NavPanelView* pNavView = pShowView->GetNavPanelView();
		if (pNavView) {
			unsigned int clr = COLOR_ARGB_MAKE(0,
				COLOR_GetRValue(pCmdItem->m_clrText),
				COLOR_GetGValue(pCmdItem->m_clrText),
				COLOR_GetBValue(pCmdItem->m_clrText));
			pNavView->SetFontInfo(pCmdItem->m_csFont, pCmdItem->m_nFontSize, clr,
				pCmdItem->m_nBold, pCmdItem->m_nItalic);
			pNavView->DoReplace(pCmdItem->m_csFindWhat, pCmdItem->m_csReplace);
		}
	}
	
	return TRUE;

}
BOOL CAmdEdt_AiAgent::DoBlankPage(_CmdItem* pCmdItem){
	
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmdEdt_PDFView* pView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	if (pView) {
		CAmindPDFDoc* pDoc = pView->GetAmdEdtDoc();
		if (pDoc) {
			IPDF_Document* pPDDoc = PDSDK_NewDocument();
			if (pPDDoc) {
				pPDDoc->NewBlankDoc(pCmdItem->m_fPageWidth, pCmdItem->m_fPageHeight, pCmdItem->m_nDestPageNum);
				CUIntArray arrSrcs;
				int nPages = pPDDoc->GetPageCount();
				for (int i = 0; i < nPages; i++) {
					arrSrcs.Add(i);
				}
				int iInsertAt = pCmdItem->m_iInsertAt;
				if (iInsertAt < 0) {
					iInsertAt = pDoc->GetPageCount();
				}
				pDoc->InsertPages(iInsertAt, pPDDoc, arrSrcs);

				PDSDK_ReleaseDocument(pPDDoc);
				
				int nFacing = 1;
				pView->GetLayoutShowMode(nFacing);
				pView->ChangeShowMode(PDF_ZOOMEMODE_FIT_PAGE, nFacing);
				pView->GotoPage(iInsertAt);
			}
		}
		
	}
	return TRUE;
}
struct _ConvTypeItem {
	LPCWSTR m_csDest;
	LPCWSTR m_csExt;
	LPCWSTR m_csOp;
	int m_nBatchType;
	UINT m_uTitleID;
};
static _ConvTypeItem arrConvTypes[] = {
	{L"ppt", L".pptx",  L"pdf-to-ppt", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2PPT},
	{L"word", L".docx", L"pdf-to-word", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2WORD},
	{L"excel", L".xlsx", L"pdf-to-excel", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2EXCEL},
	{L"png", L".png", L"pdf-to-png", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2PNG},
	{L"jpg", L".jpg", L"pdf-to-jpg", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2JPG},
	{L"bitmap", L".bmp", L"pdf-to-jpg", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2BMP},
	{L"gif", L".gif", L"pdf-to-jpg", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2GIF},
	{L"tiff", L".tiff", L"pdf-to-jpg", TYPE_BATCH_CONV, IDS_TASK_TITLE_PDF2TIFF}
};
static int _ChangeConvType(const CString& csDest, UINT& uTitleID, CString& csExt, CString& csOp) {
	int n = sizeof(arrConvTypes) / sizeof(_ConvTypeItem);
	for (int i = 0; i < n; i++) {
		if (csDest.CompareNoCase(arrConvTypes[i].m_csDest) == 0) {
			uTitleID = arrConvTypes[i].m_uTitleID;;
			csExt = arrConvTypes[i].m_csExt;
			csOp = arrConvTypes[i].m_csOp;
			return arrConvTypes[i].m_nBatchType;
		}
	}
	return 0;
}
BOOL CAmdEdt_AiAgent::DoConvert(_CmdItem* pCmdItem){
	for (int i = 0; i < pCmdItem->m_arrSrcPDF.GetSize(); i++) {
		CString csSrc = pCmdItem->m_arrSrcPDF[i];
		if (!csSrc.IsEmpty() && GetFileAttributes((LPCTSTR)csSrc) == INVALID_FILE_ATTRIBUTES) {
			SetResultMsg(_AiFileMissing(csSrc));
			return FALSE;
		}
	}
	if (pCmdItem->m_arrSrcPDF.GetSize() > 0) {
		int nType = 0;
		UINT uID = 0;
		CString csExt;
		CString csOp;
		nType = _ChangeConvType(pCmdItem->m_csDest, uID, csExt, csOp);
		CMultiplDlg dlg;
		dlg.m_nBatchType = nType;
		dlg.m_csOp = csOp;
		dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uID);
		dlg.m_csTitle = dlg.m_csOpTitle;
		dlg.m_csDestExt = csExt;
		dlg.SetAutoInfo(pCmdItem->m_arrSrcPDF, pCmdItem->m_csSavePath,
			pCmdItem->m_bIntoOnePDF, pCmdItem->m_bSameAsSrcFolder, L"pdf");
		dlg.DoModal();
	}
	else {
		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
		if (pView) {
			if (pCmdItem->m_csDest.CompareNoCase(L"word") == 0) {
				pView->OnPDF2Word();
			}else if (pCmdItem->m_csDest.CompareNoCase(L"ppt") == 0) {
				pView->OnPDF2PPT();
			}else if (pCmdItem->m_csDest.CompareNoCase(L"excel") == 0) {
				pView->OnPDF2Excel();
			}else if (pCmdItem->m_csDest.CompareNoCase(L"png") == 0) {
				pView->OnPDF2Png();
			}else if (pCmdItem->m_csDest.CompareNoCase(L"jpg") == 0) {
				pView->OnPDF2Jpeg();
			}
			else if (pCmdItem->m_csDest.CompareNoCase(L"bitmap") == 0) {
				pView->OnPDF2Bmp();
			}
			else if (pCmdItem->m_csDest.CompareNoCase(L"tiff") == 0) {
				pView->OnPDF2Tiff();
			}
			else if (pCmdItem->m_csDest.CompareNoCase(L"gif") == 0) {
				pView->OnPDF2Gif();
			}
		}
	}
	
	return TRUE;
}

static void _GetSelRangeNodeFromString(const CString& csRange, CUIntArray& arrStarts, CUIntArray& arrCounts) {
	int nPos = csRange.Find(L',');

	int nStart = -1;
	while (nPos > 0) {
		CString csSub = csRange.Mid(nStart + 1, nPos - nStart - 1);
		nStart = nPos;

		int nSep = csSub.Find(L'-');
		if (nSep > 0) {
			int iStart = _wtoi(csSub.Left(nSep));
			int iEnd = _wtoi(csSub.Right(csSub.GetLength() - nSep - 1));
			int nCount = iEnd - iStart + 1;
			arrStarts.Add(iStart - 1);
			arrCounts.Add(nCount);
		}
		else {
			int iStart = _wtoi(csSub);
			arrStarts.Add(iStart - 1);
			arrCounts.Add(1);
			
		}
		if (nStart + 1 >= csRange.GetLength()) {

			break;
		}
		else {
			nPos = csRange.Find(L',', nStart + 1);
		}

	}
}






static IPDF_Font* _AddDesignerFont(CAmindPDFDoc* pDoc, const CString& csFontName, int charset)
{
	if (pDoc == NULL || pDoc->GetPDDoc() == NULL) {
		return NULL;
	}
	iAmdEdt_FontMapper* pMapper = theApp.GetFontMapper();
	if (pMapper == NULL) {
		return NULL;
	}
	int iFont = pMapper->FindFont(csFontName);
	if (iFont <= 0) {
		iFont = pMapper->FindFont(charset);
	}
	if (iFont <= 0) {
		iFont = pMapper->FindFont(pMapper->GetDefualtFontName());
	}
	IPDF_Font* pFont = NULL;
	if (iFont >= 0) {
		LOGFONTW* pInfo = pMapper->GetFontInfo(iFont);
		if (pInfo != NULL) {
			pFont = pDoc->GetPDDoc()->AddWinFont(pInfo, 0, TRUE);
		}
	}
	if (pFont == NULL) {
		
		LOGFONTW lf;
		memset(&lf, 0, sizeof(lf));
		lf.lfHeight = -20;
		lf.lfCharSet = DEFAULT_CHARSET;
		lstrcpynW(lf.lfFaceName, L"Arial", LF_FACESIZE);
		pFont = pDoc->GetPDDoc()->AddWinFont(&lf, 0, TRUE);
	}
	return pFont;
}

BOOL CAmdEdt_AiAgent::DoDelPage(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);

	int nNode = arrStarts.GetSize();
	if (nNode <= 0) {
		return FALSE;
	}
	pDoc->GetUndo()->BeginGroup(L"Delete Pages");
	if (arrStarts[0]<0) {
		pDoc->DeletePages(0, pDoc->GetPageCount());
	}
	else {
		int nDels = 0;
		for (int i = 0; i < nNode; i++) {
			int start = arrStarts[i];
			int count = arrCounts[i];

			pDoc->DeletePages(start - nDels, count);
			nDels += count;
		}
	}
	
	
	pDoc->SetChanged(TRUE);

	pDoc->GetUndo()->EndGroup();
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoExtractPage(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
	
	CUIntArray arrSrcPages;
	int nSels = arrStarts.GetSize();
	if (nSels <= 0) {
		return FALSE;
	}
	if (arrStarts[0] < 0) {
		for (int j = 0; j < pDoc->GetPageCount(); j++) {
			arrSrcPages.Add(j);
		}
	}
	else {
		for (int i = 0; i < nSels; i++) {
			int iStart = arrStarts[i];
			int nCount = arrCounts[i];
			for (int j = 0; j < nCount; j++) {
				int iPage = iStart + j;
				if (1 == pCmdItem->m_nOddEven) {
					if (iPage % 2 == 0) {
						arrSrcPages.Add(iPage);
					}
				}
				else if (2 == pCmdItem->m_nOddEven) {
					if (iPage % 2 != 0) {
						arrSrcPages.Add(iPage);
					}
				}
				else {
					arrSrcPages.Add(iPage);
				}

			}
		}
	}
	
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	pPDDoc->NewBlankDoc(1, 1, 0);
	if (pDoc->ExtractPages(arrSrcPages, pPDDoc)) {
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNTITLED);
		iAmdEdt_Document* pAmdDoc = theApp.OpenMemDoc(pPDDoc, csTitle);
		pAmdDoc->SetChanged(TRUE);

	}
	else {
		PDSDK_ReleaseDocument(pPDDoc);
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoMovePage(_CmdItem* pCmdItem){
	return FALSE;
}
BOOL CAmdEdt_AiAgent::DoRotatePage(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();

	CUIntArray arrStarts;
	CUIntArray arrCounts;
	_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);

	int nNode = arrStarts.GetSize();
	if (nNode <= 0) {
		return FALSE;
	}
	pDoc->GetUndo()->BeginGroup(L"Rotate Pages");
	if (arrStarts[0] < 0) {
		for (int i = 0; i < pDoc->GetPageCount(); i++) {
			IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
			int nRoate = pPage->GetRotate();
			if (nRoate - 1 > 0) {
				nRoate = (nRoate - 1) % 4;
			}
			else {
				nRoate = nRoate - 1 + 4;
			}

			pDoc->RotatePage(i, nRoate);
		}
	}
	else {
		int nDels = 0;
		for (int i = 0; i < nNode; i++) {
			int start = arrStarts[i];
			int count = arrCounts[i];
			for (int j = 0; j < count; j++) {
				int iPage = start + j;
				IPDF_Page* pPage = pDoc->GetPageView(iPage)->GetPDPage();
				int nRoate = pPage->GetRotate();
				if (nRoate - 1 > 0) {
					nRoate = (nRoate - 1) % 4;
				}
				else {
					nRoate = nRoate - 1 + 4;
				}

				pDoc->RotatePage(iPage, nRoate);
			}
		}
	}
	
	
	pDoc->SetChanged(TRUE);

	pDoc->GetUndo()->EndGroup();
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoInsertPage(_CmdItem* pCmdItem){
	if (GetFileAttributes((LPCTSTR)pCmdItem->m_csInsertFrom) == INVALID_FILE_ATTRIBUTES) {
		SetResultMsg(_AiFileMissing(pCmdItem->m_csInsertFrom));
		return FALSE;
	}
	if (pCmdItem->m_csInsertFrom.IsEmpty()) {
		return FALSE;
	}
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();

	CUIntArray arrStarts;
	CUIntArray arrCounts;
	_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
	
	CString csFileName = pCmdItem->m_csInsertFrom;
	int nTimes = 0;
	int nRet = -1;
	IPDF_Document* pPDDoc = PDSDK_NewDocument();
	if (pPDDoc) {
		int iInsertAt = pCmdItem->m_iInsertAt;
		if (iInsertAt < 0) {
			iInsertAt = pDoc->GetPageCount();
		}

		nRet = pPDDoc->Open(csFileName);
		if (PDF_OPEN_ERROR_PASSWORD == nRet) {
			CString csTitle = csFileName;
			CString csFile = csFileName;
			int nPos2 = csFile.ReverseFind(L'\\');
			if (nPos2 > 0) {
				csTitle = csFile.Right(csFile.GetLength() - nPos2 - 1);
			}
			
			CPDFPT_DlgPassword dlg;
			dlg.Init(csFileName, csTitle, L"", L"");
			while (nTimes < 3) {
				if (IDOK == dlg.DoModal()) {
					CStringA csTemp = _UnicodeToUtf8(dlg.m_csPassword);
					pPDDoc->InputPassword(csTemp);
					nRet = pPDDoc->Open(csFileName, 0);
					if (nRet == PDF_OPEN_ERROR_SUCCESS) {
						break;
					}
				}
				else {
					pPDDoc->Close();
					PDSDK_ReleaseDocument(pPDDoc);
					pPDDoc = NULL;
					break;
				}
				++nTimes;
			}
			
		}
		
		int iStartPage = pCmdItem->m_iInsertAt;
		if (iStartPage < 0) {
			iStartPage = 0;
		}
		int iEndPage = iStartPage;
		
		if (PDF_OPEN_ERROR_SUCCESS == nRet) {
			CUIntArray arrSrcPages;
			if (arrCounts.GetSize() == 0) {
				for (int i = 0; i < pPDDoc->GetPageCount(); i++) {
					arrSrcPages.Add(i);
				}
			}
			else {
				int nSels = arrStarts.GetSize();
				for (int i = 0; i < nSels; i++) {
					int iStart = arrStarts[i];
					int nCount = arrCounts[i];
					for (int j = 0; j < nCount; j++) {
						int iPage = iStart + j;
						if (1 == pCmdItem->m_nOddEven) {
							if (iPage % 2 == 0) {
								arrSrcPages.Add(iPage);
							}
						}
						else if (2 == pCmdItem->m_nOddEven) {
							if (iPage % 2 != 0) {
								arrSrcPages.Add(iPage);
							}
						}
						else {
							arrSrcPages.Add(iPage);
						}

					}
				}
			}
			
				

			if (arrSrcPages.GetSize() == 0) {
				if (pPDDoc->GetPageCount() == 1) {
					arrSrcPages.Add(0);
				}
			}

			pDoc->InsertPages(iInsertAt, pPDDoc, arrSrcPages);
			pDoc->SetChanged(TRUE);
			pView->GetPDFView()->GotoPage(iInsertAt);

		}
		pPDDoc->Close();
		PDSDK_ReleaseDocument(pPDDoc);

		
	}
	return TRUE;
}
static BOOL _OpenPDFFile(IPDF_Document* pPDDoc, const CString& csFile) {
	BOOL ret = TRUE;
	if (pPDDoc) {
		int nTimes = 0;
		int n = pPDDoc->Open(csFile);
		if (PDF_OPEN_ERROR_PASSWORD == n) {
			CString csTitle = csFile;
			int nPos2 = csFile.ReverseFind(L'\\');
			if (nPos2 > 0) {
				csTitle = csFile.Right(csFile.GetLength() - nPos2 - 1);
			}
			CPDFPT_DlgPassword dlg;
			dlg.Init(csFile, csTitle, L"", L"");
			while (nTimes < 3) {
				if (IDOK == dlg.DoModal()) {
					CStringA csTemp = _UnicodeToUtf8(dlg.m_csPassword);
					pPDDoc->InputPassword(csTemp);
					int nRet = pPDDoc->Open(csFile, 0);
					if (nRet == PDF_OPEN_ERROR_SUCCESS) {
						ret = TRUE;
						break;
					}
				}
				else {
					pPDDoc->Close();
					PDSDK_ReleaseDocument(pPDDoc);
					pPDDoc = NULL;
					ret = FALSE;
					break;
				}
				nTimes++;
			}
		}
		else if (PDF_OPEN_ERROR_SUCCESS == n) {
			ret = TRUE;
		}
	}
	return ret;
}
BOOL CAmdEdt_AiAgent::DoRepalcePage(_CmdItem* pCmdItem){
	if (GetFileAttributes((LPCTSTR)pCmdItem->m_csInsertFrom) == INVALID_FILE_ATTRIBUTES) {
		SetResultMsg(_AiFileMissing(pCmdItem->m_csInsertFrom));
		return FALSE;
	}
	if (pCmdItem->m_csInsertFrom.IsEmpty()) {
		return FALSE;
	}
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();

	CUIntArray arrStarts;
	CUIntArray arrCounts;
	_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
	if (arrStarts.GetSize() == 0) {
		return FALSE;
	}
	int iStart = arrStarts[0];
	int iTo = iStart + arrCounts[0]-1;
	int nToPlaces = iTo - iStart + 1;

	CUIntArray arrSrcStarts;
	CUIntArray arrSrcCounts;
	_GetSelRangeNodeFromString(pCmdItem->m_csSrcPageRange, arrSrcStarts, arrSrcCounts);
	if (arrSrcStarts.GetSize() == 0) {
		return FALSE;
	}
	int nReplaceCount = nToPlaces;
	int iReplaceStart = arrSrcStarts[0];
	int iReplaceTo = iReplaceStart + arrSrcCounts[0]-1;
	int nReplaces = iReplaceTo - iReplaceStart + 1;

	IPDF_Document* pReplaceDoc = PDSDK_NewDocument();
	if (pReplaceDoc) {
		if (!_OpenPDFFile(pReplaceDoc, pCmdItem->m_csInsertFrom)) {
			PDSDK_ReleaseDocument(pReplaceDoc);
			return FALSE;
		}
	}
	pDoc->GetUndo()->BeginGroup(L"Replace Pages");

	if (nReplaces > nToPlaces) {
		
		int iInsertAt = iStart + nToPlaces;
		CUIntArray arrs;
		for (int i = 0; i < (nReplaces - nToPlaces); i++) {
			arrs.InsertAt(0, iReplaceTo + i);
		
		}
		if (arrs.GetSize() > 0) {
			pDoc->InsertPages(iInsertAt, pReplaceDoc, arrs);
		}

	}
	else if (nReplaces < nToPlaces) {
		nReplaceCount = nReplaces;
	}
	CUIntArray arrs;
	for (int i = 0; i < nReplaceCount; i++) {
		arrs.Add(iReplaceStart + i);
	}

	pDoc->ReplacePages(iStart, pReplaceDoc, arrs);
	pDoc->GetUndo()->EndGroup();
	pReplaceDoc->Close();
	PDSDK_ReleaseDocument(pReplaceDoc);

	pDoc->SetChanged(TRUE);
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoAddBackground(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	float scale = 0; float rotate = 0; float opacity = 0;
	pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
	opacity = pCmdItem->m_fOpacity;
	pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, scale, rotate, opacity);
	if (pCmdItem->m_nSrcType == 1) {
		pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BACKGROUND, pCmdItem->m_clrBg);
	}else if (pCmdItem->m_nSrcType == 2) {
		pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
			PAGEARTS_SOURCETYPE_IMGAGE,
			NULL, pCmdItem->m_csBgFile, NULL, -1);
	}
	else if (pCmdItem->m_nSrcType == 3) {
		pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
			PAGEARTS_SOURCETYPE_PDF,
			NULL, pCmdItem->m_csBgFile, NULL, 0);
	}
	
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	int start_page = -1;
	int end_page = -1;
	if (!pCmdItem->m_csPageRange.IsEmpty()) {
		int nPos = pCmdItem->m_csPageRange.Find(L',');
		if (nPos==0 && (pCmdItem->m_csPageRange.GetLength() == 1)) {

		}
		else {
			_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
			if (arrStarts.GetSize() == 0) {
				return FALSE;
			}
			start_page = arrStarts[0];
			end_page = start_page + arrCounts[0] - 1;
		}

	}


	int nPages = pDoc->GetPageCount();
	
	int bOddPagesOnly = pCmdItem->m_nOddEven == 1;
	int bEvenPagesOnly = pCmdItem->m_nOddEven == 2;
	
	
	int iStart = 0;
	int iEnd = 0;
	int step = 1;
	if (start_page < 0||end_page < 0) {
		iStart = 0;
		iEnd = nPages - 1;
	}
	else {
		iStart = start_page;
		iEnd = end_page;
	}
	if (bOddPagesOnly && !bEvenPagesOnly) {
		iStart = 0;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 != 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 != 0) {
				iEnd--;
			}
		}
	}
	if (bEvenPagesOnly && !bOddPagesOnly) {
		iStart = 1;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 == 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 == 0) {
				iEnd--;
			}
		}
	}

	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
	CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
	uiProgress.SetText(csTip);
	
	uiProgress.SetRange(0, nPages, 1);
	uiProgress.GoModal();

	CUIntArray arrPages;
	
	for (int i = iStart; i <= iEnd; i = i + step) {
		uiProgress.SetPos(i);
		uiProgress.PeekAndPump();
		if (uiProgress.Cancelled()) {
			break;
		}
		arrPages.Add(i);
		IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
		if (pPage) {
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			
			pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_BACKGROUND);
			pPage->GenerateContent();
		}

	}
	theApp.OnPageContentChanged(pDoc, arrPages);

	pDoc->SetChanged(TRUE);

	CAmdEdt_PDFView* pPDFView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	pPDFView->SetPDFContentChanged();
	pPDFView->GotoPage(iStart);
	
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoUpdateBackground(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	float scale = 0; float rotate = 0; float opacity = 0;
	pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, &scale, &rotate, &opacity);
	opacity = pCmdItem->m_fOpacity;
	pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BACKGROUND, scale, rotate, opacity);
	if (pCmdItem->m_nSrcType == 1) {
		pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BACKGROUND, pCmdItem->m_clrBg);
	}
	else if (pCmdItem->m_nSrcType == 2) {
		pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
			PAGEARTS_SOURCETYPE_IMGAGE,
			NULL, pCmdItem->m_csBgFile, NULL, -1);
	}
	else if (pCmdItem->m_nSrcType == 3) {
		pDesigner->SetSource(PAGEART_ELEMENT_TYPE_BACKGROUND,
			PAGEARTS_SOURCETYPE_PDF,
			NULL, pCmdItem->m_csBgFile, NULL, 0);
	}
	
	int nPages = pDoc->GetPageCount();
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	int start_page = -1;
	int end_page = -1;
	if (!pCmdItem->m_csPageRange.IsEmpty()) {
		int nPos = pCmdItem->m_csPageRange.Find(L',');
		if (nPos==0 && (pCmdItem->m_csPageRange.GetLength() == 1)) {

		}
		else {
			_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
			if (arrStarts.GetSize() == 0) {
				return FALSE;
			}
			start_page = arrStarts[0];
			end_page = start_page + arrCounts[0] - 1;
		}

	}
	int bOddPagesOnly = pCmdItem->m_nOddEven == 1;
	int bEvenPagesOnly = pCmdItem->m_nOddEven == 2;
	
	
	int iStart = 0;
	int iEnd = 0;
	int step = 1;
	if (start_page < 0 || end_page < 0) {
		iStart = 0;
		iEnd = nPages - 1;
	}
	else {
		iStart = start_page;
		iEnd = end_page;
	}
	if (bOddPagesOnly && !bEvenPagesOnly) {
		iStart = 0;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 != 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 != 0) {
				iEnd--;
			}
		}
	}
	if (bEvenPagesOnly && !bOddPagesOnly) {
		iStart = 1;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 == 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 == 0) {
				iEnd--;
			}
		}
	}

	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
	CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
	uiProgress.SetText(csTip);
	
	uiProgress.SetRange(0, nPages, 1);
	uiProgress.GoModal();

	CUIntArray arrPages;
	
	for (int i = iStart; i <= iEnd; i = i + step) {
		uiProgress.SetPos(i);
		uiProgress.PeekAndPump();
		if (uiProgress.Cancelled()) {
			break;
		}
		arrPages.Add(i);
		IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
		if (pPage) {
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			pDesigner->DoRemove(pPage,PAGEART_ELEMENT_TYPE_BACKGROUND);
			pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_BACKGROUND);
			pPage->GenerateContent();
		}

	}
	theApp.OnPageContentChanged(pDoc, arrPages);

	pDoc->SetChanged(TRUE);

	CAmdEdt_PDFView* pPDFView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	pPDFView->SetPDFContentChanged();
	pPDFView->GotoPage(iStart);
	
	return TRUE;
	
}
BOOL CAmdEdt_AiAgent::DoRemoveBackground(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	if (pDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();

		
		BOOL bRemoved = FALSE;
		CUIntArray arrPages;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			arrPages.Add(i);
			IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}
				if (pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_BACKGROUND)) {
					pPage->GenerateContent();
					bRemoved = TRUE;
				}

			}

		}

		theApp.OnPageContentChanged(pDoc, arrPages);

		if (bRemoved) {
			pDoc->SetChanged(TRUE);
			pPDFView->SetPDFContentChanged();
			pPDFView->Invalidate();
		}
		else {
			SetResultMsg(_AiResultMsg(L"This document does not contain a background.", L"本文档不包含背景。"));
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoAddWatermark(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	float scale = 0; float rotate = 0; float opacity = 0;
	pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
	
	if (pCmdItem->m_fOpacity >= 0.f) {
		opacity = pCmdItem->m_fOpacity;
	}
	
	if (pCmdItem->m_nRotaeAngle != -1) {
		rotate = pCmdItem->m_nRotaeAngle;
	}
	
	pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, rotate, opacity);
	if (pCmdItem->m_nSrcType == 1) {
		pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK, PAGEARTS_SOURCETYPE_TEXT, pCmdItem->m_csWMText, NULL, NULL, -1);
		pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_WATERMARK, pCmdItem->m_clrText);
		CString csFontName;
		csFontName = L"Arial";
		int charset = 0;
		
		if (!pCmdItem->m_csFont.IsEmpty()) {
			csFontName = pCmdItem->m_csFont;
		}
	
		float font_size = pCmdItem->m_nFontSize;
		if (font_size <= 0) {
			font_size = 24;
		}
		IPDF_Font* pFont = _AddDesignerFont(pDoc, csFontName, charset);
		pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont, csFontName, font_size, charset, FALSE);
	}
	else if (pCmdItem->m_nSrcType == 2) {
		pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
			PAGEARTS_SOURCETYPE_IMGAGE,
			NULL, pCmdItem->m_csBgFile, NULL, -1);
	}
	else if (pCmdItem->m_nSrcType == 3) {
		pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
			PAGEARTS_SOURCETYPE_PDF,
			NULL, pCmdItem->m_csBgFile, NULL, 0);
		pDesigner->SetSourceIndex(PAGEART_ELEMENT_TYPE_WATERMARK, 1);;
	}
	int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
	pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
		&align_h, &space_h, &align_v, &space_v);
	if (pCmdItem->m_nTopOrBottom >= 0) {
		is_showontop = pCmdItem->m_nTopOrBottom == 1;
	}
	
	pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, 1, unit_type,
		PAGEARTS_ALIGTN_HCENTER, space_h, PAGEARTS_ALIGTN_VCENTER, space_v);
	
	int nPages = pDoc->GetPageCount();
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	int start_page = -1;
	int end_page = -1;
	if (!pCmdItem->m_csPageRange.IsEmpty()) {
		int nPos = pCmdItem->m_csPageRange.Find(L',');
		if (nPos==0 && (pCmdItem->m_csPageRange.GetLength() == 1)) {

		}
		else {
			_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
			if (arrStarts.GetSize() == 0) {
				return FALSE;
			}
			start_page = arrStarts[0];
			end_page = start_page + arrCounts[0] - 1;
		}

	}
	int bOddPagesOnly = pCmdItem->m_nOddEven == 1;
	int bEvenPagesOnly = pCmdItem->m_nOddEven == 2;
	
	
	int iStart = 0;
	int iEnd = 0;
	int step = 1;
	if (start_page < 0 || end_page < 0) {
		iStart = 0;
		iEnd = nPages - 1;
	}
	else {
		iStart = start_page;
		iEnd = end_page;
	}
	if (bOddPagesOnly && !bEvenPagesOnly) {
		iStart = 0;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 != 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 != 0) {
				iEnd--;
			}
		}
	}
	if (bEvenPagesOnly && !bOddPagesOnly) {
		iStart = 1;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 == 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 == 0) {
				iEnd--;
			}
		}
	}

	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
	CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
	uiProgress.SetText(csTip);
	
	uiProgress.SetRange(0, nPages, 1);
	uiProgress.GoModal();

	CUIntArray arrPages;
	
	for (int i = iStart; i <= iEnd; i = i + step) {
		uiProgress.SetPos(i);
		uiProgress.PeekAndPump();
		if (uiProgress.Cancelled()) {
			break;
		}
		arrPages.Add(i);
		IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
		if (pPage) {
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_WATERMARK);
			pPage->GenerateContent();
		}

	}
	theApp.OnPageContentChanged(pDoc, arrPages);

	pDoc->SetChanged(TRUE);

	CAmdEdt_PDFView* pPDFView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	pPDFView->SetPDFContentChanged();
	pPDFView->GotoPage(iStart);
	
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoUpdateWatermark(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	
	
	int nPages = pDoc->GetPageCount();
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	int start_page = -1;
	int end_page =  - 1;
	if (!pCmdItem->m_csPageRange.IsEmpty()) {
		int nPos = pCmdItem->m_csPageRange.Find(L',');
		if (nPos == 0 && (pCmdItem->m_csPageRange.GetLength() == 1)) {
			
		}
		else {
			_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
			if (arrStarts.GetSize() == 0) {
				return FALSE;
			}
			start_page = arrStarts[0];
			end_page = start_page + arrCounts[0] - 1;
		}
		
	}
	int bOddPagesOnly = pCmdItem->m_nOddEven == 1;
	int bEvenPagesOnly = pCmdItem->m_nOddEven == 2;
	
	
	int iStart = 0;
	int iEnd = 0;
	int step = 1;
	if (start_page < 0 || end_page < 0) {
		iStart = 0;
		iEnd = nPages - 1;
	}
	else {
		iStart = start_page;
		iEnd = end_page;
	}
	if (bOddPagesOnly && !bEvenPagesOnly) {
		iStart = 0;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 != 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 != 0) {
				iEnd--;
			}
		}
	}
	if (bEvenPagesOnly && !bOddPagesOnly) {
		iStart = 1;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 == 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 == 0) {
				iEnd--;
			}
		}
	}

	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
	CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
	uiProgress.SetText(csTip);
	
	uiProgress.SetRange(0, nPages, 1);
	uiProgress.GoModal();

	CUIntArray arrPages;
	
	for (int i = iStart; i <= iEnd; i = i + step) {
		uiProgress.SetPos(i);
		uiProgress.PeekAndPump();
		if (uiProgress.Cancelled()) {
			break;
		}
		arrPages.Add(i);
		IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
		if (pPage) {
			if (pDesigner->IsExistWatermark(i, TRUE)) {
				float scale = 0; float rotate = 0; float opacity = 0;
				pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, &scale, &rotate, &opacity);
				if (pCmdItem->m_nRotaeAngle >= 0) {
					rotate = pCmdItem->m_nRotaeAngle;
				}
				if (pCmdItem->m_fOpacity >= 0.f) {
					opacity = pCmdItem->m_fOpacity;
				}

				pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_WATERMARK, scale, rotate, opacity);

				CString csText = pDesigner->GetWatermarkText();
				if (!pCmdItem->m_csWMText.IsEmpty()) {
					pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK, PAGEARTS_SOURCETYPE_TEXT, pCmdItem->m_csWMText, NULL, NULL, -1);
				}
				else {
					
					pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK, PAGEARTS_SOURCETYPE_TEXT, csText, NULL, NULL, -1);
				}
				if (-1 != pCmdItem->m_clrText) {
					pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_WATERMARK, pCmdItem->m_clrText);
				}
				float font_size; int charset; BOOL bUnderline;
				pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, &font_size, &charset, &bUnderline);
				CString csFontName = pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_WATERMARK);
				if (!pCmdItem->m_csFont.IsEmpty()) {
					csFontName = pCmdItem->m_csFont;
				}

				if (pCmdItem->m_nFontSize > 0) {
					font_size = pCmdItem->m_nFontSize;
				}
				IPDF_Font* pFont = _AddDesignerFont(pDoc, csFontName, charset);
				pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_WATERMARK, pFont, csFontName, font_size, charset, FALSE);

				if (!pCmdItem->m_csWMFile.IsEmpty()) {
					int nPos = pCmdItem->m_csWMFile.ReverseFind(L'.');
					if (nPos) {
						CString csExt = pCmdItem->m_csWMFile.Right(pCmdItem->m_csWMFile.GetLength() - nPos - 1);
						if (csExt.CompareNoCase(L"pdf") == 0) {
							pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
								PAGEARTS_SOURCETYPE_PDF,
								NULL, pCmdItem->m_csWMFile, NULL, 0);
						}
						else if (csExt.CompareNoCase(L"png") == 0
							|| csExt.CompareNoCase(L"jpg") == 0) {
							pDesigner->SetSource(PAGEART_ELEMENT_TYPE_WATERMARK,
								PAGEARTS_SOURCETYPE_IMGAGE,
								NULL, pCmdItem->m_csWMFile, NULL, -1);
						}
					}
				}
				int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
				pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_WATERMARK, &is_showontop, &unit_type,
					&align_h, &space_h, &align_v, &space_v);
				if (pCmdItem->m_nTopOrBottom >= 0) {
					is_showontop = pCmdItem->m_nTopOrBottom == 1;
				}
				
			
			
			}
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_WATERMARK);
			pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_WATERMARK);
			pPage->GenerateContent();
		}

	}
	theApp.OnPageContentChanged(pDoc, arrPages);

	pDoc->SetChanged(TRUE);

	CAmdEdt_PDFView* pPDFView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	pPDFView->SetPDFContentChanged();
	pPDFView->GotoPage(iStart);
	
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoRemoveWatermark(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	if (pDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();

		
		BOOL bRemoved = FALSE;
		CUIntArray arrPages;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			arrPages.Add(i);
			IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}
				if (pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_WATERMARK)) {
					pPage->GenerateContent();
					bRemoved = TRUE;
				}

			}

		}

		theApp.OnPageContentChanged(pDoc, arrPages);

		if (bRemoved) {
			pDoc->SetChanged(TRUE);
			pPDFView->SetPDFContentChanged();
			pPDFView->Invalidate();
		}
		else {
			SetResultMsg(_AiResultMsg(L"This document does not contain a watermark.", L"本文档不包含水印。"));
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoAddHF(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	float scale = 0; float rotate = 0; float opacity = 0;
	pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, &scale, &rotate, &opacity);
	
	if (pCmdItem->m_fOpacity >= 0.f) {
		opacity = pCmdItem->m_fOpacity;
	}
	
	if (pCmdItem->m_nRotaeAngle != -1) {
		rotate = pCmdItem->m_nRotaeAngle;
	}

	pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, scale, rotate, opacity);
	CString csFontName;
	csFontName = L"Arial";
	int charset = 0;

	if (!pCmdItem->m_csFont.IsEmpty()) {
		csFontName = pCmdItem->m_csFont;
	}

	float font_size = pCmdItem->m_nFontSize;
	if (font_size <= 0) {
		font_size = 24;
	}
	IPDF_Font* pFont = _AddDesignerFont(pDoc, csFontName, charset);
	pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pFont, csFontName, font_size, charset, FALSE);
	pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pCmdItem->m_clrText);
	pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		pCmdItem->m_csTopLeft, pCmdItem->m_csTopCenter, pCmdItem->m_csTopRight);
	pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
		pCmdItem->m_csBottomLeft, pCmdItem->m_csBottomCenter, pCmdItem->m_csBottomRight);
	
	
	int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
	pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, &is_showontop, &unit_type,
		&align_h, &space_h, &align_v, &space_v);
	if (pCmdItem->m_nTopOrBottom >= 0) {
		is_showontop = pCmdItem->m_nTopOrBottom == 1;
	}
	
	pDesigner->SetElementPosition(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, 1, unit_type,
		PAGEARTS_ALIGTN_HCENTER, space_h, PAGEARTS_ALIGTN_VCENTER, space_v);
	
	int nPages = pDoc->GetPageCount();
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	int start_page = -1;
	int end_page = -1;
	if (!pCmdItem->m_csPageRange.IsEmpty()) {
		int nPos = pCmdItem->m_csPageRange.Find(L',');
		if (nPos == 0 && (pCmdItem->m_csPageRange.GetLength() == 1)) {

		}
		else {
			_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
			if (arrStarts.GetSize() == 0) {
				return FALSE;
			}
			start_page = arrStarts[0];
			end_page = start_page + arrCounts[0] - 1;
		}

	}
	int bOddPagesOnly = pCmdItem->m_nOddEven == 1;
	int bEvenPagesOnly = pCmdItem->m_nOddEven == 2;
	
	
	int iStart = 0;
	int iEnd = 0;
	int step = 1;
	if (start_page < 0 || end_page < 0) {
		iStart = 0;
		iEnd = nPages - 1;
	}
	else {
		iStart = start_page;
		iEnd = end_page;
	}
	if (bOddPagesOnly && !bEvenPagesOnly) {
		iStart = 0;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 != 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 != 0) {
				iEnd--;
			}
		}
	}
	if (bEvenPagesOnly && !bOddPagesOnly) {
		iStart = 1;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 == 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 == 0) {
				iEnd--;
			}
		}
	}

	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
	CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
	uiProgress.SetText(csTip);
	
	uiProgress.SetRange(0, nPages, 1);
	uiProgress.GoModal();

	CUIntArray arrPages;
	
	for (int i = iStart; i <= iEnd; i = i + step) {
		uiProgress.SetPos(i);
		uiProgress.PeekAndPump();
		if (uiProgress.Cancelled()) {
			break;
		}
		arrPages.Add(i);
		IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
		if (pPage) {
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
			pPage->GenerateContent();
		}

	}
	theApp.OnPageContentChanged(pDoc, arrPages);

	pDoc->SetChanged(TRUE);

	CAmdEdt_PDFView* pPDFView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	pPDFView->SetPDFContentChanged();
	pPDFView->GotoPage(iStart);
	
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoUpdateHF(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}


	
	int nPages = pDoc->GetPageCount();
	CUIntArray arrStarts;
	CUIntArray arrCounts;
	int start_page = -1;
	int end_page = -1;
	if (!pCmdItem->m_csPageRange.IsEmpty()) {
		int nPos = pCmdItem->m_csPageRange.Find(L',');
		if (nPos==0 && (pCmdItem->m_csPageRange.GetLength() == 1)) {

		}
		else {
			_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
			if (arrStarts.GetSize() == 0) {
				return FALSE;
			}
			start_page = arrStarts[0];
			end_page = start_page + arrCounts[0] - 1;
		}

	}
	int bOddPagesOnly = pCmdItem->m_nOddEven == 1;
	int bEvenPagesOnly = pCmdItem->m_nOddEven == 2;
	
	
	int iStart = 0;
	int iEnd = 0;
	int step = 1;
	if (start_page < 0 || end_page < 0) {
		iStart = 0;
		iEnd = nPages - 1;
	}
	else {
		iStart = start_page;
		iEnd = end_page;
	}
	if (bOddPagesOnly && !bEvenPagesOnly) {
		iStart = 0;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 != 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 != 0) {
				iEnd--;
			}
		}
	}
	if (bEvenPagesOnly && !bOddPagesOnly) {
		iStart = 1;
		step = 2;
		if (start_page >= 0) {
			iStart = start_page;
			if (start_page % 2 == 0) {
				iStart++;
			}
		}
		if (end_page >= 0) {
			iEnd = end_page;
			if (end_page % 2 == 0) {
				iEnd--;
			}
		}
	}

	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
	CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
	uiProgress.SetText(csTip);
	
	uiProgress.SetRange(0, nPages, 1);
	uiProgress.GoModal();

	CUIntArray arrPages;
	
	for (int i = iStart; i <= iEnd; i = i + step) {
		uiProgress.SetPos(i);
		uiProgress.PeekAndPump();
		if (uiProgress.Cancelled()) {
			break;
		}
		arrPages.Add(i);
		IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
		if (pPage) {
			if (pDesigner->IsExistHeaderAndFooter(i, TRUE)) {
				float scale = 0; float rotate = 0; float opacity = 0;
				pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, &scale, &rotate, &opacity);
				if (pCmdItem->m_nRotaeAngle >= 0) {
					rotate = pCmdItem->m_nRotaeAngle;
				}
				if (pCmdItem->m_fOpacity >= 0.f) {
					opacity = pCmdItem->m_fOpacity;
				}

				pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, scale, rotate, opacity);

				
				if (-1 != pCmdItem->m_clrText) {
					pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pCmdItem->m_clrText);
				}
				float font_size; int charset; BOOL bUnderline;
				pDesigner->GetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, &font_size, &charset, &bUnderline);
				CString csFontName = pDesigner->GetFontName(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
				if (!pCmdItem->m_csFont.IsEmpty()) {
					csFontName = pCmdItem->m_csFont;
				}

				if (pCmdItem->m_nFontSize > 0) {
					font_size = pCmdItem->m_nFontSize;
				}
				IPDF_Font* pFont = _AddDesignerFont(pDoc, csFontName, charset);
				pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, pFont, csFontName, font_size, charset, FALSE);

				CString csHL = pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
				CString csHC = pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
				CString csHR = pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
				if (csHL.Compare(pCmdItem->m_csTopLeft) != 0 && !pCmdItem->m_csTopLeft.IsEmpty()) {
					csHL = pCmdItem->m_csTopLeft;
				}
				if (csHC.Compare(pCmdItem->m_csTopCenter) != 0 && !pCmdItem->m_csTopCenter.IsEmpty()) {
					csHC = pCmdItem->m_csTopCenter;
				}
				if (csHR.Compare(pCmdItem->m_csTopRight) != 0 && !pCmdItem->m_csTopRight.IsEmpty()) {
					csHR = pCmdItem->m_csTopRight;
				}
				pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
					csHL, csHC, csHR);

				CString csFL = pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
				CString csFC = pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
				CString csFR = pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
				if (csFL.Compare(pCmdItem->m_csBottomLeft) != 0 && !pCmdItem->m_csBottomLeft.IsEmpty()) {
					csFL = pCmdItem->m_csBottomLeft;
				}
				if (csFC.Compare(pCmdItem->m_csBottomCenter) != 0 && !pCmdItem->m_csBottomCenter.IsEmpty()) {
					csFC = pCmdItem->m_csBottomCenter;
				}
				if (csFR.Compare(pCmdItem->m_csBottomRight) != 0 && !pCmdItem->m_csBottomRight.IsEmpty()) {
					csFR = pCmdItem->m_csBottomRight;
				}
				pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
					csFL, csFC, csFR);

				int is_showontop = 0; int unit_type; int align_h; float space_h; int align_v; float space_v;
				pDesigner->GetElementPosition(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER, &is_showontop, &unit_type,
					&align_h, &space_h, &align_v, &space_v);
				if (pCmdItem->m_nTopOrBottom >= 0) {
					is_showontop = pCmdItem->m_nTopOrBottom == 1;
				}
				
			
			
			}
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
			pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
			pPage->GenerateContent();
		}

	}
	theApp.OnPageContentChanged(pDoc, arrPages);

	pDoc->SetChanged(TRUE);

	CAmdEdt_PDFView* pPDFView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	pPDFView->SetPDFContentChanged();
	pPDFView->GotoPage(iStart);
	
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoRemoveHF(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	if (pDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();

		
		BOOL bRemoved = FALSE;
		CUIntArray arrPages;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			arrPages.Add(i);
			IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}
				if (pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER)) {
					pPage->GenerateContent();
					bRemoved = TRUE;
				}

			}

		}

		theApp.OnPageContentChanged(pDoc, arrPages);

		if (bRemoved) {
			pDoc->SetChanged(TRUE);
			pPDFView->SetPDFContentChanged();
			pPDFView->Invalidate();
		}
		else {
			SetResultMsg(_AiResultMsg(L"This document does not contain a header or footer.", L"本文档不包含页眉页脚。"));
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoAddBates(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	float scale = 0; float rotate = 0; float opacity = 0;
	pDesigner->GetBasicSettings(PAGEART_ELEMENT_TYPE_BATES, &scale, &rotate, &opacity);
	
	if (pCmdItem->m_fOpacity >= 0.f) {
		opacity = pCmdItem->m_fOpacity;
	}

	if (pCmdItem->m_nRotaeAngle != -1) {
		rotate = pCmdItem->m_nRotaeAngle;
	}

	pDesigner->SetBasicSettings(PAGEART_ELEMENT_TYPE_BATES, scale, rotate, opacity);
	CString csFontName;
	csFontName = L"Arial";
	int charset = 0;

	if (!pCmdItem->m_csFont.IsEmpty()) {
		csFontName = pCmdItem->m_csFont;
	}

	float font_size = pCmdItem->m_nFontSize;
	if (font_size <= 0) {
		font_size = 24;
	}
	IPDF_Font* pFont = _AddDesignerFont(pDoc, csFontName, charset);
	pDesigner->SetFontInfo(PAGEART_ELEMENT_TYPE_BATES, pFont, csFontName, font_size, charset, FALSE);
	pDesigner->SetBackgroundOrTextColor(PAGEART_ELEMENT_TYPE_BATES, pCmdItem->m_clrText);
	int nStartN = _wtoi(pCmdItem->m_csStartNumber);
	int nN = pCmdItem->m_csStartNumber.GetLength();
	if (nN < 4) {
		nN = 4;
	}
	pDesigner->SetBatesNumberingFormat(nN, nStartN, pCmdItem->m_csPrefix, pCmdItem->m_csSufix);

	
	
	
	
	CString csBatesFormat;
	csBatesFormat.Format(L"<<Bates Number#%d#%d#%s#%s>>",
		nN, nStartN, (LPCTSTR)pCmdItem->m_csPrefix, (LPCTSTR)pCmdItem->m_csSufix);
	if (pCmdItem->m_csPrefix.IsEmpty() && pCmdItem->m_csSufix.IsEmpty()) {
		csBatesFormat.Format(L"<<Bates Number#%d#%d>>", nN, nStartN);
	}
	pDesigner->SetHeaderText(PAGEART_ELEMENT_TYPE_BATES, csBatesFormat, L"", L"");
	pDesigner->SetFooterText(PAGEART_ELEMENT_TYPE_BATES, L"", L"", L"");
	pDesigner->SetPageRange(PAGEART_ELEMENT_TYPE_BATES,
		-1, -1, 1, 1);

	
	
	int nPages = pDoc->GetPageCount();
	
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
	CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
	uiProgress.SetText(csTip);
	
	uiProgress.SetRange(0, nPages, 1);
	uiProgress.GoModal();

	CUIntArray arrPages;
	
	for (int i = 0; i < nPages; i++) {
		uiProgress.SetPos(i);
		uiProgress.PeekAndPump();
		if (uiProgress.Cancelled()) {
			break;
		}
		arrPages.Add(i);
		IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
		if (pPage) {
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_BATES);
			pPage->GenerateContent();
		}

	}
	theApp.OnPageContentChanged(pDoc, arrPages);

	pDoc->SetChanged(TRUE);

	CAmdEdt_PDFView* pPDFView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	pPDFView->SetPDFContentChanged();
	pPDFView->GotoPage(arrPages[0]);
	
	return TRUE;
}

BOOL CAmdEdt_AiAgent::DoRemoveBates(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	IPDF_PageDesigner* pDesigner = pDoc->GetPDDoc()->GetPageDesigner();
	if (!pDesigner) {
		return FALSE;
	}

	if (pDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();

		
		BOOL bRemoved = FALSE;
		CUIntArray arrPages;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			arrPages.Add(i);
			IPDF_Page* pPage = pDoc->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}
				
				
				
				try {
					const CString csHL = pDesigner->GetHeaderText_Left(PAGEART_ELEMENT_TYPE_BATES);
					const CString csHC = pDesigner->GetHeaderText_Center(PAGEART_ELEMENT_TYPE_BATES);
					const CString csHR = pDesigner->GetHeaderText_Right(PAGEART_ELEMENT_TYPE_BATES);
					const CString csFL = pDesigner->GetFooterText_Left(PAGEART_ELEMENT_TYPE_BATES);
					const CString csFC = pDesigner->GetFooterText_Center(PAGEART_ELEMENT_TYPE_BATES);
					const CString csFR = pDesigner->GetFooterText_Right(PAGEART_ELEMENT_TYPE_BATES);
					if (csHL.IsEmpty() && csHC.IsEmpty() && csHR.IsEmpty()
					    && csFL.IsEmpty() && csFC.IsEmpty() && csFR.IsEmpty()) {
						continue;
					}
					if (pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_BATES)) {
						pPage->GenerateContent();
						bRemoved = TRUE;
					}
				}
				catch (...) {
					
					
					continue;
				}

			}

		}

		theApp.OnPageContentChanged(pDoc, arrPages);

		if (bRemoved) {
			pDoc->SetChanged(TRUE);
			pPDFView->SetPDFContentChanged();
			pPDFView->GotoPage(arrPages[0]);
		}
		else {
			SetResultMsg(_AiResultMsg(L"This document does not contain Bates numbers.", L"本文档不包含贝茨码。"));
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoAddPwd(_CmdItem* pCmdItem){
	if (pCmdItem->m_csOpenPwd.IsEmpty()) {
		return FALSE;
	}
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	ENCRYPT_INFO* pInfo = pDoc->GetEncryptInfo();
	if (pInfo) {
		pInfo->m_nType = ENCRYPTE_TYPE_ADD;
		
		pInfo->m_bEncryptMetaData = ENCRYPT_ALL;
		pInfo->m_bDocOpenPwd = TRUE;
		pInfo->m_csUserPwd = pCmdItem->m_csOpenPwd;
		pInfo->m_bPermPwd = FALSE;
		pInfo->m_csOwnerPwd = L"";
		pInfo->m_nPerm = 0;
		pInfo->m_nCipher = ENCRYPT_CIPHER_AES2;
		pInfo->m_nKeyLen = 16;


		pDoc->SetChanged(TRUE);
		CPasswordSaveHintDlg dlg2;
		dlg2.m_csTip1 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_OPENPWD_SUCCESS);
		if (IDOK == dlg2.DoModal()) {
			pDoc->Save();
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoModifyPwd(_CmdItem* pCmdItem){
	return DoAddPwd(pCmdItem);
}
BOOL CAmdEdt_AiAgent::DoRemovePwd(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	ENCRYPT_INFO* pInfo = pDoc->GetEncryptInfo();
	if (pInfo) {
		pInfo->m_nType = ENCRYPTE_TYPE_REMOVE;
		
		pDoc->SetChanged(TRUE);
		CPasswordSaveHintDlg dlg2;
		dlg2.m_csTip1 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_REMOVE_SUCCESS);
		if (IDOK == dlg2.DoModal()) {
			pDoc->Save();
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoSetPerm(_CmdItem* pCmdItem){
	if (pCmdItem->m_csPerPwd.IsEmpty()) {
		return FALSE;
	}
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	DWORD dwPermission = 4294963392;
	if (pCmdItem->m_bPrint) {
		dwPermission |= USER_PERM_PRINT;
		dwPermission |= USER_PERM_PRINT_HIGH;
	}
	if (pCmdItem->m_bComment) {
		dwPermission |= USER_PERM_ANNOT_FORM | USER_PERM_FILL_FORM;
	}
	if (pCmdItem->m_bCopyText) {
		dwPermission |= USER_PERM_EXTRACT | USER_PERM_EXTRACT_ACCESS;
	}
	if (pCmdItem->m_bEdit) {
		dwPermission |= USER_PERM_MODIFY | USER_PERM_ANNOT_FORM | USER_PERM_ASSEMBLE;
	}
	if (pCmdItem->m_bExtactPages) {
		dwPermission |= USER_PERM_MODIFY | USER_PERM_ANNOT_FORM;
	}
	if (pCmdItem->m_bInterForm) {
		dwPermission |= USER_PERM_FILL_FORM;
	}
	ENCRYPT_INFO* pInfo = pDoc->GetEncryptInfo();
	if (pInfo) {
		pInfo->m_nType = ENCRYPTE_TYPE_ADD;
		
		pInfo->m_bEncryptMetaData = ENCRYPT_ALL;
		pInfo->m_bDocOpenPwd = FALSE;
		pInfo->m_csUserPwd = L"";
		pInfo->m_bPermPwd = TRUE;
		pInfo->m_csOwnerPwd = pCmdItem->m_csPerPwd;
		pInfo->m_nPerm = (dwPermission | 0xFFFFF0C0);
		pInfo->m_nCipher = ENCRYPT_CIPHER_AES2;
		pInfo->m_nKeyLen = 16;


		pDoc->SetChanged(TRUE);
		CPasswordSaveHintDlg dlg2;
		dlg2.m_csTip1 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_OPENPWD_SUCCESS);
		if (IDOK == dlg2.DoModal()) {
			pDoc->Save();
		}
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoRemovePerm(_CmdItem* pCmdItem){
	return DoRemovePwd(pCmdItem);
}
BOOL CAmdEdt_AiAgent::DoRedact(_CmdItem* pCmdItem){return FALSE;}
BOOL CAmdEdt_AiAgent::DoSave(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	pDoc->Save();
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoSaveAs(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	pDoc->SaveAs();
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoSplit(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	CAmindPDFDoc* pDoc = pView->GetDocument();
	if (NULL == pDoc) {
		return FALSE;
	}
	CString csFile = pDoc->GetPath();
	CStringA csPwd = _UnicodeToUtf8(pDoc->GetPassword());
	int nPos = csFile.ReverseFind(L'\\');
	int nPos2 = csFile.ReverseFind(L'.');
	if (nPos <= 0 || nPos2 <= 0 || nPos >= nPos2) {
		return FALSE;
	}

	
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SPLITTING);
	CAmdEdt_ProgressPanel uiProgress(pPDFView, csTip);
	uiProgress.SetText(csTip);
	uiProgress.GoModal();


	
	CString csPath = csFile.Left(nPos);
	CString csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
	CString csTargetFolder;
	if (pCmdItem->m_bSameAsSrcFolder) {
		csTargetFolder = csPath;
	}
	else {
		csTargetFolder = pCmdItem->m_csSavePath;
	}
	if (csTargetFolder.IsEmpty()) {
		csTargetFolder = csPath;
	}
	
	csTargetFolder += L"\\";
	csTargetFolder += csTitle;
	CString csTemp = csTargetFolder;
	int n = 1;
	while (::PathFileExists(csTemp)) {
		csTemp = csTargetFolder;
		CString cs;
		cs.Format(L"%d", n);
		n++;
		csTemp += cs;
		if (n > 1000) {
			break;
		}
	}
	csTargetFolder = csTemp;
	::CreateDirectory(csTargetFolder, NULL);
	csTargetFolder += L"\\";
	LPCSTR szPwd = csPwd.GetLength() > 0 ? (LPCSTR)csPwd : NULL;
	if (3 == pCmdItem->m_nSplitMode) {
		_SpitPDF_Pages(csFile, szPwd, pCmdItem->m_nDestPageNum, csTargetFolder,
			FALSE, 1,
			L"", L"", csTitle,
			TRUE, &uiProgress);
	}
	else if (1 == pCmdItem->m_nSplitMode) {
		_SplitPDF_FileSize(csFile, szPwd, pCmdItem->m_fDocSize, csTargetFolder,
			FALSE, 1,
			L"", L"", csTitle,
			TRUE, &uiProgress);
	}
	else if (2 == pCmdItem->m_nSplitMode) {
		_SplitPDF_Outline(csFile, szPwd, TRUE,
			csTargetFolder, &uiProgress);
	}
	if (!uiProgress.Cancelled()) {
		ShellExecute(0, L"open", L"Explorer.exe", csTargetFolder, 0, SW_SHOW);
	}
	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoCombin(_CmdItem* pCmdItem){
	for (int i = 0; i < pCmdItem->m_arrSrcPDF.GetSize(); i++) {
		CString csSrc = pCmdItem->m_arrSrcPDF[i];
		if (!csSrc.IsEmpty() && GetFileAttributes((LPCTSTR)csSrc) == INVALID_FILE_ATTRIBUTES) {
			SetResultMsg(_AiFileMissing(csSrc));
			return FALSE;
		}
	}
	int nType = 0;
	UINT uID = 0;
	CString csExt;
	CString csOp;
	nType = _ChangeConvType(pCmdItem->m_csDest, uID, csExt, csOp);
	CMultiplDlg dlg;
	dlg.m_nBatchType = TYPE_BATCH_COMBIN;
	dlg.m_csOp = L"combin";
	dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_COMBINPDF);
	dlg.m_csTitle = dlg.m_csOpTitle;
	dlg.m_csDestExt = L".pdf";
	dlg.SetAutoInfo(pCmdItem->m_arrSrcPDF, pCmdItem->m_csSavePath,
		pCmdItem->m_bIntoOnePDF, FALSE, pCmdItem->m_csCombinFileSrcType);
	dlg.DoModal();

	return TRUE;
}
BOOL CAmdEdt_AiAgent::DoExportImg(_CmdItem* pCmdItem){return FALSE;}
BOOL CAmdEdt_AiAgent::DoRemoveImg(_CmdItem* pCmdItem){return FALSE;}
BOOL CAmdEdt_AiAgent::DoTranslatePDF(_CmdItem* pCmdItem){
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = pMFrm->GetCurActiveAmdView();
	CAmdEdt_PDFView* pPDFView = pView->GetPDFView();
	if (pPDFView) {
		pPDFView->OnTransDoc();
	}
	return TRUE;
}

BOOL CAmdEdt_AiAgent::DoSummarizePDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	if (pPDF == NULL) {
		return FALSE;
	}
	pPDF->DoAiJob(5);   
	CWnd* pParent = pPDF->GetParent();
	if (pParent != NULL && pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
		CAmdEdt_AiChatView* pAi = ((CAmdEdt_ShowView*)pParent)->GetAiView();
		if (pAi != NULL) {
			pAi->SummarizeDocument();
		}
	}
	return TRUE;
}

BOOL CAmdEdt_AiAgent::DoMindmapPDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	if (pPDF == NULL) {
		return FALSE;
	}
	pPDF->DoAiJob(7);   
	return TRUE;
}

BOOL CAmdEdt_AiAgent::DoChatPDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	if (pPDF == NULL) {
		return FALSE;
	}
	pPDF->DoAiJob(0);   
	CWnd* pParent = pPDF->GetParent();
	if (pParent != NULL && pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
		CAmdEdt_AiChatView* pAi = ((CAmdEdt_ShowView*)pParent)->GetAiView();
		if (pAi != NULL) {
			pAi->AskDocument(pCmdItem->m_csQuestion);
		}
	}
	return TRUE;
}
static BOOL _FireViewCmd(CWnd* pWnd, UINT nCmd)
{
	if (pWnd == NULL || !::IsWindow(pWnd->GetSafeHwnd())) {
		return FALSE;
	}
	pWnd->PostMessage(WM_COMMAND, MAKEWPARAM(nCmd, 0), 0);
	return TRUE;
}





static void _BuildPlacementPdfRect(iAmdEdt_PageView* pPageView, int nPos, BOOL bCenter,
                                  PDSDK_FloatRect& rc, PDSDK_FloatPoint& pt)
{
	float w = 0.f, h = 0.f;
	pPageView->GetSize(w, h);
	const float m = 24.f;
	const float objW = bCenter ? 220.f : 180.f;
	const float objH = bCenter ? 86.f : 80.f;
	float left = 0.f, bottom = 0.f;
	switch (nPos) {
	case 0: left = m;                 bottom = h - m - objH; break; 
	case 1: left = w - m - objW;      bottom = h - m - objH; break; 
	case 2: left = m;                 bottom = m;             break; 
	case 3: left = w - m - objW;      bottom = m;             break; 
	default: left = (w - objW) / 2;   bottom = (h - objH) / 2; break; 
	}
	rc.left = left;
	rc.right = left + objW;
	rc.bottom = bottom;
	rc.top = bottom + objH;
	if (bCenter) {
		pt.x = (rc.left + rc.right) / 2;
		pt.y = (rc.bottom + rc.top) / 2;
	}
	else {
		pt.x = rc.left;
		pt.y = rc.top;   
	}
}


static void _BuildPlacementViewPoint(iAmdEdt_PageView* pPageView, int nPos, BOOL bCenter, CPoint& pt)
{
	CRect rc;
	pPageView->GetPageRect(rc, FALSE);
	float w = 0.f, h = 0.f;
	pPageView->GetSize(w, h);
	float fScale = (w > 0.f) ? (float)rc.Width() / w : 1.f;
	int objW = (int)((bCenter ? 220.f : 180.f) * fScale);
	int objH = (int)((bCenter ? 86.f : 80.f) * fScale);
	int m = (int)(24.f * fScale);
	int x = 0, y = 0;
	switch (nPos) {
	case 0: x = rc.left + m + (bCenter ? objW / 2 : 0);  y = rc.top + m + (bCenter ? objH / 2 : 0); break;
	case 1: x = rc.right - m - (bCenter ? objW / 2 : objW); y = rc.top + m + (bCenter ? objH / 2 : 0); break;
	case 2: x = rc.left + m + (bCenter ? objW / 2 : 0);  y = rc.bottom - m - (bCenter ? objH / 2 : objH); break;
	case 3: x = rc.right - m - (bCenter ? objW / 2 : objW); y = rc.bottom - m - (bCenter ? objH / 2 : objH); break;
	default: x = rc.CenterPoint().x; y = rc.CenterPoint().y; break;
	}
	pt = CPoint(x, y);
}

static void _BuildPlacementViewRect(iAmdEdt_PageView* pPageView, int nPos, CRect& rcOut)
{
	CRect rc;
	pPageView->GetPageRect(rc, FALSE);
	float w = 0.f, h = 0.f;
	pPageView->GetSize(w, h);
	float fScale = (w > 0.f) ? (float)rc.Width() / w : 1.f;
	int objW = (int)(180.f * fScale);
	int objH = (int)(80.f * fScale);
	int m = (int)(24.f * fScale);
	int x = 0, y = 0;
	switch (nPos) {
	case 0: x = rc.left + m; y = rc.top + m; break;
	case 1: x = rc.right - m - objW; y = rc.top + m; break;
	case 2: x = rc.left + m; y = rc.bottom - m - objH; break;
	case 3: x = rc.right - m - objW; y = rc.bottom - m - objH; break;
	default: x = rc.CenterPoint().x - objW / 2; y = rc.CenterPoint().y - objH / 2; break;
	}
	rcOut = CRect(x, y, x + objW, y + objH);
}

static void _GetTargetPages(_CmdItem* pCmdItem, int nPages, CUIntArray& arrPages)
{
	CUIntArray arrStarts, arrCounts;
	_GetSelRangeNodeFromString(pCmdItem->m_csPageRange, arrStarts, arrCounts);
	if (arrStarts.GetSize() == 0) {
		for (int i = 0; i < nPages; i++) arrPages.Add(i);
		return;
	}
	for (int i = 0; i < arrStarts.GetSize(); i++) {
		int nStart = arrStarts[i];
		int nCount = arrCounts[i];
		for (int j = 0; j < nCount; j++) {
			int p = nStart + j;
			if (p >= 0 && p < nPages) arrPages.Add(p);
		}
	}
}

static void _ClickPageAt(CWnd* pWnd, const CPoint& pt)
{
	pWnd->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(pt.x, pt.y));
	pWnd->SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(pt.x, pt.y));
}
BOOL CAmdEdt_AiAgent::DoOCRPDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	return _FireViewCmd(pPDF, ID_MBTN_TOOL_OCR);
}

BOOL CAmdEdt_AiAgent::DoDoubleLayerPDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	return _FireViewCmd(pView, ID_MBTN_PROTECT_DOUBLELAYER);
}

BOOL CAmdEdt_AiAgent::DoCompressPDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	return _FireViewCmd(pPDF, ID_MBTN_TOOL_COMPRESS);
}

BOOL CAmdEdt_AiAgent::DoComparePDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	return _FireViewCmd(pPDF, ID_MBTN_TOOL_COMPARE);
}

BOOL CAmdEdt_AiAgent::DoSignPDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	CAmindPDFDoc* pDoc = (pView != NULL) ? pView->GetDocument() : NULL;
	if (pPDF == NULL || pDoc == NULL) return FALSE;
	
	pPDF->SendMessage(WM_COMMAND, MAKEWPARAM(ID_MBTN_PROTECT_SING, 0), 0);
	CUIntArray arrPages;
	_GetTargetPages(pCmdItem, pDoc->GetPageCount(), arrPages);
	for (int i = 0; i < arrPages.GetSize(); i++) {
		iAmdEdt_PageView* pPageView = pPDF->GetPageView(arrPages[i]);
		if (pPageView != NULL) {
			PDSDK_FloatRect rcPdf;
			PDSDK_FloatPoint ptPdf;
			_BuildPlacementPdfRect(pPageView, pCmdItem->m_nPosition, FALSE, rcPdf, ptPdf);
			pPDF->GotoPage(arrPages[i], &rcPdf);   
			CPoint pt;
			_BuildPlacementViewPoint(pPageView, pCmdItem->m_nPosition, FALSE, pt);
			CAmdEdt_PlaceSignTool* pSignTool = (CAmdEdt_PlaceSignTool*)theApp.GetTool(TNAME_PLACESIGN);
			if (pSignTool != NULL) {
				pSignTool->OnLButtonDown(pPageView, 0, pt);
			}
		}
	}
	return TRUE;
}

BOOL CAmdEdt_AiAgent::DoDigitalSignPDF(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	CAmindPDFDoc* pDoc = (pView != NULL) ? pView->GetDocument() : NULL;
	if (pPDF == NULL || pDoc == NULL) return FALSE;
	
	
	pPDF->SendMessage(WM_COMMAND, MAKEWPARAM(ID_SIG_MENU_PLACE, 0), 0);
	CUIntArray arrPages;
	_GetTargetPages(pCmdItem, pDoc->GetPageCount(), arrPages);
	if (arrPages.GetSize() > 0) {
		iAmdEdt_PageView* pPageView = pPDF->GetPageView(arrPages[0]);
		if (pPageView != NULL) {
			PDSDK_FloatRect rcPdf;
			PDSDK_FloatPoint ptPdf;
			_BuildPlacementPdfRect(pPageView, pCmdItem->m_nPosition, FALSE, rcPdf, ptPdf);
			pPDF->GotoPage(arrPages[0], &rcPdf);
			CRect rcView;
			_BuildPlacementViewRect(pPageView, pCmdItem->m_nPosition, rcView);
			pPDF->OnSignaturePlaced(pPageView, rcView);
		}
	}
	return TRUE;
}

BOOL CAmdEdt_AiAgent::DoAddStamp(_CmdItem* pCmdItem)
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFView* pView = (pMFrm != NULL) ? pMFrm->GetCurActiveAmdView() : NULL;
	CAmdEdt_PDFView* pPDF = (pView != NULL) ? pView->GetPDFView() : NULL;
	CAmindPDFDoc* pDoc = (pView != NULL) ? pView->GetDocument() : NULL;
	if (pPDF == NULL || pDoc == NULL) return FALSE;
	
	pPDF->SendMessage(WM_COMMAND, MAKEWPARAM(ID_MBTN_ANNOT_STAMP, 0), 0);
	CUIntArray arrPages;
	_GetTargetPages(pCmdItem, pDoc->GetPageCount(), arrPages);
	for (int i = 0; i < arrPages.GetSize(); i++) {
		iAmdEdt_PageView* pPageView = pPDF->GetPageView(arrPages[i]);
		if (pPageView != NULL) {
			PDSDK_FloatRect rcPdf;
			PDSDK_FloatPoint ptPdf;
			_BuildPlacementPdfRect(pPageView, pCmdItem->m_nPosition, TRUE, rcPdf, ptPdf);
			pPDF->GotoPage(arrPages[i], &rcPdf);   
			CPoint pt;
			_BuildPlacementViewPoint(pPageView, pCmdItem->m_nPosition, TRUE, pt);
			
			CAmdEdt_StampAnnotTool* pStampTool = (CAmdEdt_StampAnnotTool*)theApp.GetTool(TNAME_STAMP);
			if (pStampTool != NULL) {
				pStampTool->PlaceStamp(pPageView, pt);
			}
		}
	}
	return TRUE;
}

