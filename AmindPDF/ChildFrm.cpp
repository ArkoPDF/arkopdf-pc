



#include "pch.h"
#include "framework.h"
#include "AmindPDF.h"

#include "ChildFrm.h"
#include "MainFrm.h"
#include "AmindPDFDoc.h"
#include "AmindPDFView.h"
#include "showview.h"
#include "pdfview.h"
#include "floatwnd/annot_panes.h"
#include "pdfnavpanel.h"
#include "rightpanel.h"
#include "navviews/pagethumbview.h"
#include "dlgs_prompt.h"
#include "dlg_pdfagent.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif



IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWndEx)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWndEx)
	ON_WM_ACTIVATE()
	ON_WM_CHILDACTIVATE()
	ON_WM_MDIACTIVATE()
	ON_WM_CLOSE()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_WINDOWPOSCHANGING()
	ON_MESSAGE(WM_MDIMAXIMIZE, OnMdiMaximize)
	ON_MESSAGE(WM_USER_APP_DOC_ACTIVE, OnDocActiveAsync)
END_MESSAGE_MAP()



CChildFrame::CChildFrame() noexcept
{
	
	m_pAmdEdtView = NULL;
}

CChildFrame::~CChildFrame()
{
}


BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style |= WS_VISIBLE | WS_MAXIMIZE;
	cs.style &= ~WS_SYSMENU;
	cs.style &= ~FWS_ADDTOTITLE;
	cs.style |= WS_CLIPCHILDREN;
	cs.style &= ~(WS_THICKFRAME | WS_MINIMIZE);
	
	return CMDIChildWndEx::PreCreateWindow(cs);
	
}



#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWndEx::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWndEx::Dump(dc);
}
#endif 




void CChildFrame::ActivateFrame(int nCmdShow)
{
	nCmdShow = SW_SHOWMAXIMIZED;
	CMDIChildWndEx::ActivateFrame(nCmdShow);
}
void CChildFrame::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	lpwndpos->flags |=
		SWP_NOCOPYBITS |
		SWP_NOREDRAW |
		SWP_NOACTIVATE;

	CMDIChildWnd::OnWindowPosChanging(lpwndpos);
}
LRESULT CChildFrame::OnMdiMaximize(WPARAM wParam, LPARAM lParam)
{
	return CMDIChildWnd::DefWindowProc(WM_MDIMAXIMIZE, wParam, lParam);
}
void CChildFrame::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CMDIChildWndEx::OnActivate(nState, pWndOther, bMinimized);

	
	


}


void CChildFrame::OnChildActivate()
{
	CMDIChildWndEx::OnChildActivate();

	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm) {
		CDocument* pDoc = this->GetActiveDocument();
		if (pDoc) {
			POSITION pos = pDoc->GetFirstViewPosition();
			while (pos) {
				CView* pView = pDoc->GetNextView(pos);
				if (pView && pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
					pFrm->SetToolPaneCmdTargetWnd(pView);
					
					if (pFrm->GetAgentDlg() != NULL) {
						CAmdEdt_PDFView* pPDF = ((CAmindPDFView*)pView)->GetPDFView();
						CAmindPDFDoc* pDoc = (pPDF != NULL) ? pPDF->GetAmdEdtDoc() : NULL;
						pFrm->GetAgentDlg()->SetDocContextFromDoc(pDoc);
					}
				}
			}
		}
	}
}


void CChildFrame::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (!pFrm) return;
	if (pFrm && !pFrm->CanMDIActive()) {
		return;
	}
	CMDIChildWndEx::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);
	

	if (bActivate && pActivateWnd) {
		CChildFrame* pActivateChildFrm = (CChildFrame*)pActivateWnd;
		CView* pView = (CView*)pActivateChildFrm->m_pAmdEdtView;
		if (pView) {
			if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
				CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
				pFrm->SetToolPaneCmdTargetWnd(pView);
				pFrm->SetCurActiveAmdView(pAmndPDView);
				CAmindPDFDoc* pDoc = pAmndPDView->GetDocument();
				if (pDoc && pDoc->GetPDDoc()) {
					PostMessage(WM_USER_APP_DOC_ACTIVE, (WPARAM)pDoc);
				}
			}
		}
	}
	else if (!bActivate && pDeactivateWnd) {
		CChildFrame* pDeactiveChild = (CChildFrame*)pDeactivateWnd;
		CView* pView = (CView*)pDeactiveChild->m_pAmdEdtView;
		if (pView) {
			if (pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
				CAmindPDFView* pAmndPDView = (CAmindPDFView*)pView;
				CAmindPDFDoc* pDoc = pAmndPDView->GetDocument();
				if (pDoc && pDoc->GetPDDoc()) {
					theApp.OnDocDeActive(pDoc);
				}
			}
		}
	}
}


void CChildFrame::OnClose()
{
	
	CAnnotContextPane::DestroyAllContextPanes();

	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CAmindPDFDoc* pCurDoc = (CAmindPDFDoc*)GetActiveDocument();
	if (!pCurDoc) {
		if (pMFrm->GetActivePDFView()) {
			pCurDoc = pMFrm->GetActivePDFView()->GetAmdEdtDoc();
		}
	}
	
	if (pCurDoc) {
	
		if(pCurDoc->IsChanged()){
			CString csDoc = pCurDoc->GetTitle();
			CAmdEdt_SavePromptDlg dlg(csDoc, this);
			int nRet = dlg.DoModal();
			if (IDCANCEL == nRet) {
				pMFrm->SetTabCloseCanceled(this, TRUE);
				return;
			}
			else if (IDOK == nRet) {
				pCurDoc->Save();
			}
		}
	}
	
	pMFrm->SetTabCloseCanceled(this, TRUE);
	CMDIChildWndEx::OnClose();
	
}


int CChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	
	this->ModifyStyleEx(WS_EX_CLIENTEDGE, 0);
	return 0;
}


void CChildFrame::OnDestroy()
{
	CMDIChildWndEx::OnDestroy();

	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	pMFrm->SetTabCloseCanceled(this, FALSE);

	if (NULL == pMFrm->MDIGetActive()) {
		pMFrm->SetToolPaneCmdTargetWnd(NULL);
	}
}
CDocument* CChildFrame::GetActiveDocument()
{
	CAmindPDFDoc * pDoc = NULL;
	CView* pActiveView = this->GetActiveView();
	if (pActiveView) {
		if (pActiveView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			CAmindPDFView* pShowView = (CAmindPDFView*)pActiveView;
			pDoc = pShowView->GetDocument();

		}else if (pActiveView->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pActiveView;
			pDoc = pShowView->GetAmdEdtDoc();

		}
		else if (pActiveView->IsKindOf(RUNTIME_CLASS(CAmdEdt_PDFView))) {
			CAmdEdt_PDFView* pShowView = (CAmdEdt_PDFView*)pActiveView;
			pDoc = pShowView->GetAmdEdtDoc();
		}
		else if (pActiveView->IsKindOf(RUNTIME_CLASS(CAmdEdt_NavPanelView))) {
			CAmdEdt_NavPanelView* pShowView = (CAmdEdt_NavPanelView*)pActiveView;
			pDoc = pShowView->GetAmdEdtDoc();
		}
		else if (pActiveView->IsKindOf(RUNTIME_CLASS(CAmdEdt_RightPanelView))) {
			CAmdEdt_RightPanelView* pShowView = (CAmdEdt_RightPanelView*)pActiveView;
			pDoc = pShowView->GetAmdEdtDoc();
		}
		else if (pActiveView->IsKindOf(RUNTIME_CLASS(CAmdEdt_NavPageThumbnView))) {
			CAmdEdt_NavPageThumbnView* pShowView = (CAmdEdt_NavPageThumbnView*)pActiveView;
			pDoc = pShowView->GetAmdEdtDoc();
		}
	}
	return pDoc;
}
CString CChildFrame::GetPDFDocName()
{
	CString strWindowText;
	CAmindPDFDoc * pDoc = (CAmindPDFDoc*)this->GetActiveDocument();
	if (pDoc) {
		return pDoc->GetTitle();
	}
	else {
		






	}
	

	GetWindowText(strWindowText);
	return strWindowText;
}

BOOL CChildFrame::OnEraseBkgnd(CDC* pDC)
{
	CRect rcChild;
	GetClientRect(rcChild);
	pDC->FillSolidRect(rcChild, RGB(255, 255, 255)); 
	return TRUE;
}

LRESULT CChildFrame::OnDocActiveAsync(WPARAM wParam, LPARAM lParam)
{
	CAmindPDFDoc* pDoc = (CAmindPDFDoc*)wParam;
	if (pDoc) {
		theApp.OnDocActive(pDoc);
	}
	return 0;
}
