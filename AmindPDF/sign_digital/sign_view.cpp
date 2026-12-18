#include "pch.h"
#include "sign_view.h"
#include "sign_panel.h"
#include "../pdfview.h"
#include "../rightpanel.h"
#include "../AmindPDF.h"

IMPLEMENT_DYNCREATE(CAmdEdt_SignatureView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_SignatureView, CView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

CAmdEdt_SignatureView::CAmdEdt_SignatureView()
	: m_pPanel(NULL)
	, m_pAmdEdtDoc(NULL)
	, m_pPDFView(NULL)
{
}

CAmdEdt_SignatureView::~CAmdEdt_SignatureView()
{
}

int CAmdEdt_SignatureView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1) return -1;
	m_pPanel = new CSignaturePanelDlg(this);
	if (!m_pPanel->CreatePanel(this)) {
		delete m_pPanel;
		m_pPanel = NULL;
		return -1;
	}
	m_pPanel->ShowWindow(SW_SHOW);
	return 0;
}

void CAmdEdt_SignatureView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	if (m_pPanel && m_pPanel->GetSafeHwnd()) {
		m_pPanel->MoveWindow(0, 0, cx, cy);
	}
}

void CAmdEdt_SignatureView::OnDestroy()
{
	if (m_pPanel) {
		if (m_pPanel->GetSafeHwnd()) m_pPanel->DestroyWindow();
		delete m_pPanel;
		m_pPanel = NULL;
	}
	CView::OnDestroy();
}

void CAmdEdt_SignatureView::HidePanel()
{
	if (m_pPDFView) {
		m_pPDFView->ShowRightPanel(FALSE, TYPE_RIGHT_PANE_SIGNATURE, NULL,
			theApp.GetTool(TNAME_SELECTTEXT));
	}
}

void CAmdEdt_SignatureView::Refresh(BOOL bForce)
{
	if (m_pPanel && m_pPanel->GetSafeHwnd()) m_pPanel->Refresh(bForce);
}
