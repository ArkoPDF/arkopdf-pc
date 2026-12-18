#include "pch.h"
#include "../AmindPDFDoc.h"
#include "AmdEdt_AnnotPropertiesView.h"
#include "../Resource.h"
#include "rightpanelbtns.h"
#include "../Amd_Language.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../titlebar/SkinManager.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../rightpanel.h"
#include "thumbbar_widgets.h"

#include "../internalSDK/iAmdEdt_Handlers.h"
#include "../Utilities.h"


IMPLEMENT_DYNCREATE(CAmdEdt_AnnotPropertyView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_AnnotPropertyView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_TIMER()
	ON_WM_VSCROLL()
	ON_WM_ERASEBKGND()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnUserMsgComboSelChange)
	ON_MESSAGE(UMSG_LISTBOX_ITEM_HOVERING, OnUserMsgComboItemOvering)

	ON_COMMAND(ID_FORMAT_TEXTCOLOR, OnColor)
	ON_COMMAND(ID_RP_TEXT_CORLOR1, OnColor1)
	ON_COMMAND(ID_RP_TEXT_CORLOR2, OnColor2)
	ON_COMMAND(ID_RP_TEXT_CORLOR3, OnColor3)
	ON_COMMAND(ID_RP_TEXT_CORLOR4, OnColor4)
	ON_COMMAND(ID_RP_TEXT_CORLOR5, OnColor5)

	ON_COMMAND(ID_RP_ANNOT_FILL_SELCORLOR, OnFillColor)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR1, OnFillColor1)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR2, OnFillColor2)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR3, OnFillColor3)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR4, OnFillColor4)
	ON_COMMAND(ID_RP_ANNOT_FILL_CORLOR5, OnFillColor5)
	ON_COMMAND(ID_PANEL_THUBN_ANNOT_LINEWIDTH, OnThumbLineWidth)
	ON_COMMAND(ID_PANEL_THUBN_ANNOT_STROKECOLOR, OnThumbColor)
	ON_COMMAND(ID_PANEL_THUBN_ANNOT_FILLCOLOR, OnThumbFillColor)
	ON_COMMAND(ID_EDIT_UNDO, &CAmdEdt_AnnotPropertyView::OnEditUndo)
	ON_COMMAND(ID_EDIT_REDO, &CAmdEdt_AnnotPropertyView::OnEditRedo)
END_MESSAGE_MAP()

CAmdEdt_AnnotPropertyView::CAmdEdt_AnnotPropertyView()
{
	m_pAmdEdtDoc = NULL;
	m_pStrokeClrGroup = NULL;
	m_pFillClrGroup = NULL;
	m_pCurHoveringBtn = NULL;
	m_pCurSelBtn = NULL;
	m_nCurAnnotType = ANNOT_TYPE_UNKNOW;
	m_uStatus = 0;
	m_pLeftNavView = NULL;
	m_pThmbnGroup = NULL;
	m_pAnnot = NULL;
	m_pPageView = NULL;
	m_pCurHoveringGroup = NULL;
	m_iCurOveringLineItem = -1;
	m_clrStroke = RGB(255, 255, 255);
	m_clrFill = RGB(255, 255, 255);
}
CAmdEdt_AnnotPropertyView::~CAmdEdt_AnnotPropertyView()
{

}
void CAmdEdt_AnnotPropertyView::InitUI()
{
	if (NULL == m_pAnnot) {
		return;
	}

	BOOL bMatch = FALSE;
	float line_width = m_pAnnot->GetBorderWidth();
	int nItems = m_cmbLineWidth.GetCount();
	for (int i = 0; i < nItems; i++) {
		int w = m_cmbLineWidth.GetItemData(i);
		int width = int(line_width + 0.5f);
		if (w == width) {
			m_cmbLineWidth.SetCurSel(i);
			bMatch = TRUE;
			break;
		}
	}
	if (!bMatch) {
		CString cs;
		cs.Format(L"%2f", line_width);
		m_cmbLineWidth.SetWindowText(cs);
	}
	unsigned int clrBorder;
	BOOL bBorder = m_pAnnot->GetColor(clrBorder);
	unsigned int clrFill;
	BOOL bFill = m_pAnnot->GetColor(clrFill);
	CAmdEdt_ColorBtn* pStrokeBtn = (CAmdEdt_ColorBtn*)m_pStrokeClrGroup->GetBtnByCmdID(ID_FORMAT_TEXTCOLOR);
	if (pStrokeBtn && pStrokeBtn->IsVisible()) {
		pStrokeBtn->SetClr(clrBorder);
	}
	CAmdEdt_ColorBtn* pFillBtn = (CAmdEdt_ColorBtn*)m_pFillClrGroup->GetBtnByCmdID(ID_RP_ANNOT_FILL_SELCORLOR);
	if (pFillBtn && pFillBtn->IsVisible()) {
		int nType = m_pAnnot->GetType();
		if (nType == ANNOT_TYPE_HIGHLIGHT
			|| nType == ANNOT_TYPE_UNDERLINE
			|| nType == ANNOT_TYPE_SQUIGGLY
			|| nType == ANNOT_TYPE_STRIKEOUT
			|| nType == ANNOT_TYPE_CARET) {
			pFillBtn->SetTransparence(FALSE);
			pFillBtn->SetClr(clrBorder);
		}
		else {
			if (bFill) {
				pFillBtn->SetTransparence(FALSE);
				pFillBtn->SetClr(clrFill);
			}
			else {
				pFillBtn->SetTransparence(TRUE);
			}
		}
	}
}
void CAmdEdt_AnnotPropertyView::EnableCtrls()
{
	int nType = ANNOT_TYPE_UNKNOW;
	if (NULL == m_pAnnot) {
		nType = ANNOT_TYPE_HIGHLIGHT;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool) {
			CStringA csName = pCurTool->GetName();
			if (0 == csName.CompareNoCase(TNAME_HIGHLIGHT)) {
				nType = ANNOT_TYPE_HIGHLIGHT;
			}
			else if (0 == csName.CompareNoCase(TNAME_ARROW)) {
				nType = ANNOT_TYPE_LINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_LINE)) {
				nType = ANNOT_TYPE_LINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_RECTANGLE)) {
				nType = ANNOT_TYPE_SQUARE;
			}
			else if (0 == csName.CompareNoCase(TNAME_ELLIPSE)) {
				nType = ANNOT_TYPE_CIRCLE;
			}
			else if (0 == csName.CompareNoCase(TNAME_POLYGON)) {
				nType = ANNOT_TYPE_POLYGON;
			}
			else if (0 == csName.CompareNoCase(TNAME_CLOUDY)) {
				nType = ANNOT_TYPE_POLYGON;
			}
			else if (0 == csName.CompareNoCase(TNAME_POLYLINE)) {
				nType = ANNOT_TYPE_POLYLINE;
			}
			
			else if (0 == csName.CompareNoCase(TNAME_DISTANCE)) {
				nType = ANNOT_TYPE_LINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_PERIMETER)) {
				nType = ANNOT_TYPE_POLYLINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_AREA)) {
				nType = ANNOT_TYPE_POLYGON;
			}
			
			else if (0 == csName.CompareNoCase(TNAME_TEXTBOX)
				|| 0 == csName.CompareNoCase(TNAME_TYPEWRITER)
				|| 0 == csName.CompareNoCase(TNAME_CALLOUT)) {
				nType = ANNOT_TYPE_FREETEXT;
			}
			else if (0 == csName.CompareNoCase(TNAME_INK)) {
				nType = ANNOT_TYPE_INK;
			}
			else if (0 == csName.CompareNoCase(TNAME_UNDERLINE)) {
				nType = ANNOT_TYPE_UNDERLINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_STRIKEOUT)) {
				nType = ANNOT_TYPE_STRIKEOUT;
			}
			else if (0 == csName.CompareNoCase(TNAME_SQUIGGLY)) {
				nType = ANNOT_TYPE_SQUIGGLY;
			}
			else if (0 == csName.CompareNoCase(TNAME_REPLACE)) {
				nType = ANNOT_TYPE_REPLACE;
			}
			else if (0 == csName.CompareNoCase(TNAME_CARET)) {
				nType = ANNOT_TYPE_CARET;
			}
			else if (0 == csName.CompareNoCase(TNAME_AREAHIGHLIGHT)) {
				nType = ANNOT_TYPE_HILIGHTAREA;
			}
			else if (0 == csName.CompareNoCase(TNAME_NOTE)) {
				nType = ANNOT_TYPE_TEXT;
			}
		}
		
		





		m_pCurHoveringBtn = NULL;
		m_pCurSelBtn = NULL;
	}
	else {
		nType = m_pAnnot->GetType();
	}

	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		if (m_cmbLineWidth.GetSafeHwnd()) {
			m_cmbLineWidth.ShowWindow(SW_HIDE);
		}
		m_pStrokeClrGroup->SetVisible(FALSE);
		m_pFillClrGroup->SetVisible(FALSE);
		m_pThmbnGroup->SetVisible(TRUE);
		
		int nBtns = m_pThmbnGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtn(i);
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				m_TipCtrl.DelTool(this, pBtn->GetCmdID());
				m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
			}
		}
		if (nType == ANNOT_TYPE_LINE
			|| nType == ANNOT_TYPE_POLYLINE
			|| nType == ANNOT_TYPE_INK
			|| nType == ANNOT_TYPE_HIGHLIGHT
			|| nType == ANNOT_TYPE_UNDERLINE
			|| nType == ANNOT_TYPE_SQUIGGLY
			|| nType == ANNOT_TYPE_STRIKEOUT
			|| nType == ANNOT_TYPE_CARET) {


			if (nType == ANNOT_TYPE_LINE || nType == ANNOT_TYPE_POLYLINE
				|| nType == ANNOT_TYPE_INK) {
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_LINEWIDTH)->SetVisible(TRUE);
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_STROKECOLOR)->SetVisible(TRUE);
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_FILLCOLOR)->SetVisible(FALSE);
			}
			else {
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_LINEWIDTH)->SetVisible(FALSE);
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_STROKECOLOR)->SetVisible(FALSE);
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_FILLCOLOR)->SetVisible(TRUE);
			}
		}
		else if (nType == ANNOT_TYPE_SQUARE
			|| nType == ANNOT_TYPE_CIRCLE
			|| nType == ANNOT_TYPE_POLYGON) {
			|| nType == ANNOT_TYPE_FREETEXT) {

			m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_LINEWIDTH)->SetVisible(TRUE);
			m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_STROKECOLOR)->SetVisible(TRUE);
			m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_FILLCOLOR)->SetVisible(TRUE);
		}


	}
	else {
		m_pThmbnGroup->SetVisible(FALSE);
		if (nType == ANNOT_TYPE_LINE
			|| nType == ANNOT_TYPE_POLYLINE
			|| nType == ANNOT_TYPE_INK
			|| nType == ANNOT_TYPE_HIGHLIGHT
			|| nType == ANNOT_TYPE_UNDERLINE
			|| nType == ANNOT_TYPE_SQUIGGLY
			|| nType == ANNOT_TYPE_STRIKEOUT
			|| nType == ANNOT_TYPE_CARET) {


			if (nType == ANNOT_TYPE_LINE || nType == ANNOT_TYPE_POLYLINE
				|| nType == ANNOT_TYPE_INK) {
				m_pStrokeClrGroup->SetVisible(TRUE);
				m_pFillClrGroup->SetVisible(FALSE);
				m_cmbLineWidth.ShowWindow(SW_SHOW);
				BOOL bVis = m_cmbLineWidth.IsWindowVisible();
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_FILLCOLOR)->SetVisible(FALSE);
			}
			else {
				m_pStrokeClrGroup->SetVisible(FALSE);
				m_pFillClrGroup->SetVisible(TRUE);
				m_cmbLineWidth.ShowWindow(SW_HIDE);
				m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_FILLCOLOR)->SetVisible(TRUE);
			}
		}
		else if (nType == ANNOT_TYPE_SQUARE
			|| nType == ANNOT_TYPE_CIRCLE
			|| nType == ANNOT_TYPE_POLYGON) {
			|| nType == ANNOT_TYPE_FREETEXT) {

			m_cmbLineWidth.ShowWindow(SW_SHOW);
			m_pStrokeClrGroup->SetVisible(TRUE);
			m_pFillClrGroup->SetVisible(TRUE);
			m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_FILLCOLOR)->SetVisible(TRUE);
		}
		else {
			m_cmbLineWidth.ShowWindow(SW_HIDE);
			m_pStrokeClrGroup->SetVisible(FALSE);
			m_pFillClrGroup->SetVisible(FALSE);
			m_pCurHoveringBtn = NULL;
			m_pCurSelBtn = NULL;
		}
	}

	this->Invalidate();
}
void CAmdEdt_AnnotPropertyView::SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw)
{
	m_pPageView = pPageView;
	m_pAnnot = pAnnot;

	
	EnableCtrls();

	
	int width, height;
	CalcLayoutSize(width, height);
	
	InitUI();

	if (bReDraw && !m_rcDemoArea.IsRectEmpty()) {
		
		Invalidate();
	}

}
void CAmdEdt_AnnotPropertyView::CalcLayoutSize(int& width, int& height)
{
	float xScale = 0.f; float yScale = 0.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	CRect rcClient;
	this->GetClientRect(&rcClient);
	int nLeftMargin = 1 * scale;

	CRect rcCur;
	int nDemoHeight = 120 * scale;
	m_rcDemoArea = rcClient;
	m_rcDemoArea.left = (rcClient.Width() - nDemoHeight) / 2;
	m_rcDemoArea.right = m_rcDemoArea.left + nDemoHeight;
	m_rcDemoArea.bottom = rcClient.top + nDemoHeight;
	rcCur = m_rcDemoArea;

	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		m_pThmbnGroup->SetStartPos(CPoint(nLeftMargin, 0), TRUE);
		CRect rcGroup = m_pThmbnGroup->GetRect();
		width = rcGroup.Width();
		height = rcGroup.Height();
		
		return;
	}
	nLeftMargin = 12 * scale;
	int nBlockSpace = 64 * scale;
	int nLineSpace = 12 * scale;
	int nLineHeight = 20 * scale;
	
	
	int nType = ANNOT_TYPE_UNKNOW;
	if (NULL == m_pAnnot) {
		nType = ANNOT_TYPE_HIGHLIGHT;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool) {
			CStringA csName = pCurTool->GetName();
			if (0 == csName.CompareNoCase(TNAME_HIGHLIGHT)) {
				nType = ANNOT_TYPE_HIGHLIGHT;
			}
			else if (0 == csName.CompareNoCase(TNAME_ARROW)) {
				nType = ANNOT_TYPE_LINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_LINE)) {
				nType = ANNOT_TYPE_LINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_RECTANGLE)) {
				nType = ANNOT_TYPE_SQUARE;
			}
			else if (0 == csName.CompareNoCase(TNAME_ELLIPSE)) {
				nType = ANNOT_TYPE_CIRCLE;
			}
			else if (0 == csName.CompareNoCase(TNAME_POLYGON)) {
				nType = ANNOT_TYPE_POLYGON;
			}
			else if (0 == csName.CompareNoCase(TNAME_CLOUDY)) {
				nType = ANNOT_TYPE_POLYGON;
			}
			else if (0 == csName.CompareNoCase(TNAME_POLYLINE)) {
				nType = ANNOT_TYPE_POLYLINE;
			}
			
			else if (0 == csName.CompareNoCase(TNAME_DISTANCE)) {
				nType = ANNOT_TYPE_LINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_PERIMETER)) {
				nType = ANNOT_TYPE_POLYLINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_AREA)) {
				nType = ANNOT_TYPE_POLYGON;
			}
			
			else if (0 == csName.CompareNoCase(TNAME_TEXTBOX)
				|| 0 == csName.CompareNoCase(TNAME_TYPEWRITER)
				|| 0 == csName.CompareNoCase(TNAME_CALLOUT)) {
				nType = ANNOT_TYPE_FREETEXT;
			}
			else if (0 == csName.CompareNoCase(TNAME_INK)) {
				nType = ANNOT_TYPE_INK;
			}
			else if (0 == csName.CompareNoCase(TNAME_UNDERLINE)) {
				nType = ANNOT_TYPE_UNDERLINE;
			}
			else if (0 == csName.CompareNoCase(TNAME_STRIKEOUT)) {
				nType = ANNOT_TYPE_STRIKEOUT;
			}
			else if (0 == csName.CompareNoCase(TNAME_SQUIGGLY)) {
				nType = ANNOT_TYPE_SQUIGGLY;
			}
			else if (0 == csName.CompareNoCase(TNAME_REPLACE)) {
				nType = ANNOT_TYPE_REPLACE;
			}
			else if (0 == csName.CompareNoCase(TNAME_CARET)) {
				nType = ANNOT_TYPE_CARET;
			}
			else if (0 == csName.CompareNoCase(TNAME_AREAHIGHLIGHT)) {
				nType = ANNOT_TYPE_HILIGHTAREA;
			}
			else if (0 == csName.CompareNoCase(TNAME_NOTE)) {
				nType = ANNOT_TYPE_TEXT;
			}
		}
		
		





		m_pCurHoveringBtn = NULL;
		m_pCurSelBtn = NULL;
	}
	else {
		nType = m_pAnnot->GetType();
	}

	BOOL bShowLineWidthCtrl = TRUE;
	if(nType == ANNOT_TYPE_LINE
		|| nType == ANNOT_TYPE_POLYLINE
		|| nType == ANNOT_TYPE_INK
		|| nType == ANNOT_TYPE_SQUARE
		|| nType == ANNOT_TYPE_CIRCLE
		|| nType == ANNOT_TYPE_POLYGON
		|| nType == ANNOT_TYPE_FREETEXT) {
		bShowLineWidthCtrl = TRUE;
	}
	else {
		bShowLineWidthCtrl = FALSE;
	}
	if (bShowLineWidthCtrl) {
		m_rcLineWidthLable = rcClient;
		m_rcLineWidthLable.left += nLeftMargin;
		m_rcLineWidthLable.top = rcCur.bottom + nBlockSpace;
		m_rcLineWidthLable.bottom = m_rcLineWidthLable.top + 20 * scale;
		CRect rcCmbLineWidth = m_rcLineWidthLable;
		rcCmbLineWidth.top = m_rcLineWidthLable.bottom + nLineSpace;
		rcCmbLineWidth.bottom = rcCmbLineWidth.top + 200;
		rcCur = rcCmbLineWidth;
		if (m_cmbLineWidth.GetSafeHwnd()) {
			m_cmbLineWidth.MoveWindow(rcCmbLineWidth);
		}
	}
	

	int left = rcClient.left + nLeftMargin;
	if (m_pStrokeClrGroup->IsVisible()) {
		m_rcStrokeClrLable = rcClient;
		m_rcStrokeClrLable.left = left;
		m_rcStrokeClrLable.top = rcCur.bottom + nLineSpace - (bShowLineWidthCtrl ? 120 : 0);
		m_rcStrokeClrLable.bottom = m_rcStrokeClrLable.top + 20 * scale;
		rcCur = m_rcStrokeClrLable;

		CPoint ptStart(left, rcCur.bottom + nLineSpace);
		m_pStrokeClrGroup->SetStartPos(ptStart, TRUE);
		CRect rcStroke = m_pStrokeClrGroup->GetRect();
		width = rcStroke.Width();
		rcCur = rcStroke;
	}
	
	if (m_pFillClrGroup->IsVisible()) {
		m_rcFillColorLable = rcClient;
		m_rcFillColorLable.left = left;
		m_rcFillColorLable.top = rcCur.bottom + nLineSpace;
		m_rcFillColorLable.bottom = m_rcFillColorLable.top + 20 * scale;
		rcCur = m_rcFillColorLable;
	}
	
	CPoint ptStart(left, rcCur.bottom + nLineSpace);
	m_pFillClrGroup->SetStartPos(ptStart, TRUE);
	CRect rcFill = m_pFillClrGroup->GetRect();
	width = max(rcCur.Width(), rcFill.Width());
	height = rcFill.bottom;

	
	
}
void CAmdEdt_AnnotPropertyView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	
}
void CAmdEdt_AnnotPropertyView::DrawDemoAnnot(CDC* pDC, Gdiplus::Graphics& g) {
	if (!m_pPageView || !m_pAnnot) {
		return;
	}
	CRect rcDemo = m_rcDemoArea;
	rcDemo.DeflateRect(20, 20);
	int xCenter = rcDemo.left + rcDemo.Width() / 2;
	int yCenter = rcDemo.top + rcDemo.Height() / 2;

	int nAnnotType = m_pAnnot->GetType();
	int logx = pDC->GetDeviceCaps(LOGPIXELSY);
	float line_width = m_pAnnot->GetBorderWidth();
	line_width = line_width / 72.f * logx + 0.5f;
	if (line_width < 1) {
		line_width = 1;
	}
	unsigned int clrBorder;
	m_pAnnot->GetColor(clrBorder);
	unsigned int rgb_fill;
	BOOL bFill = m_pAnnot->GetFillColor(rgb_fill);
	if (!bFill) {
		if (nAnnotType == ANNOT_TYPE_HIGHLIGHT
			|| nAnnotType == ANNOT_TYPE_UNDERLINE
			|| nAnnotType == ANNOT_TYPE_SQUIGGLY
			|| nAnnotType == ANNOT_TYPE_STRIKEOUT
			|| nAnnotType == ANNOT_TYPE_CARET) {
			bFill = m_pAnnot->GetColor(rgb_fill);
		}
	}

	if (m_iCurOveringLineItem > -1) {
		int width = (int)m_cmbLineWidth.GetItemData(m_iCurOveringLineItem);
		line_width = width / 72.f * logx + 0.5f;
		if (line_width < 1) {
			line_width = 1;
		}
	}
	if (m_pCurHoveringBtn) {
		CAmdEdt_ColorBtn* pClrBtn = (CAmdEdt_ColorBtn*)m_pCurHoveringBtn;
		if (m_pStrokeClrGroup == m_pCurHoveringGroup) {
			clrBorder = pClrBtn->GetClr();
		}
		else {
			bFill = TRUE;
			rgb_fill = pClrBtn->GetClr();
		}
	}
	
	
	switch (nAnnotType)
	{
	case ANNOT_TYPE_TEXT:
		break;
	case ANNOT_TYPE_LINE:
	{
		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, clrBorder);
		CPen* pOldPen = pDC->SelectObject(&pen);

		pDC->MoveTo(rcDemo.left, yCenter);
		pDC->LineTo(rcDemo.right, yCenter);

		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
		break;
	case ANNOT_TYPE_SQUARE:
	{
		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, clrBorder);
		CPen* pOldPen = pDC->SelectObject(&pen);

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		pDC->Rectangle(rcDemo);
		pDC->SelectObject(pOldBr);
		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
		
	
	
		if (bFill) {
			CRect rcInner = rcDemo;
			rcInner.DeflateRect(line_width, line_width);
			pDC->FillSolidRect(rcInner, rgb_fill);
		}
	}
		break;
	case ANNOT_TYPE_CIRCLE:
	{
		
		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, clrBorder);
		CPen* pOldPen = pDC->SelectObject(&pen);

		CBrush* pOldBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		pDC->Ellipse(rcDemo);
		pDC->SelectObject(pOldBr);
		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
		
	
	
		if (bFill) {
			CRect rcInner = rcDemo;
			
			CBrush br;
			br.CreateSolidBrush(rgb_fill);
			CBrush* pOldBr = (CBrush*)pDC->SelectObject(&br);
			pDC->Ellipse(rcInner);
			pDC->SelectObject(pOldBr);
			br.DeleteObject();
		}
		



















		
	}
		break;
	case ANNOT_TYPE_POLYGON:
	{

		CPoint ptTop(xCenter, rcDemo.top);
		CPoint ptR(rcDemo.right, yCenter - 10);
		CPoint ptBR(xCenter + rcDemo.Width() / 4, rcDemo.bottom);
		CPoint ptBL(xCenter - rcDemo.Width() / 4, rcDemo.bottom);
		CPoint ptL(rcDemo.left, yCenter - 10);

		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, clrBorder);
		CPen* pOldPen = pDC->SelectObject(&pen);

		CPoint* arr[] = { &ptTop, &ptR, &ptBR, &ptBL, &ptL, &ptTop };
		int n = sizeof(arr) / sizeof(CPoint*);
		for (int i = 0; i < n; i++) {
			CPoint* pPoint = arr[i];
			if (i == 0) {
				pDC->MoveTo(*pPoint);
			}
			else {
				pDC->LineTo(*pPoint);
			}
		}
		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
		
		ptTop.Offset(0, line_width);
		ptR.Offset(-line_width, 0);
		ptBR.Offset(-line_width, -line_width);
		ptBL.Offset(line_width, -line_width);
		ptL.Offset(line_width, 0);
		POINT lpPoints[] = { {ptTop.x,ptTop.y},{ptR.x,ptR.y},{ptBR.x,ptBR.y},
		{ptBL.x,ptBL.y},{ptL.x,ptL.y}, {ptTop.x, ptTop.y} };
		int nCounts = sizeof(lpPoints) / sizeof(POINT);
		CRgn rgn;
		BOOL bRes = rgn.CreatePolygonRgn(lpPoints, nCounts, WINDING);
	
	
		if (bFill && bRes) {
			CBrush br;
			br.CreateSolidBrush(rgb_fill);
			pDC->FillRgn(&rgn, &br);
			br.DeleteObject();
		}
	}
		break;
	case ANNOT_TYPE_POLYLINE:
	{
		CPoint ptTop(xCenter, rcDemo.top);
		CPoint ptR(rcDemo.right, yCenter - 10);
		CPoint ptBR(xCenter + rcDemo.Width() / 4, rcDemo.bottom);
		CPoint ptBL(xCenter - rcDemo.Width() / 4, rcDemo.bottom);
		CPoint ptL(rcDemo.left, yCenter - 10);
		POINT lpPoints[] = { {ptL.x,ptL.y},{ptTop.x,ptTop.y},{ptR.x,ptR.y},{ptBR.x,ptBR.y},
		{ptBL.x,ptBL.y}};
		int nCounts = sizeof(lpPoints) / sizeof(POINT);

		
		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, clrBorder);
		CPen* pOldPen = pDC->SelectObject(&pen);

		pDC->Polyline(lpPoints, nCounts);

		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
		
	}
		break;
	case ANNOT_TYPE_INK:
	{
		
		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, clrBorder);
		CPen* pOldPen = pDC->SelectObject(&pen);
		CRect rcLeft(rcDemo.left, yCenter- rcDemo.Width() / 4, xCenter, yCenter+ rcDemo.Width() / 4);
		CRect rcRight(xCenter, yCenter - rcDemo.Width() / 4, rcDemo.right, yCenter + rcDemo.Width() / 4);
		rcLeft.OffsetRect(0, 10);
		pDC->Arc(rcLeft, CPoint(rcDemo.left, rcLeft.top), CPoint(xCenter, yCenter));
		rcRight.OffsetRect(0, 10);
		pDC->Arc(rcRight, CPoint(xCenter, rcRight.top), CPoint(xCenter, rcDemo.right));

		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
		break;
	case ANNOT_TYPE_HIGHLIGHT:
	{
		CRect rc(rcDemo.left, yCenter - 10, rcDemo.right, yCenter + 10);
		pDC->FillSolidRect(rc, rgb_fill);
	}
		break;
	case ANNOT_TYPE_UNDERLINE:
	{
		CRect rc = rcDemo;
		pDC->FillSolidRect(rc, RGB(188, 188, 188));

		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, rgb_fill);
		CPen* pOldPen = pDC->SelectObject(&pen);
		pDC->MoveTo(rc.left, rc.bottom + 4);
		pDC->LineTo(rc.right, rc.bottom + 4);
		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
		break;
	case ANNOT_TYPE_SQUIGGLY:
	{
		CRect rc = rcDemo;
		pDC->FillSolidRect(rc, RGB(188, 188, 188));

		
		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, rgb_fill);
		CPen* pOldPen = pDC->SelectObject(&pen);

		int xStart = rc.left;
		int y1 = rc.bottom + 4;
		int y2 = y1 + 4;
		pDC->MoveTo(xStart, y2);
		int step_x = 4;
		int i = 0;
		while (xStart < rc.right) {
			int y = 0;
			xStart += step_x;
			if (i % 2 == 0) {
				y = y1;
			}
			else {
				y = y2;
			}
			pDC->LineTo(xStart, y);
		}
		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
		break;
	case ANNOT_TYPE_STRIKEOUT:
	{
		CRect rc = rcDemo;
		pDC->FillSolidRect(rc, RGB(188, 188, 188));

		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, rgb_fill);
		CPen* pOldPen = pDC->SelectObject(&pen);

		pDC->MoveTo(rc.left, yCenter);
		pDC->LineTo(rc.right, yCenter);

		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
		break;
	case ANNOT_TYPE_CARET:
	{
		CRect rc = rcDemo;
		pDC->FillSolidRect(rc, RGB(188, 188, 188));

		
		CPen pen;
		pen.CreatePen(PS_SOLID, line_width, rgb_fill);
		CPen* pOldPen = pDC->SelectObject(&pen);

		pDC->MoveTo(xCenter - 4, yCenter + rc.Height() + 2 + 8);
		pDC->LineTo(xCenter, yCenter + rc.Height() + 2);
		pDC->LineTo(xCenter + 4, yCenter + rc.Height() + 2 + 8);

		pDC->SelectObject(pOldPen);
		pen.DeleteObject();
	}
		
		break;
	default:
		break;
	}
}
void CAmdEdt_AnnotPropertyView::OnDraw(CDC* pDC)
{
	
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, RGB(255, 255, 255));

	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	
	





	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		m_pThmbnGroup->DrawBtns(g, &memDC, pWinDC);
	}
	else {
		if (!m_rcDemoArea.IsRectEmpty() && m_pAnnot) {
		
			
			DrawDemoAnnot(&memDC, g);
		}
		CFont* pOldFont = memDC.SelectObject(&m_fontLabel);
		if (m_cmbLineWidth.IsWindowVisible()) {
			CString csLine = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LABEL_PANEL_ANNOT_LINEWIDTH);
			memDC.DrawText(csLine, m_rcLineWidthLable, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		}
		

		if (m_pStrokeClrGroup && m_pStrokeClrGroup->IsVisible()) {
			m_pStrokeClrGroup->DrawBtns(g, &memDC, pWinDC);
			CString csStroke = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LABEL_PANEL_ANNOT_STORKECOLOR);
			memDC.DrawText(csStroke, m_rcStrokeClrLable, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		}
		if (m_pFillClrGroup && m_pFillClrGroup->IsVisible()) {
			m_pFillClrGroup->DrawBtns(g, &memDC, pWinDC);
			CString csFill = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LABEL_PANEL_ANNOT_FILLCOLOR);
			memDC.DrawText(csFill, m_rcFillColorLable, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
			
		}
		memDC.SelectObject(pOldFont);
	}

	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();


}

BOOL CAmdEdt_AnnotPropertyView::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}

	return CView::PreTranslateMessage(pMsg);
}

BOOL CAmdEdt_AnnotPropertyView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_AnnotPropertyView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}
void CAmdEdt_AnnotPropertyView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}
void CAmdEdt_AnnotPropertyView::InitLineWidth()
{
	if (m_cmbLineWidth.GetSafeHwnd()) {
		for (int i = 1; i < 13; i++) {
			CString cs;
			cs.Format(L"%d", i);
			int nItem = m_cmbLineWidth.AddString(cs);
			m_cmbLineWidth.SetItemData(nItem, (DWORD_PTR)i);
		}
	}
}
struct _AnnotBtn {
	int uCmdID;
	UINT uTipID;
	LPCWSTR pszIcon;
};
static _AnnotBtn g_ThumbBtns[] = {
	{ID_PANEL_THUBN_ANNOT_LINEWIDTH, IDS_TIP_THUBN_ANNOT_LINEWIDTH, L""},
	{ID_PANEL_THUBN_ANNOT_STROKECOLOR, IDS_TIP_PANEL_THUBN_ANNOT_STROKECOLOR, L""},
	{ID_PANEL_THUBN_ANNOT_FILLCOLOR, IDS_TIP_PANEL_THUBN_ANNOT_FILLCOLOR, L""}
};
static _AnnotBtn g_ColorBtns[] = {
	{ID_FORMAT_TEXTCOLOR, IDS_FORMAT_TEXTCOLOR, NULL},
	{ID_RP_TEXT_CORLOR1, IDS_TIP_RP_TEXT_CORLOR1, NULL},
	{ID_RP_TEXT_CORLOR2, IDS_TIP_RP_TEXT_CORLOR2, NULL},
	{ID_RP_TEXT_CORLOR3, IDS_TIP_RP_TEXT_CORLOR3, NULL},
	{ID_RP_TEXT_CORLOR4, IDS_TIP_RP_TEXT_CORLOR4, NULL},
	{ID_RP_TEXT_CORLOR5, IDS_TIP_RP_TEXT_CORLOR5, NULL}
};
static _AnnotBtn g_FillColorBtns[] = {
	{ID_RP_ANNOT_FILL_SELCORLOR, IDS_TIP_RP_ANNOT_FILL_SELCORLOR, NULL},
	{ID_RP_ANNOT_FILL_CORLOR1, IDS_TIP_RP_ANNOT_FILL_CORLOR1, NULL},
	{ID_RP_ANNOT_FILL_CORLOR2, IDS_TIP_RP_ANNOT_FILL_CORLOR2, NULL},
	{ID_RP_ANNOT_FILL_CORLOR3, IDS_TIP_RP_ANNOT_FILL_CORLOR3, NULL},
	{ID_RP_ANNOT_FILL_CORLOR4, IDS_TIP_RP_ANNOT_FILL_CORLOR4, NULL},
	{ID_RP_ANNOT_FILL_CORLOR5, IDS_TIP_RP_ANNOT_FILL_CORLOR5, NULL}
};
int CAmdEdt_AnnotPropertyView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	NONCLIENTMETRICS ncm;
	_GetCaptionLogFont(ncm);
	m_fontLabel.CreateFontIndirect(&ncm.lfCaptionFont);

	
	m_pThmbnGroup = new CAmdEdt_ToolBtnGroup(this, TRUE);
	int nBtns = sizeof(g_ThumbBtns) / sizeof(_AnnotBtn);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_ColorBtn* pBtn = new CAmdEdt_ColorBtn;
		if (g_ThumbBtns[i].uCmdID == ID_PANEL_THUBN_ANNOT_LINEWIDTH) {
			
			pBtn->SetClr(RGB(0, 0, 0));
			pBtn->m_nInnerSize = 12;
		}
		else {
			pBtn->SetClr(RGB(255, 0, 0));
			pBtn->m_nInnerSize = 20;
			pBtn->m_bFillState = g_ThumbBtns[i].uCmdID == ID_PANEL_THUBN_ANNOT_FILLCOLOR;
		}
		pBtn->SetBmpWidth(20, 20);

		CString csTip;
		if (g_ThumbBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ThumbBtns[i].uTipID);
		}
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_ThumbBtns[i].uCmdID);
		m_pThmbnGroup->AddBtn(pBtn, g_ThumbBtns[i].uCmdID);
	}

	
	if (!m_cmbLineWidth.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		CRect(0, 0, 0, 0), this, ID_PANEL_THUBN_ANNOT_LINEWIDTH)) {
		return -1;
	}
	m_cmbLineWidth.SetDroppedWidth(300);
	m_cmbLineWidth.SetHooks();
	m_cmbLineWidth.ShowWindow(SW_SHOW);
	m_cmbLineWidth.SetBackGroundBmp(NULL, 0);
	InitLineWidth();

	
	COLORREF clrs[] = { 0x000000, 0x903cf0, 0x377e47, 0x3f8ff4, 0xffc300, 0x894747 };
	m_pStrokeClrGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pStrokeClrGroup->SetBtnSpace(4);
	nBtns = sizeof(g_ColorBtns) / sizeof(_AnnotBtn);
	for (int j = 0; j < nBtns; j++) {
		CAmdEdt_ColorBtn* pBtn = j == 0 ? new CAmdEdt_ColorSelBtn : new CAmdEdt_ColorBtn;
		CString csTip;
		if (g_ColorBtns[j].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ColorBtns[j].uTipID);
		}
		pBtn->SetClr(clrs[j]);

		pBtn->SetBmpWidth(20, 20);
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_ColorBtns[j].uCmdID);
		m_pStrokeClrGroup->AddBtn(pBtn, g_ColorBtns[j].uCmdID);
	}

	nBtns = sizeof(g_FillColorBtns) / sizeof(_AnnotBtn);
	m_pFillClrGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pFillClrGroup->SetBtnSpace(4);
	for (int j = 0; j < nBtns; j++) {
		CAmdEdt_ColorBtn* pBtn = j == 0 ? new CAmdEdt_ColorSelBtn : new CAmdEdt_ColorBtn;
		CString csTip;
		if (g_FillColorBtns[j].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_FillColorBtns[j].uTipID);
		}
		pBtn->SetClr(clrs[j]);

		pBtn->SetBmpWidth(20, 20);
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_FillColorBtns[j].uCmdID);
		m_pFillClrGroup->AddBtn(pBtn, g_FillColorBtns[j].uCmdID);
	}
	return 0;
}
void CAmdEdt_AnnotPropertyView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_AnnotPropertyView::OnDestroy()
{
	if (m_cmbLineWidth.GetSafeHwnd()) {
		m_cmbLineWidth.DestroyWindow();
	}
	if (m_pStrokeClrGroup) {
		delete m_pStrokeClrGroup;
		m_pStrokeClrGroup = NULL;
	}
	if (m_pFillClrGroup) {
		delete m_pFillClrGroup;
		m_pFillClrGroup = NULL;
	}
	if (m_pThmbnGroup) {
		delete m_pThmbnGroup;
		m_pThmbnGroup = NULL;
	}
	if (m_fontLabel.GetSafeHandle()) {
		m_fontLabel.DeleteObject();
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	CView::OnDestroy();
}

void CAmdEdt_AnnotPropertyView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	
	EnableCtrls();
	
	int width, height;
	CalcLayoutSize(width, height);

	
	
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		if (m_cmbLineWidth.GetSafeHwnd()) {
			m_cmbLineWidth.ShowWindow(SW_HIDE);
		}
		m_pStrokeClrGroup->SetVisible(FALSE);
		m_pFillClrGroup->SetVisible(FALSE);
	
		
		int nBtns = m_pThmbnGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtn(i);
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				m_TipCtrl.DelTool(this, pBtn->GetCmdID());
				m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
			}
		}

		return;
	}
	else {
		







		

		CAmdEdt_ToolBtnGroup* arrGroup[] = { m_pStrokeClrGroup , m_pFillClrGroup };
		int nGroups = sizeof(arrGroup) / sizeof(CAmdEdt_ToolBtnGroup*);
		for (int i = 0; i < nGroups; i++) {
			CAmdEdt_ToolBtnGroup* pGroup = arrGroup[i];
			int nBtns = pGroup->GetBtnCount();
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(j);
				if (pBtn) {
					CRect rcBtn;
					pBtn->GetRect(rcBtn);
					m_TipCtrl.DelTool(this, pBtn->GetCmdID());
					m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
				}
			}
		}
	}
	
	
	
}


void CAmdEdt_AnnotPropertyView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_ToolBtnGroup* pHiTestGroup = NULL;
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pHiTestGroup);
	if (pBtn) {
		pBtn->LButtonDown(point);
		
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}


void CAmdEdt_AnnotPropertyView::OnLButtonUp(UINT nFlags, CPoint point)
{
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	CAmdEdt_ToolBtnGroup* pFindGroup = NULL;
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pFindGroup);
	if (pBtn) {
		if (pParent && pParent->IsExpand()) {
			pBtn->SetCheck(TRUE);
			int nBtns = pFindGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_TitleBtn* p = pFindGroup->GetBtn(i);
				if (p != pBtn) {
					p->SetCheck(FALSE);
				}
			}
		}
		pBtn->LButtonUp(point);
	}
	CWnd::OnLButtonUp(nFlags, point);
}
LRESULT CAmdEdt_AnnotPropertyView::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {
	if (NULL == m_pAnnot) {
		return 0;
	}
	int ctrlID = (int)wParam;
	if (ctrlID == ID_PANEL_THUBN_ANNOT_LINEWIDTH) {
		int iSel = m_cmbLineWidth.GetCurSel();
		if(iSel > -1){
			int width = (int)m_cmbLineWidth.GetItemData(iSel);
			iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
			if (pHandler) {
				pHandler->SetAnnotBorderWidth(m_pPageView, m_pAnnot, width);

			}
			else {

			}
			m_iCurOveringLineItem = iSel;
		}
		
		InvalidateRect(m_rcDemoArea);
	}
	
	return 0;
}
LRESULT CAmdEdt_AnnotPropertyView::OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam)
{
	int nItem = lParam;
	int nID = wParam;

	if (nItem >= 0) {
		if (nID == ID_PANEL_THUBN_ANNOT_LINEWIDTH) {
			if (nItem != m_iCurOveringLineItem) {
				m_iCurOveringLineItem = nItem;
				this->InvalidateRect(m_rcDemoArea);
			}
		}
	}
	return 0;
}
void CAmdEdt_AnnotPropertyView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	if (0 == (CBS_TRACKING & m_uStatus)) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme)) {
			m_uStatus |= CBS_TRACKING;
		}
		else {
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	CAmdEdt_ToolBtnGroup* pFindGroup = NULL;
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pFindGroup);
	if (pBtn != m_pCurHoveringBtn) {
		if (m_pCurHoveringBtn) {
			m_pCurHoveringBtn->MouseLeave();
			m_pCurHoveringBtn = NULL;
			m_pCurHoveringGroup = NULL;
		}
		if (pBtn) {
			m_iCurOveringLineItem = -1;
			m_pCurHoveringBtn = pBtn;
			m_pCurHoveringBtn->MouseHover();
			m_pCurHoveringGroup = pFindGroup;
			
		}
		Invalidate();
	}
}
CAmdEdt_TitleBtn* CAmdEdt_AnnotPropertyView::HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pFindGroup)
{
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		if (m_pThmbnGroup) {
			CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtn(point);
			if (pBtn) {
				pFindGroup = m_pThmbnGroup;
				return pBtn;
			}
		}
	}

	CAmdEdt_ToolBtnGroup* pGroups[] = { m_pFillClrGroup, m_pStrokeClrGroup };
	int nGroups = sizeof(pGroups) / sizeof(CAmdEdt_ToolBtnGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_ToolBtnGroup* pGroup = pGroups[i];
		if (pGroup) {
			CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(point);
			if (pBtn) {
				pFindGroup = pGroup;
				return pBtn;
			}
		}
	}
	return NULL;
}
BOOL CAmdEdt_AnnotPropertyView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	
	return TRUE;
}
void CAmdEdt_AnnotPropertyView::OnRButtonDown(UINT nFlags, CPoint point)
{
	
	
}
void CAmdEdt_AnnotPropertyView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	











}
LRESULT CAmdEdt_AnnotPropertyView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_pCurHoveringBtn) {
		m_pCurHoveringBtn->MouseLeave();
	}
	m_pCurHoveringBtn = NULL;
	m_pCurHoveringGroup = NULL;
	m_iCurOveringLineItem = -1;
	
	if (!m_rcDemoArea.IsRectEmpty()) {
		InvalidateRect(m_rcDemoArea);
	}
	return 0;
}
LRESULT CAmdEdt_AnnotPropertyView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

void CAmdEdt_AnnotPropertyView::OnTimer(UINT_PTR nIDEvent)
{
	
	CView::OnTimer(nIDEvent);
}
void CAmdEdt_AnnotPropertyView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	scrollinfo.fMask = SIF_ALL;
	GetScrollInfo(SB_VERT, &scrollinfo);
	

	
	CRect rc;
	GetClientRect(&rc);

	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:
		
		break;
	case SB_LINEUP:
		
		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:

		break;

	case SB_TOP:

		break;
	case SB_THUMBTRACK:
	{
		
		break;
	}
	case SB_THUMBPOSITION:
	{
		break;
	}
	default:
		break;
	}


	








	
	
	
}

void CAmdEdt_AnnotPropertyView::OnColor()
{
	OnColorX(ID_FORMAT_TEXTCOLOR);

}
void CAmdEdt_AnnotPropertyView::OnFillColor()
{
	OnFillColorX(ID_RP_ANNOT_FILL_SELCORLOR);

}
void CAmdEdt_AnnotPropertyView::OnColorX(UINT uBtnID)
{
	if (!m_pPageView || !m_pAnnot) {
		return;
	}

	CAmdEdt_ColorBtn* pBtn = (CAmdEdt_ColorBtn*)m_pStrokeClrGroup->GetBtnByCmdID(uBtnID);
	if (pBtn) {
		m_clrStroke = pBtn->GetClr();
		int r, g, b;
		r = COLOR_GetRValue(m_clrStroke);
		g = COLOR_GetGValue(m_clrStroke);
		b = COLOR_GetBValue(m_clrStroke);
		
		
		iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
		if (pHandler) {
			pHandler->SetAnnotBorderColor(m_pPageView, m_pAnnot, m_clrStroke);
		}
	}
}
void CAmdEdt_AnnotPropertyView::OnFillColorX(UINT uBtnID)
{
	if (!m_pPageView || !m_pAnnot) {
		return;
	}


	CAmdEdt_ColorBtn* pBtn = (CAmdEdt_ColorBtn*)m_pFillClrGroup->GetBtnByCmdID(uBtnID);
	if (pBtn) {
		m_clrFill = pBtn->GetClr();
		
		int r, g, b;
		r = COLOR_GetRValue(m_clrFill);
		g = COLOR_GetGValue(m_clrFill);
		b = COLOR_GetBValue(m_clrFill);
	
		
		iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
		if (pHandler) {
			pHandler->SetAnnotFillColor(m_pPageView, m_pAnnot, m_clrFill);
		}
	}
}
void CAmdEdt_AnnotPropertyView::OnColor1()
{
	OnColorX(ID_RP_TEXT_CORLOR1);
}
void CAmdEdt_AnnotPropertyView::OnColor2()
{
	OnColorX(ID_RP_TEXT_CORLOR2);
}
void CAmdEdt_AnnotPropertyView::OnColor3()
{
	OnColorX(ID_RP_TEXT_CORLOR3);
}
void CAmdEdt_AnnotPropertyView::OnColor4()
{
	OnColorX(ID_RP_TEXT_CORLOR4);
}
void CAmdEdt_AnnotPropertyView::OnColor5()
{
	OnColorX(ID_RP_TEXT_CORLOR5);
}

void CAmdEdt_AnnotPropertyView::OnFillColor1()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR1);
}
void CAmdEdt_AnnotPropertyView::OnFillColor2()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR2);
}
void CAmdEdt_AnnotPropertyView::OnFillColor3()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR3);
}
void CAmdEdt_AnnotPropertyView::OnFillColor4()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR4);
}
void CAmdEdt_AnnotPropertyView::OnFillColor5()
{
	OnFillColorX(ID_RP_ANNOT_FILL_CORLOR5);
}

void CAmdEdt_AnnotPropertyView::OnThumbLineWidth()
{
	CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_LINEWIDTH);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
		CThumbBaseDlg dlg(this, rcBtn, TRUE);
		dlg.m_fLineWidth = m_pAnnot->GetBorderWidth();
		dlg.m_pFormatWnd = this;
		dlg.SetChild(IDD_THUMBLINEWIDTH);
	
		dlg.DoModal();
		
	}
}
void CAmdEdt_AnnotPropertyView::OnThumbColor()
{
	CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_STROKECOLOR);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
		CThumbBaseDlg dlg(NULL, rcBtn, TRUE);
		dlg.m_fLineWidth = m_pAnnot->GetBorderWidth();
		dlg.m_pFormatWnd = this;
		dlg.m_nView = 1;
		unsigned int clr = RGB(255, 255, 255);
		m_pAnnot->GetColor(clr);
		dlg.m_Color = clr;
	
		dlg.DoModal();

	}
}
void CAmdEdt_AnnotPropertyView::OnThumbFillColor()
{
	CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_ANNOT_FILLCOLOR);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
		CThumbBaseDlg dlg(NULL, rcBtn, TRUE);
		
		dlg.m_fLineWidth = m_pAnnot ? m_pAnnot->GetBorderWidth() : 1.f;
	
		dlg.m_pFormatWnd = this;
		dlg.m_nView = 1;
		unsigned int clr = RGB(255, 255, 255);
		if (m_pAnnot) {
			if (!m_pAnnot->GetFillColor(clr)) {
				m_pAnnot->GetColor(clr);
			}
		}
		
		dlg.m_Color = clr;
		dlg.m_bFillColor = TRUE;
		dlg.DoModal();

	}
}

void CAmdEdt_AnnotPropertyView::OnThumbLineWidthChanged(int iSel)
{
	m_cmbLineWidth.SetCurSel(iSel);
	iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
	if (pHandler) {
		pHandler->SetAnnotBorderWidth(m_pPageView, m_pAnnot, iSel+1);
	}
}
void CAmdEdt_AnnotPropertyView::OnThumbColor(COLORREF clr)
{
	m_clrStroke = clr;
	iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
	if (pHandler) {
		pHandler->SetAnnotBorderColor(m_pPageView, m_pAnnot, m_clrStroke);
	}
}
void CAmdEdt_AnnotPropertyView::OnThumbFillColor(COLORREF clr)
{
	m_clrFill = clr;
	iAmdEdt_AnnotHandler* pHandler = theApp.GetAnnotHandlerByAnnotType(m_pAnnot->GetType());
	if (pHandler) {
		pHandler->SetAnnotFillColor(m_pPageView, m_pAnnot, m_clrFill);
	}
}

