#include "pch.h"
#include "redact_view.h"
#include "redact_panel.h"
#include "../pdfview.h"
#include "../rightpanel.h"
#include "../AmindPDF.h"

IMPLEMENT_DYNCREATE(CAmdEdt_RedactView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_RedactView, CView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

CAmdEdt_RedactView::CAmdEdt_RedactView()
	: m_pPanel(NULL)
	, m_pAmdEdtDoc(NULL)
	, m_pPDFView(NULL)
{
}

CAmdEdt_RedactView::~CAmdEdt_RedactView()
{
}

int CAmdEdt_RedactView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}
	m_pPanel = new CRedactPanelDlg(this);
	if (!m_pPanel->CreatePanel(this)) {
		delete m_pPanel;
		m_pPanel = NULL;
		return -1;
	}
	m_pPanel->ShowWindow(SW_SHOW);
	return 0;
}

void CAmdEdt_RedactView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	if (m_pPanel && m_pPanel->GetSafeHwnd()) {
		m_pPanel->MoveWindow(0, 0, cx, cy);
	}
}

void CAmdEdt_RedactView::OnDestroy()
{
	if (m_pPanel) {
		if (m_pPanel->GetSafeHwnd()) {
			m_pPanel->DestroyWindow();
		}
		delete m_pPanel;
		m_pPanel = NULL;
	}
	CView::OnDestroy();
}

void CAmdEdt_RedactView::HidePanel()
{
	if (m_pPDFView) {
		m_pPDFView->ShowRightPanel(FALSE, TYPE_RIGHT_PANE_REDACT, NULL,
			theApp.GetTool(TNAME_SELECTTEXT));
	}
}

void CAmdEdt_RedactView::Refresh(BOOL bForce)
{
	if (m_pPanel && m_pPanel->GetSafeHwnd()) {
		m_pPanel->Refresh(bForce);
	}
}
