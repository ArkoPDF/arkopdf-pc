#include "pch.h"
#include "tool_sticknote.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../resource.h"
#include "module_annots.h"
#include "annot_undo.h"
#include "../Amd_Language.h"
#include "../floatwnd/annot_panes.h"

static HCURSOR _CreateStickyNoteCursor()
{
	const int W = 32, H = 32;
	BITMAPV5HEADER bi = { 0 };
	bi.bV5Size = sizeof(BITMAPV5HEADER);
	bi.bV5Width = W;
	bi.bV5Height = -H;
	bi.bV5Planes = 1;
	bi.bV5BitCount = 32;
	bi.bV5Compression = BI_BITFIELDS;
	bi.bV5RedMask = 0x00FF0000;
	bi.bV5GreenMask = 0x0000FF00;
	bi.bV5BlueMask = 0x000000FF;
	bi.bV5AlphaMask = 0xFF000000;
	void* pBits = NULL;
	HDC hScreen = ::GetDC(NULL);
	HBITMAP hColor = ::CreateDIBSection(hScreen, (BITMAPINFO*)&bi, DIB_RGB_COLORS, &pBits, NULL, 0);
	HDC hMem = ::CreateCompatibleDC(hScreen);
	HGDIOBJ hOld = ::SelectObject(hMem, hColor);
	memset(pBits, 0, W * H * 4);
	HCURSOR hArrow = ::LoadCursor(NULL, IDC_ARROW);
	::DrawIconEx(hMem, 0, 0, hArrow, 24, 24, 0, NULL, DI_NORMAL);
	{
		Gdiplus::Graphics g(hMem);
		g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		Gdiplus::RectF rc(16.f, 14.f, 13.f, 13.f);
		Gdiplus::SolidBrush brBody(Gdiplus::Color(255, 255, 226, 112));
		Gdiplus::Pen pen(Gdiplus::Color(255, 90, 90, 90), 1.f);
		g.FillRectangle(&brBody, rc);
		g.DrawRectangle(&pen, rc.X, rc.Y, rc.Width, rc.Height);
		Gdiplus::PointF pts[3];
		pts[0].X = rc.GetRight() - 4; pts[0].Y = rc.GetTop();
		pts[1].X = rc.GetRight();     pts[1].Y = rc.GetTop() + 4;
		pts[2].X = rc.GetRight() - 4; pts[2].Y = rc.GetTop() + 4;
		Gdiplus::SolidBrush brFold(Gdiplus::Color(255, 245, 245, 245));
		g.FillPolygon(&brFold, pts, 3);
		g.DrawLine(&pen, rc.X + 3, rc.Y + 6, rc.GetRight() - 3, rc.Y + 6);
		g.DrawLine(&pen, rc.X + 3, rc.Y + 9, rc.GetRight() - 3, rc.Y + 9);
	}
	::SelectObject(hMem, hOld);
	::DeleteDC(hMem);
	::ReleaseDC(NULL, hScreen);
	HBITMAP hMask = ::CreateBitmap(W, H, 1, 1, NULL);
	HDC hMaskDC = ::CreateCompatibleDC(NULL);
	HGDIOBJ hOldMask = ::SelectObject(hMaskDC, hMask);
	::PatBlt(hMaskDC, 0, 0, W, H, BLACKNESS);
	::SelectObject(hMaskDC, hOldMask);
	::DeleteDC(hMaskDC);
	ICONINFO ii = { 0 };
	ii.fIcon = FALSE;
	ii.xHotspot = 0;
	ii.yHotspot = 0;
	ii.hbmMask = hMask;
	ii.hbmColor = hColor;
	HCURSOR hCursor = (HCURSOR)::CreateIconIndirect(&ii);
	::DeleteObject(hColor);
	::DeleteObject(hMask);
	return hCursor;
}

CAmdEdt_StickNoteAnnotTool::CAmdEdt_StickNoteAnnotTool()
{
	m_bProcessing = FALSE;
	m_pApp = NULL;
	m_bPersistant = FALSE;
	m_pColorPane = NULL;
	m_hNoteCursor = NULL;
}
CAmdEdt_StickNoteAnnotTool::~CAmdEdt_StickNoteAnnotTool()
{

}

void CAmdEdt_StickNoteAnnotTool::Init(iAmdEdt_App* pApp) {
	m_pApp = pApp;
}
void CAmdEdt_StickNoteAnnotTool::Destroy() {
	if (m_hNoteCursor) {
		::DestroyCursor(m_hNoteCursor);
		m_hNoteCursor = NULL;
	}
	if (m_pColorPane) {
		m_pColorPane->DestroyWindow();
		delete m_pColorPane;
		m_pColorPane = NULL;
	}
}
const char* CAmdEdt_StickNoteAnnotTool::GetName() {
	return TNAME_NOTE;
}


void CAmdEdt_StickNoteAnnotTool::OnActivate(int bPersistent) {
	m_bPersistant = bPersistent;

	iAmdEdt_Document* pDoc = m_pApp ? m_pApp->GetCurDoc() : NULL;
	if (NULL == pDoc) {
		return;
	}
	if (NULL == m_hNoteCursor) {
		m_hNoteCursor = _CreateStickyNoteCursor();
	}
	iAmdEdt_PageView* pPageView = pDoc->GetCurPageView();
	int nSel = pDoc->GetSelectionCount();
	pDoc->ClearSelection();
	if (nSel) {
		if (pPageView && pPageView->GetContainView()) {
			pPageView->GetContainView()->InvalidateView();
		}
	}

	if (!m_pColorPane && pPageView && pPageView->GetContainView()) {
		m_pColorPane = new CAnnotColorPane(pPageView->GetContainView()->GetWnd());
		m_pColorPane->SetAnnotType(ANNOT_TYPE_TEXT);
		m_pColorPane->Create(IDD_ANNOT_COLOR_PANE, NULL);
		

		UINT uID = ID_MBTN_ANNOT_NOTE;
		m_pColorPane->SetBtnCmdID(uID);
		m_pApp->RegisterPopbarToMainBtn(uID, m_pColorPane);
	
	}
}
void CAmdEdt_StickNoteAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool) {
	if (m_hNoteCursor) {
		::DestroyCursor(m_hNoteCursor);
		m_hNoteCursor = NULL;
	}
	int nSel = m_pApp->GetCurDoc()->GetSelectionCount();
	m_pApp->GetCurDoc()->ClearSelection();
	if (nSel) {
		iAmdEdt_PageView* pPageView = m_pApp->GetCurDoc()->GetCurPageView();
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
}


int CAmdEdt_StickNoteAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {

	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	
	m_bProcessing = TRUE;
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	IPDF_Annot* pNoteAnnot = NULL;
	if (pAnnots) {
		pNoteAnnot = pAnnots->AddAnnot(ANNOT_TYPE_TEXT);
		if (pNoteAnnot) {
			pNoteAnnot->SetBorderWidth(1);
			pNoteAnnot->SetBorderStyle(ANNOT_BORDER_SOLID);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_TEXT);
			unsigned int cur_clr = m_pApp->GetAnnotCurrentColor(ANNOT_TYPE_TEXT);
			pNoteAnnot->SetColor((unsigned int)-1 == cur_clr ? pSetting->m_clrFill : cur_clr);
			pNoteAnnot->SetFillColor((unsigned int)-1 == cur_clr ? pSetting->m_clrFill : cur_clr);
			pNoteAnnot->SetAuthor(pSetting->m_csAuthor);

			pNoteAnnot->SetOpacity(0.8f);
			pNoteAnnot->SetLineStartingStyle(ANNOT_LINE_ENDINGSTYLE_NONE);
			pNoteAnnot->SetLineEndingStyle(ANNOT_LINE_ENDINGSTYLE_NONE);

			PDSDK_FloatPoint pt;
			pPageView->ViewToPDF(point, pt);
			pNoteAnnot->SetAnnotName("Comment");
			PDSDK_FloatPoint ptLB;
			ptLB.x = pt.x;
			ptLB.y = pt.y - 20.f;
			PDSDK_FloatPoint ptRT;
			ptRT.x = pt.x + 20.f;
			ptRT.y = pt.y;
			PDSDK_FloatPoint* arrPoints[2] = { &ptLB, &ptRT };
			pNoteAnnot->SetPoints(arrPoints, 2);
			CStringA csDate = Annot_GenerateDateString();
			pNoteAnnot->SetDate(csDate, 0);
			pNoteAnnot->SetDate(csDate, 1);
			
			

			CRect rcInv;
			PDSDK_FloatRect rcAnnot = pNoteAnnot->GetRect();
			pPageView->PDFToView(rcAnnot, rcInv);
			rcInv.InflateRect(8, 8);
			pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);

			
			IPDF_Annot* pPopup = Annot_CreatPopup(pNoteAnnot, pPageView);
			pPageView->ShowPopupWnd(pNoteAnnot, point, TRUE);

			int index = -1;
			iAmdEdt_PageView* pCurView = pPageView->GetDocument()->GetCurPageView(&index);
			if (pCurView == pPageView) {
				IPDF_Page* pPage = pCurView->GetPDPage();
				if (pPage) {
					void* page_handler = pPage->GetHandler();
					CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pPageView->GetDocument(), index,
						page_handler, pNoteAnnot->GetAnnotHandler(), pPopup ? pPopup->GetAnnotHandler() : NULL);

					pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
				}

			}

			
		
			pPageView->GetContainView()->OnAddAnnot(pPageView, pNoteAnnot);
		}
	}
	m_bProcessing = FALSE;
	if (!m_bPersistant) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}
	if (pNoteAnnot) {
		pPageView->GetDocument()->ClearSelection();
		CAmdEdt_AnnotHandlerParam param(pNoteAnnot, pPageView);
		param.SetSelType("Annot_Note");
		pPageView->GetDocument()->AddSelection(&param);

		pPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	}
	
	
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	if (m_pColorPane) {
		m_pColorPane->ShowWindow(SW_HIDE);
	}
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	::SetCursor(m_hNoteCursor ? m_hNoteCursor : ::LoadCursor(NULL, IDC_ARROW));
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) {
	return TRUE;
}

int CAmdEdt_StickNoteAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) {
	return TRUE;
}

int CAmdEdt_StickNoteAnnotTool::OnKeyDown(UINT nKeyCode, UINT nFlags) {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnKeyUp(UINT nKeyCode, UINT nFlags) {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::OnChar(UINT nKeyCode, UINT nFlags) {
	return TRUE;
}

int CAmdEdt_StickNoteAnnotTool::IsProcessing() {
	return m_bProcessing;
}
iAmdEdt_MousePointHandler* CAmdEdt_StickNoteAnnotTool::GetMousePointHandler()
{
	
	return NULL;
}
int CAmdEdt_StickNoteAnnotTool::DoCopy() {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::DoCut() {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::DoReplace() {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::DoDelete() {
	return TRUE;
}
int CAmdEdt_StickNoteAnnotTool::DoPaste() {
	return TRUE;
}

void CAmdEdt_StickNoteAnnotTool::OnDocActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocDeActive(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocWillOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocDidOpen(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocWillClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocDidClose(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocWillSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocDidSave(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocWillPrint(iAmdEdt_Document* pDoc) {
}
void CAmdEdt_StickNoteAnnotTool::OnDocDidPrint(iAmdEdt_Document* pDoc) {
}