#include "pch.h"
#include "tool_editimage.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../Amd_Language.h"
#include "../PDSDK/include/ipdf_base.h"
#include "module_editconten.h"
#include "../resource.h"
#include "editcontent_undo.h"
#include "../PasswordProtectionDlg.h"
#include "../online/online.h"
#include "../dlgs_prompt.h"
#include "../AmindPDF.h"

CAmdEdt_AddImageTool::CAmdEdt_AddImageTool() 
{
	m_pThumbBmp = NULL;
	m_pApp = NULL;
	m_nSrcWidth = 0;
	m_nSrcHeight = 0;
}
CAmdEdt_AddImageTool::~CAmdEdt_AddImageTool() 
{
}

void CAmdEdt_AddImageTool::Init(iAmdEdt_App* pApp) 
{
	m_pApp = pApp;
}
void CAmdEdt_AddImageTool::Destroy() {
	if (m_pThumbBmp) {
		m_pThumbBmp->Release();
		m_pThumbBmp = NULL;
		m_csAddImge = L"";
	}
}
const char* CAmdEdt_AddImageTool::GetName() {
	return TNAME_ADDIMAGE;
}
void CAmdEdt_AddImageTool::GetThumbail()
{
	if (m_csAddImge.GetLength() > 0) {
		m_pThumbBmp = PDSDK_LoadDIBitmap(m_csAddImge);
		if (m_pThumbBmp) {
			int nWidth = m_pThumbBmp->GetWidth();
			int nHeight = m_pThumbBmp->GetHeight();
			m_nSrcWidth = nWidth;
			m_nSrcHeight = nHeight;
			m_pThumbBmp->StretchTo(nWidth > 100 ? 100 : nWidth, nHeight > 100 ? 100 : nHeight);
		}
	}
}
BOOL CAmdEdt_AddImageTool::GetImageSource()
{
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDIMAGE_FILTER);
	CFileDialog dlg(TRUE, L"jpg", NULL, OFN_ENABLESIZING | OFN_HIDEREADONLY, csFilter);

	if (IDOK == dlg.DoModal())
	{
		CString csFile = dlg.GetPathName();
		m_csAddImge = csFile;
		GetThumbail();
		if (!m_pThumbBmp) {
			return FALSE;
		}
	}
	else {
		return FALSE;
	}
	return NULL != m_pThumbBmp;
}

void CAmdEdt_AddImageTool::OnActivate(int bPersistent) 
{
	iAmdEdt_Document* pAmdDoc = m_pApp->GetCurDoc();
	if (NULL == pAmdDoc) {
		return;
	}
	
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	pAmdDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bModify) {
		pAmdDoc->GetPermissionPwd();
		if (!pAmdDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			
			CString csTitle;
			CAmdEdt_PromptDlg dlg(csTitle, csTip, NULL);
			dlg.DoModal();
			return;
		}
		
	}

	BOOL bGet = this->GetImageSource();
	if (bGet){
		m_pApp->GetCurDoc()->ClearSelection();
	}
	else {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}
}
void CAmdEdt_AddImageTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool)
{
	if (m_pThumbBmp) {
		m_pThumbBmp->Release();
		m_pThumbBmp = NULL;
		m_csAddImge = L"";
		m_nSrcWidth = 0;
		m_nSrcHeight = 0;
	}
}
static iAmdEdt_ObjectHandler* _GetImgObjHandler() {
	int n = theApp.GetObjHandlerCount();
	for (int i = 0; i < n; i++) {
		iAmdEdt_ObjectHandler* p = theApp.GetObjHandler(i);
		if (p && PAGEOBJ_IMAGE == p->GetObjType()) {
			return p;
		}
	}
	return NULL;
}

int CAmdEdt_AddImageTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) 
{ 
	if (!m_csAddImge.IsEmpty()) {
		if (!m_pThumbBmp) {
			return FALSE;
		}
		PDSDK_FloatPoint pt;
		pPageView->ViewToPDF(point, pt);

		int nPos = m_csAddImge.ReverseFind(L'.');
		if (-1 == nPos)
			return FALSE;

		
		int nImgW = m_nSrcWidth;
		int nImgH = m_nSrcHeight;
		float rate = 1.0f;
		if (nImgW > 200)
		{
			int t = nImgW;
			nImgW = 200;
			rate = ((float)nImgW) / (float)t;
			nImgH *= rate;
		}
		if (nImgH > 200)
		{
			int t = nImgH;
			nImgH = 200;
			rate = ((float)nImgH) / (float)t;
			nImgW *= rate;
		}

		
		
		
		
		
		PDSDK_FloatRect rcPdf(pt.x, pt.y - (float)nImgH,
			pt.x + (float)nImgW, pt.y);
		CRect rcView;
		pPageView->PDFToView(rcPdf, rcView);
		int dx = point.x - rcView.left;
		int dy = point.y - rcView.top;
		PDSDK_FloatPoint d0, d1;
		pPageView->ViewToPDF(CPoint(0, 0), d0);
		pPageView->ViewToPDF(CPoint(dx, dy), d1);
		float ddx = d1.x - d0.x;
		float ddy = d1.y - d0.y;
		float imgW = rcPdf.right - rcPdf.left;
		float imgH = rcPdf.top - rcPdf.bottom;

		IPDF_PageObject* pImgObj = pPageView->GetPDPage()->AddImage(m_csAddImge,
			rcPdf.left + ddx, rcPdf.bottom + ddy, imgW, imgH, 1);
		if (pImgObj) {
			
			int iObj = pPageView->GetPDPage()->GetZOrder(pImgObj);
			
			if (0 == pImgObj->GetObjID()) {
				int nID = pPageView->GenerateObjID();
				pImgObj->SetObjID(nID);
			}
			CAmdEdt_PageObjUndo_Create* pUndoItem = new CAmdEdt_PageObjUndo_Create(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pImgObj);
			pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);


			pPageView->GetDocument()->ClearSelection();
			m_pApp->SetCurTool(TNAME_EDITPARA, TRUE);
			pPageView->GetContainView()->SetDemoImgObj(pPageView, pImgObj, TRUE);
		
			CAmdEdt_PageObjHandlerParam param(pImgObj, pPageView);
			pPageView->GetDocument()->AddSelection(&param);
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
			pPageView->GetDocument()->SetChanged(TRUE);

			iAmdEdt_ObjectHandler* p = _GetImgObjHandler();
			if (p) {
				p->Object_OnLButtonUp(pPageView, pImgObj, nFlags, point);
			}

			DWORD dwFlag = pPageView->GetModifyFlags();
			pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
		}

		if (m_pThumbBmp) {
			m_pThumbBmp->Release();
			m_pThumbBmp = NULL;
			m_csAddImge = L"";
		}
	}
	return TRUE;
}
int CAmdEdt_AddImageTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) 
{ 
	
	return TRUE; 
}
int CAmdEdt_AddImageTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_AddImageTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) 
{ 
	CPoint ptOld = m_ptCurMouse;
	m_ptCurMouse = point;
	if (m_pThumbBmp) {
		int w = m_pThumbBmp->GetWidth();
		int h = m_pThumbBmp->GetHeight();
		CRect rcOld(ptOld.x, ptOld.y, ptOld.x + w, ptOld.y + h);
		CRect rcNew(point.x, point.y, point.x + w, point.y + h);
		rcOld.InflateRect(12, 12);
		rcNew.InflateRect(12, 12);
		CRect rcInv;
		rcInv.UnionRect(rcOld, rcNew);
		pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);
	}
	
	return TRUE; 
}
int CAmdEdt_AddImageTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_AddImageTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_AddImageTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_AddImageTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) { return FALSE; }

int CAmdEdt_AddImageTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) 
{ 
	if(NULL != m_pThumbBmp) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(hDC);
			
			
			pWinDC->SetDIBits(m_pThumbBmp, m_ptCurMouse.x, m_ptCurMouse.y);
			pWinDC->Release();
		}
		
	}
	return TRUE; 
}

int CAmdEdt_AddImageTool::OnKeyDown(UINT nKeyCode, UINT nFlags) { return FALSE; }
int CAmdEdt_AddImageTool::OnKeyUp(UINT nKeyCode, UINT nFlags) { return FALSE; }
int CAmdEdt_AddImageTool::OnChar(UINT nKeyCode, UINT nFlags) { return FALSE; }

int CAmdEdt_AddImageTool::IsProcessing() { return FALSE; }

int CAmdEdt_AddImageTool::DoCopy() { return FALSE; }
int CAmdEdt_AddImageTool::DoCut() { return FALSE; }
int CAmdEdt_AddImageTool::DoReplace() { return FALSE; }
int CAmdEdt_AddImageTool::DoDelete() { return FALSE; }
int CAmdEdt_AddImageTool::DoPaste() { return FALSE; }