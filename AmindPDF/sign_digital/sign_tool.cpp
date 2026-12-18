#include "pch.h"
#include "sign_tool.h"

#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../pdfview.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_SignatureTool::CAmdEdt_SignatureTool()
	: m_pApp(NULL), m_pCurPageView(NULL), m_bLbtnDown(FALSE)
{
	m_rcCur.SetRectEmpty();
}

CAmdEdt_SignatureTool::~CAmdEdt_SignatureTool()
{
}

void CAmdEdt_SignatureTool::Init(iAmdEdt_App* pApp) { m_pApp = pApp; }
void CAmdEdt_SignatureTool::Destroy() {}

const char* CAmdEdt_SignatureTool::GetName()
{
	return TNAME_SIGNATURE;
}

void CAmdEdt_SignatureTool::OnActivate(int)
{
	if (m_pApp) {
		iAmdEdt_Document* pDoc = m_pApp->GetCurDoc();
		if (pDoc) pDoc->ClearSelection();
	}
}

void CAmdEdt_SignatureTool::OnDeactivate(iAmdEdt_Tool*)
{
	m_pCurPageView = NULL;
	m_bLbtnDown = FALSE;
	m_rcCur.SetRectEmpty();
}

int CAmdEdt_SignatureTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT, const CPoint& point)
{
	if (NULL == pPageView || NULL == pPageView->GetDocument()) return FALSE;
	m_pCurPageView = pPageView;
	m_ptStart = point;
	m_rcCur.SetRectEmpty();
	m_bLbtnDown = TRUE;
	if (pPageView->GetContainView()) pPageView->GetContainView()->InvalidateView();
	return TRUE;
}

int CAmdEdt_SignatureTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT, const CPoint& point)
{
	::SetCursor(::LoadCursor(NULL, IDC_CROSS));
	if (!m_bLbtnDown || m_pCurPageView != pPageView) return FALSE;
	m_rcCur = CRect(m_ptStart, point);
	m_rcCur.NormalizeRect();
	if (pPageView->GetContainView()) pPageView->GetContainView()->InvalidateView();
	return TRUE;
}

int CAmdEdt_SignatureTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT, const CPoint& point)
{
	if (!m_bLbtnDown || NULL == pPageView) return FALSE;
	m_bLbtnDown = FALSE;
	CRect rc(m_ptStart, point);
	rc.NormalizeRect();
	m_rcCur = rc;
	if (pPageView->GetContainView()) pPageView->GetContainView()->InvalidateView();

	if (rc.Width() >= 60 && rc.Height() >= 30) {
		CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)pPageView->GetContainView();
		if (pView) {
			pView->OnSignaturePlaced(pPageView, rc);
		}
	}
	m_rcCur.SetRectEmpty();
	m_pCurPageView = NULL;
	return TRUE;
}

int CAmdEdt_SignatureTool::OnLButtonDblClk(iAmdEdt_PageView*, UINT, const CPoint&) { return FALSE; }
int CAmdEdt_SignatureTool::OnRButtonDown(iAmdEdt_PageView*, UINT, const CPoint&) { return FALSE; }
int CAmdEdt_SignatureTool::OnRButtonUp(iAmdEdt_PageView*, UINT, const CPoint&) { return FALSE; }
int CAmdEdt_SignatureTool::OnRButtonDblClk(iAmdEdt_PageView*, UINT, const CPoint&) { return FALSE; }
int CAmdEdt_SignatureTool::OnMouseWheel(iAmdEdt_PageView*, UINT, short, const CPoint&) { return FALSE; }

int CAmdEdt_SignatureTool::OnDraw(iAmdEdt_PageView*, HDC hDC)
{
	if (!m_bLbtnDown || m_rcCur.IsRectEmpty() || NULL == hDC) return FALSE;
	CSkinMgr* pSkin = CSkinMgr::Get();
	Gdiplus::Graphics g(hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	Gdiplus::Pen pen(pSkin ? pSkin->m_clrAccent : Gdiplus::Color(255, 116, 121, 255), 1);
	pen.SetDashStyle(Gdiplus::DashStyleDash);
	g.DrawRectangle(&pen, m_rcCur.left, m_rcCur.top, m_rcCur.Width(), m_rcCur.Height());
	return TRUE;
}

int CAmdEdt_SignatureTool::OnKeyDown(UINT nKeyCode, UINT)
{
	if (nKeyCode == VK_ESCAPE) {
		if (m_pApp) m_pApp->SetCurTool(TNAME_HAND, TRUE);
		return TRUE;
	}
	return FALSE;
}

int CAmdEdt_SignatureTool::IsProcessing() { return m_bLbtnDown; }
iAmdEdt_MousePointHandler* CAmdEdt_SignatureTool::GetMousePointHandler() { return NULL; }
int CAmdEdt_SignatureTool::DoCopy(iAmdEdt_PageView*) { return FALSE; }
int CAmdEdt_SignatureTool::DoCut(iAmdEdt_PageView*) { return FALSE; }
int CAmdEdt_SignatureTool::DoReplace(iAmdEdt_PageView*) { return FALSE; }
int CAmdEdt_SignatureTool::DoDelete(iAmdEdt_PageView*) { return FALSE; }
int CAmdEdt_SignatureTool::DoPaste(iAmdEdt_PageView*) { return FALSE; }
