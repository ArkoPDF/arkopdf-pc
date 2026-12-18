#include "pch.h"
#include "tool_editpara.h"
#include "pageobj_handler.h"
#include "module_editconten.h"
#include "../resource.h"

#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_App.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../Resource.h"
#include "../Amd_Language.h"
#include "../floatwnd/floatingpane_place.h"
#include "../PDSDK/include/ipdf_xml.h"
#include "editcontent_undo.h"
#include "../PasswordProtectionDlg.h"
#include "../online/online.h"
#include "../floatwnd/EditTextPane.h"
#include "../widgets/menu.h"
#include "../SkinMgr/SkinMgr.h"
#include "../dlgs_prompt.h"

int AmdEdt_CharsetFromUnicode(unsigned int word)
{
	
	if (word < 0x7F) 
		return PDSDK_FONT_ANSI_CHARSET;
	


	int nACP = ::GetACP();
	if ((word >= 0x2E80 && word <= 0x2EFF) ||
		(word >= 0x3000 && word <= 0x303F) ||
		(word >= 0x3200 && word <= 0x32FF) ||
		(word >= 0x3300 && word <= 0x33FF) ||
		(word >= 0x3400 && word <= 0x4DB5) ||
		(word >= 0x4E00 && word <= 0x9FFF) ||
		(word >= 0xF900 && word <= 0xFAFF) ||
		(word >= 0xFE30 && word <= 0xFE4F) ||
		(word >= 0x20000 && word <= 0x2A6D6) ||
		(word >= 0x2F800 && word <= 0x2FA1F) ||
		(word >= 0xFF00 && word <= 0xFF5E))
	{
		switch (nACP)
		{
		case 932:
			return PDSDK_FONT_SHIFTJIS_CHARSET;
		case 936:
			return PDSDK_FONT_GB2312_CHARSET;
		case 950:
			return PDSDK_FONT_CHINESEBIG5_CHARSET;
		case 949:
			return PDSDK_FONT_HANGEUL_CHARSET;
		default:
			break;
		}
		return PDSDK_FONT_GB2312_CHARSET;
	}

	
	if (word == 0x20A9)
		return PDSDK_FONT_HANGEUL_CHARSET;
	if ((word >= 0x4E00 && word <= 0x9FA5) ||
		(word >= 0xE7C7 && word <= 0xE7F3) ||
		(word >= 0x3000 && word <= 0x303F)
		|| (word >= 0x2000 && word <= 0x206F)
		)
	{
		return PDSDK_FONT_GB2312_CHARSET;
	}

	if (((word >= 0x3040) && (word <= 0x309F)) ||
		((word >= 0x30A0) && (word <= 0x30FF)) ||
		((word >= 0x31F0) && (word <= 0x31FF)) ||
		((word >= 0xFF5F) && (word <= 0xFFEF)))
	{
		return PDSDK_FONT_SHIFTJIS_CHARSET;
	}

	if (((word >= 0xAC00) && (word <= 0xD7AF)) ||
		((word >= 0x1100) && (word <= 0x11FF)) ||
		((word >= 0x3130) && (word <= 0x318F)))
	{
		return PDSDK_FONT_HANGEUL_CHARSET;
	}

	if (word >= 0x0E00 && word <= 0x0E7F)
		return PDSDK_FONT_THAI_CHARSET;

	if ((word >= 0x0370 && word <= 0x03FF) ||
		(word >= 0x1F00 && word <= 0x1FFF))
		return PDSDK_FONT_GREEK_CHARSET;

	if ((word >= 0x0600 && word <= 0x06FF) ||
		(word >= 0xFB50 && word <= 0xFEFC))
		return PDSDK_FONT_ARABIC_CHARSET;

	if (word >= 0x0590 && word <= 0x05FF)
		return PDSDK_FONT_HEBREW_CHARSET;

	if (word >= 0x0400 && word <= 0x04FF)
		return PDSDK_FONT_RUSSIAN_CHARSET;

	if (word == 0x11E || word == 0x11F || word == 0x130 || word == 0x131 || word == 0x15E || word == 0x15F)
		return PDSDK_FONT_TURKISH_CHARSET;

	if (word >= 0x0100 && word <= 0x024F)
		return PDSDK_FONT_EASTEUROPE_CHARSET;

	if (word >= 0x1E00 && word <= 0x1EFF)
		return PDSDK_FONT_VIETNAMESE_CHARSET;

	return PDSDK_FONT_DEFAULT_CHARSET;
}


static void _GetParaRgn(IPDF_Paragraph* pPara, IPDF_Matrix* pCTM, int d, CRgn& rgn)
{
	PDSDK_FloatBox box;
	pPara->GetBBox(&box);
	pCTM->TransformBox(&box);
	
	box.left_bottom_x += 0.5f; box.left_bottom_y += 0.5f; box.right_bottom_x += 0.5f; box.right_bottom_y += 0.5f;
	box.right_top_x += 0.5f; box.right_top_y += 0.5f; box.left_top_x += 0.5f; box.left_top_y += 0.5f;
	POINT lpPoints[5] = {
		{(int)box.left_bottom_x - d, (int)box.left_bottom_y + d},
		{(int)box.right_bottom_x + d, (int)box.right_bottom_y + d},
		{(int)box.right_top_x + d, (int)box.right_top_y - d},
		{(int)box.left_top_x - d, (int)box.left_top_y - d},
		{(int)box.left_bottom_x - d, (int)box.left_bottom_y + d}
	};
	rgn.CreatePolygonRgn(lpPoints, 5, WINDING);
}

CAmdEdt_EditParaTool::CAmdEdt_EditParaTool(){
	m_pApp = NULL;
	m_bAddTextModel = FALSE;
	m_pCurHilightPara = NULL;
	m_bLBtnDown = FALSE;
	m_bAddTextModel = FALSE;
	m_pLbtnDownPageView = NULL;
	m_bMovingMulti = FALSE;
	m_bSelectAll = FALSE;
	m_nClipBoardFormatXML = 0;

	m_pFormatPane = NULL;
}
CAmdEdt_EditParaTool::~CAmdEdt_EditParaTool()
{
	if (m_pImgObjHandler) {
		delete m_pImgObjHandler;
		m_pImgObjHandler = NULL;
	}
	if (m_pPathHandler) {
		delete m_pPathHandler;
		m_pPathHandler = NULL;
	}
}

void CAmdEdt_EditParaTool::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
	m_pImgObjHandler = new CAmdEdt_ImgObjHandler;
	m_pApp->RegisterPageObjectHandler(m_pImgObjHandler);
	m_pPathHandler = new CAmdEdt_PathObjHandler;
	m_pApp->RegisterPageObjectHandler(m_pPathHandler);
	m_pApp->RegisterDocumentEvent(this);
}
void CAmdEdt_EditParaTool::Destroy(){}
const char* CAmdEdt_EditParaTool::GetName()
{
	return TNAME_EDITPARA;
}
void CAmdEdt_EditParaTool::Clear(IPDF_Paragraph* pPara, iAmdEdt_PageView* pPageView) {
	if (m_curEditInfo.m_pPara == pPara) {
		pPageView->HideCaret();
		ClearSelection();
	}
	if (m_pCurHilightPara == pPara) {
		
		m_pCurHilightPara = NULL;
	}
	m_curEditInfo.m_pPara = NULL;
	m_curEditInfo.m_iCaret = -1;
	m_curEditInfo.m_iEndCaret = -1;
	m_curEditInfo.m_iLastCaret = -1;
}

void CAmdEdt_EditParaTool::OnActivate(int bPersistent)
{
	iAmdEdt_PageContainView* pContainView = NULL;
	iAmdEdt_Document* pAmdDoc = m_pApp->GetCurDoc();
	if (pAmdDoc) {
		int nPages = pAmdDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			iAmdEdt_PageView* pView = pAmdDoc->GetPageView(i);
			if (pView) {
				if (pView->IsVisible()) {
					pView->GetLogicalStructAnalyser();

				
				}
				pContainView = pView->GetContainView();
			}
		}
		pAmdDoc->ClearSelection();
		if (pContainView) {
			pContainView->InvalidateView();
	
		}
	}
	
}
void CAmdEdt_EditParaTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool)
{
	iAmdEdt_Document* pAmdDoc = m_pApp->GetCurDoc();
	if (pAmdDoc) {
		pAmdDoc->ClearSelection();

		iAmdEdt_PageContainView* pContainView = NULL;
		int nPages = pAmdDoc->GetPageCount();
		if (nPages > 0) {
			iAmdEdt_PageView* pView = pAmdDoc->GetPageView(0);
			if (pView) {
				pContainView = pView->GetContainView();
				pView->HideCaret();
			}
			if (m_curEditInfo.m_pPara 
				&& m_curEditInfo.m_pPageView 
				&& (PAGE_MODIFY_PARA & m_curEditInfo.m_pPageView->GetModifyFlags())) {
				EndTextEditing(m_curEditInfo.m_pPara, m_curEditInfo.m_pPageView);
				m_curEditInfo.m_pPageView->ReLoadPageText();
			}
			
			
			m_curEditInfo.Init();


			if (pContainView) {
				pContainView->InvalidateView();
				CloseFormatPane();
			
			}
		}
	}
	
	
	
}
#define DRAGE_OBJ_SIZE	12
#define INNER_SPACE		2

static void _GetParaControlRects(const CRect& rcBox, CRect& rcLeftBottom, CRect& rcBottomMid, CRect& rcRightBottom,
	CRect& rcRightMid, CRect& rcRightTop, CRect& rcTopMid, CRect& rcLeftTop, CRect& rcLeftMid) {

	int nInflate = DRAGE_OBJ_SIZE / 2;









	rcRightMid.SetRect(rcBox.right, rcBox.bottom - rcBox.Height() / 2, rcBox.right, rcBox.bottom - rcBox.Height() / 2);
	rcRightMid.InflateRect(nInflate, nInflate);










	rcLeftMid.SetRect(rcBox.left, rcBox.bottom - rcBox.Height() / 2, rcBox.left, rcBox.bottom - rcBox.Height() / 2);
	rcLeftMid.InflateRect(nInflate, nInflate);

}

IPDF_Paragraph* _GetParaByPoint(iAmdEdt_PageView* pPageView, const CPoint& point, int d = 0) {
	
	CTypedPtrArray<CPtrArray, IPDF_Paragraph*> lsFind;
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (pAnalyser) {
		int nParas = pAnalyser->GetParagraphCount();
		for (int i = 0; i < nParas; i++) {
			IPDF_Paragraph* pPara = pAnalyser->GetParagraph(i);
			if (pPara) {
				PDSDK_FloatBox box;
				pPara->GetBBox(&box);
				pCTM->TransformBox(&box);
				
				box.left_bottom_x += 0.5f; box.left_bottom_y += 0.5f; box.right_bottom_x += 0.5f; box.right_bottom_y += 0.5f;
				box.right_top_x += 0.5f; box.right_top_y += 0.5f; box.left_top_x += 0.5f; box.left_top_y += 0.5f;
				if (pPara->IsRotate()) {
					
				}
				else {
					box.left_bottom_x -= d; box.left_bottom_y += d; box.right_bottom_x += d; box.right_bottom_y += d;
					box.right_top_x += d; box.right_top_y -= d; box.left_top_x -= d; box.left_top_y -= d;
				}
				CRgn rgn;
				POINT lpPoints[5] = {
					{(int)box.left_bottom_x, (int)box.left_bottom_y},
					{(int)box.right_bottom_x, (int)box.right_bottom_y},
					{(int)box.right_top_x, (int)box.right_top_y},
					{(int)box.left_top_x, (int)box.left_top_y},
					{(int)box.left_bottom_x, (int)box.left_bottom_y}
				};
				rgn.CreatePolygonRgn(lpPoints, 5, WINDING);
				if (rgn.PtInRegion(point.x, point.y)) {
					rgn.DeleteObject();
				
					lsFind.Add(pPara);
				
				
				}
				rgn.DeleteObject();
			}
		}
	}
	pCTM->Release();

	float min_s = 0.f;
	IPDF_Paragraph* pFind = NULL;
	int nFinds = lsFind.GetSize();
	for (int i = nFinds - 1; i >= 0; i--) {
		IPDF_Paragraph* p = lsFind.GetAt(i);
		if (p) {
			PDSDK_FloatBox box;
			p->GetBBox(&box);
			float s = fabs((box.right_bottom_x - box.left_bottom_x) * (box.left_top_y - box.left_bottom_y));
			if (i == nFinds - 1) {
				pFind = p;
				min_s = s;
				continue;
			}
			if (s < min_s) {
				pFind = p;
				min_s = s;
			}
		}
	}
	
	return pFind;
}


static BOOL _IsClickDistance(const CPoint& ptDown, const CPoint& ptCur)
{
	int cx = ::GetSystemMetrics(SM_CXDRAG);
	int cy = ::GetSystemMetrics(SM_CYDRAG);
	int dx = ptCur.x - ptDown.x;
	int dy = ptCur.y - ptDown.y;
	return (dx > -cx && dx < cx) && (dy > -cy && dy < cy);
}






static BOOL _IsParaAboveObjAt(iAmdEdt_PageView* pPageView, const CPoint& point, IPDF_PageObject* pObj)
{
	if (!pPageView || !pObj) {
		return FALSE;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (!pPage) {
		return FALSE;
	}
	int iObj = pPage->GetZOrder(pObj);
	if (iObj < 0) {
		return FALSE;
	}
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (!pAnalyser) {
		return FALSE;
	}
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	IPDF_Paragraph* pPara = pAnalyser->GetParagraph(&pt);
	if (!pPara) {
		return FALSE;
	}
	return pPara->GetZOrder() > (unsigned long)iObj;
}

static BOOL _GetMoveAndDragState(const CRect& rcBox, const CPoint& point, int& iCurDragRect)
{
	int nInflate = DRAGE_OBJ_SIZE + INNER_SPACE;
	CRect rcBound = rcBox;
	rcBound.InflateRect(nInflate, nInflate);
	CRect rcIn = rcBox;
	rcIn.DeflateRect(4, 4);
	BOOL bInMoveArea = rcBound.PtInRect(point) && !rcIn.PtInRect(point);
	
	nInflate = DRAGE_OBJ_SIZE / 2 + INNER_SPACE;
	CRect rcOut = rcBox;
	rcOut.InflateRect(nInflate, nInflate);
	CRect rcLeftBottom; CRect rcBottomMid; CRect rcRightBottom; CRect rcRightMid;
	CRect rcRightTop; CRect rcTopMid; CRect rcLeftTop; CRect rcLeftMid;
	_GetParaControlRects(rcOut, rcLeftBottom, rcBottomMid, rcRightBottom, rcRightMid, rcRightTop, rcTopMid, rcLeftTop, rcLeftMid);
	CRect* pRects[8] = { &rcLeftBottom, &rcBottomMid, &rcRightBottom, &rcRightMid, &rcRightTop, &rcTopMid, &rcLeftTop, &rcLeftMid };
	iCurDragRect = -1;
	for (int i = 0; i < 8; i++) {
		if (pRects[i]->PtInRect(point)) {
			iCurDragRect = i;
			break;
		}
	}
	if (iCurDragRect > -1) {
		bInMoveArea = FALSE;
	}
	return bInMoveArea;
}
static BOOL _GetMoveAndDragState(iAmdEdt_PageView* pPageView, const CPoint& point, int& iCurDragRect, BOOL& bInPara, IPDF_Paragraph*& pFindPara) {
BOOL bInMoveArea = FALSE;
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	int nInflate = DRAGE_OBJ_SIZE + INNER_SPACE;
	IPDF_Paragraph* pPara = _GetParaByPoint(pPageView, point, nInflate);
	if (pPara) {
		PDSDK_FloatBox box;
		pPara->GetBBox(&box);
		pCTM->TransformBox(&box);
		
		box.left_bottom_x += 0.5f; box.left_bottom_y += 0.5f; box.right_bottom_x += 0.5f; box.right_bottom_y += 0.5f;
		box.right_top_x += 0.5f; box.right_top_y += 0.5f; box.left_top_x += 0.5f; box.left_top_y += 0.5f;
		if (pPara->IsRotate()) {
			
		}
		else {
			CRect rcBox(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
			rcBox.NormalizeRect();
			bInPara = rcBox.PtInRect(point);
			bInMoveArea = _GetMoveAndDragState(rcBox, point, iCurDragRect);
			pFindPara = pPara;
		}
	}
	pCTM->Release();
	return bInMoveArea;
}

static void _FillSolidRectByPen(CRect& rect, CDC* pDC)
{
	int h = rect.Height();
	int w = rect.Width();
	int y = rect.top;
	for (int i = 0; i < h; i++) {
		pDC->MoveTo(rect.left, y);
		pDC->LineTo(rect.right, y);
		y += 1;
	}
}
static void _DrawParaBound(const CRect& rcWin, BOOL bEditModel, BOOL bHilight, BOOL bErase, HDC hDC) {
	int nInflate = 0;
	CRect rcBox = rcWin;
	rcBox.InflateRect(nInflate, nInflate);
	
	Gdiplus::Graphics g(hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);






	Color clrBg = (bEditModel || bHilight) ? CSkinMgr::Get()->m_clrEditingBound : CSkinMgr::Get()->m_clrEditObjBound;
	

	CRect rcLeftBottom; CRect rcBottomMid; CRect rcRightBottom;
	CRect rcRightMid; CRect rcRightTop; CRect rcTopMid; CRect rcLeftTop; CRect rcLeftMid;
	
	_GetParaControlRects(rcBox, rcLeftBottom, rcBottomMid, rcRightBottom, rcRightMid, rcRightTop, rcTopMid, rcLeftTop, rcLeftMid);


	if (bEditModel) {

	
	
	
		
	
	
	
	
	
	
	
	
	
		
		Gdiplus::SolidBrush br(clrBg);
		g.FillEllipse(&br, rcRightMid.left, rcRightMid.top, rcRightMid.Width(), rcRightMid.Height());
		
	
	
	
	
		g.FillEllipse(&br, rcLeftMid.left, rcLeftMid.top, rcLeftMid.Width(), rcLeftMid.Height());

	
	
	
	
	}

	CSkinMgr::DrawLine(g, clrBg, 1, rcBox.left, rcBox.bottom, rcBox.right, rcBox.bottom);
	CSkinMgr::DrawLine(g, clrBg, 1, rcBox.left, rcBox.top, rcBox.right, rcBox.top);
	if (bEditModel) {
		int nSpace = 4;
		CSkinMgr::DrawLine(g, clrBg, 1, rcBox.left, rcBox.bottom, rcBox.left, rcLeftMid.bottom + nSpace);
		CSkinMgr::DrawLine(g, clrBg, 1, rcBox.left, rcLeftMid.top - nSpace, rcBox.left, rcBox.top);
		CSkinMgr::DrawLine(g, clrBg, 1, rcBox.right, rcBox.bottom, rcBox.right, rcRightMid.bottom + nSpace);
		CSkinMgr::DrawLine(g, clrBg, 1, rcBox.right, rcRightMid.top - nSpace, rcBox.right, rcBox.top);
	}
	else {
		CSkinMgr::DrawLine(g, clrBg, 1, rcBox.left, rcBox.bottom, rcBox.left, rcBox.top);
		CSkinMgr::DrawLine(g, clrBg, 1, rcBox.right, rcBox.bottom, rcBox.right, rcBox.top);
	}
	
	
















}
static void _DrawParaBound(const PDSDK_FloatBox& box, BOOL bEditModel, BOOL bHilight, BOOL bErase, HDC hDC) {
	CRect rcBox(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
	_DrawParaBound(rcBox, bEditModel, bHilight, bErase, hDC);
}
static void _DrawParaBound(iAmdEdt_PageView* pPageView, IPDF_Paragraph* pPara, BOOL bEditModel, BOOL bHilight, BOOL bErase, HDC hDC) {
	PDSDK_FloatBox box;
	pPara->GetBBox(&box);
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	pCTM->TransformBox(&box);
	box.left_bottom_x += 0.5f;
	box.left_bottom_y += 0.5f;
	box.right_bottom_x += 0.5f;
	box.right_bottom_y += 0.5f;
	box.right_top_x += 0.5f;
	box.right_top_y += 0.5f;
	box.left_top_x += 0.5f;
	box.left_top_y += 0.5f;

	
	
	if (!pPara->IsRotate()) {
		_DrawParaBound(box, bEditModel, bHilight, bErase, hDC);
	}
	else {
		
	}

	pCTM->Release();
}
static void _DrawParaMovingLines(CDC* pDC, COLORREF clr, BOOL bErase, CRect& rect, const CRect& rcPageView)
{
	CRect rcLeftBottom; CRect rcBottomMid; CRect rcRightBottom; CRect rcRightMid;
	CRect rcRightTop; CRect rcTopMid; CRect rcLeftTop; CRect rcLeftMid;
	_GetParaControlRects(rect, rcLeftBottom, rcBottomMid, rcRightBottom, rcRightMid, rcRightTop, rcTopMid, rcLeftTop, rcLeftMid);
	









	
	














	Color clrBg;
	clrBg.SetFromCOLORREF(clr);
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	int nSpace = 2;
	
	CPoint ptLeftLineStart(rect.left, rcPageView.bottom); CPoint ptLeftLineEnd(rect.left, rcPageView.top);
	
	
	CSkinMgr::DrawLine(g, clrBg, 1, rect.left, rcPageView.bottom, rect.left, rcLeftMid.bottom + nSpace);
	CSkinMgr::DrawLine(g, clrBg, 1, rect.left, rcLeftMid.top - nSpace, rect.left, rcPageView.top);

	
	CPoint ptRightLineStart(rect.right, rcPageView.bottom); CPoint ptRightLineEnd(rect.right, rcPageView.top);
	
	
	CSkinMgr::DrawLine(g, clrBg, 1, rect.right, rcPageView.bottom, rect.right, rcRightMid.bottom + nSpace);
	CSkinMgr::DrawLine(g, clrBg, 1, rect.right, rcRightMid.top - nSpace, rect.right, rcPageView.top);

	
	CPoint ptTopLineStart(rcPageView.left, rect.top); CPoint ptTopLineEnd(rcPageView.right, rect.top);
	
	
	CSkinMgr::DrawLine(g, clrBg, 1, rcPageView.left, rect.top, rcPageView.right, rect.top);

	CPoint ptBottomLineStart(rcPageView.left, rect.bottom); CPoint ptBottomLineEnd(rcPageView.right, rect.bottom);
	
	
	CSkinMgr::DrawLine(g, clrBg, 1, rcPageView.left, rect.bottom, rcPageView.right, rect.bottom);

	Gdiplus::SolidBrush br(clrBg);
	g.FillEllipse(&br, rcRightMid.left, rcRightMid.top, rcRightMid.Width(), rcRightMid.Height());
	g.FillEllipse(&br, rcLeftMid.left, rcLeftMid.top, rcLeftMid.Width(), rcLeftMid.Height());




}

static void _GetParaBoxInView(iAmdEdt_PageView* pPageView, IPDF_Paragraph* pPara, PDSDK_FloatBox& box) {
	pPara->GetBBox(&box);
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	pCTM->TransformBox(&box);
	box.left_bottom_x += 0.5f;
	box.left_bottom_y += 0.5f;
	box.right_bottom_x += 0.5f;
	box.right_bottom_y += 0.5f;
	box.right_top_x += 0.5f;
	box.right_top_y += 0.5f;
	box.left_top_x += 0.5f;
	box.left_top_y += 0.5f;
	pCTM->Release();
}

static CRect _GetParaBoundingRect(iAmdEdt_PageView* pPageView, IPDF_Paragraph* pPara) {
	PDSDK_FloatBox box;
	_GetParaBoxInView(pPageView, pPara, box);
	int left = min(min(box.left_bottom_x, box.right_bottom_x), min(box.left_top_x, box.right_top_x));
	int right = max(max(box.right_bottom_x, box.left_bottom_x), max(box.right_top_x, box.left_top_x));
	int top = min(min(box.left_top_y, box.left_bottom_y), min(box.right_top_y, box.right_bottom_y));
	int bottom = max(max(box.left_top_y, box.left_bottom_y), max(box.right_top_y, box.right_bottom_y));
	CRect rcBox(left, top, right, bottom);
	rcBox.NormalizeRect();
	rcBox.InflateRect(12, 12);
	return rcBox;
}


static void _InValidateParaRect(iAmdEdt_PageView* pPageView, IPDF_Paragraph* pPara, CRect& rcOldBBox, int state, BOOL bValidateContent = FALSE) {
	PDSDK_FloatBox box;
	_GetParaBoxInView(pPageView, pPara, box);
	iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();
	if (!pPara->IsRotate()) {
		CRect rcBox(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
		rcBox.InflateRect(8, 8);
		
		CRect rcT(rcBox.left-6, rcBox.top-6, rcBox.right+6, rcBox.top + 6);
		CRect rcB(rcBox.left-6, rcBox.bottom - 6, rcBox.right+6, rcBox.bottom+6);
		CRect rcL(rcBox.left - 6, rcBox.top + 6, rcBox.left + 6, rcBox.bottom - 6);
		CRect rcR(rcBox.right - 6, rcBox.top + 6, rcBox.right + 6, rcBox.bottom - 6);
		
		
		if (bValidateContent) {
			CRect rc;
			rc.UnionRect(&rcT, &rcB);
			CRect rc2;
			rc2.UnionRect(&rcL, &rcR);
			CRect rcCon;
			rcCon.UnionRect(&rc, &rc2);
			if (!rcOldBBox.IsRectEmpty()) {
				rcCon.UnionRect(rcCon, rcOldBBox);
			}
			pContainView->InvalidateViewRect(rcCon.left, rcCon.top, rcCon.right, rcCon.bottom);
		}
		else {
			pContainView->InvalidateViewRect(rcT.left, rcT.top, rcT.right, rcT.bottom);
			pContainView->InvalidateViewRect(rcB.left, rcB.top, rcB.right, rcB.bottom);
			pContainView->InvalidateViewRect(rcL.left, rcL.top, rcL.right, rcL.bottom);
			pContainView->InvalidateViewRect(rcR.left, rcR.top, rcR.right, rcR.bottom);
		}
	}
	else {
		
		int d = 6;
		POINT lpPoints[5] = {
		{(int)box.left_bottom_x - d, (int)box.left_bottom_y + d},
		{(int)box.right_bottom_x + d, (int)box.right_bottom_y + d},
		{(int)box.right_top_x + d, (int)box.right_top_y - d},
		{(int)box.left_top_x - d, (int)box.left_top_y - d},
		{(int)box.left_bottom_x - d, (int)box.left_bottom_y + d}
		};
		CRect rcPara;
		CRgn rgn;
		rgn.CreatePolygonRgn(lpPoints, 5, WINDING);
		rgn.GetRgnBox(rcPara);
		pContainView->InvalidateViewRect(rcPara.left, rcPara.top, rcPara.right, rcPara.bottom);
	}
}
static void _LoadTextFormat(_AmdEdt_EditParaInfo& pInfo, IPDF_Paragraph* pPara, int iCaret)
{
	pInfo.m_pCurFont = pPara->GetFont(iCaret);
	pInfo.m_fFontSize = pPara->GetFontSize(iCaret);
	pInfo.m_clrText = pPara->GetFontColor(iCaret);
	pInfo.m_bItalic = pPara->IsItalic(iCaret);
	pInfo.m_bUnderline = pPara->IsUnderline(iCaret);
	pInfo.m_bStrikeout = pPara->IsStrikeout(iCaret);
	pInfo.m_bBold = pPara->IsBold(iCaret);
	
	pInfo.m_nScript = pPara->IsSupperScript(iCaret) ? 1 : pPara->IsSubScript(iCaret) ? 2 : 0;
	pInfo.m_fCharSpace = pPara->GetCharSpace(iCaret);
	pInfo.m_fWordSpace = pPara->GetWordSpace(iCaret);
	pInfo.m_fLineSpace = pPara->GetLineSpace();
	pInfo.m_nAlign = pPara->GetAlign(iCaret);
	pInfo.m_iSelFont = -1;
}

int CAmdEdt_EditParaTool::StartTextEditing(IPDF_Paragraph* pPara, iAmdEdt_PageView* pPageView, const CPoint& point)
{
	if (NULL == pPageView || NULL == pPara) {
		return 0;
	}
	
	
	
	
	PDSDK_FloatPoint pt; pt.x = 0.f; pt.y = 0.f;
	pPageView->ViewToPDF(point, pt);
	int iCaret = pPara->GetCaretAt(&pt);
	if (iCaret < 0) {
		return 0;
	}

	



	
	m_curEditInfo.m_iCaret = iCaret;
	m_curEditInfo.m_iEndCaret = -1;
	m_curEditInfo.m_iLastCaret = -1;
	ShowCaret();
	
	float old_size = m_curEditInfo.m_fFontSize;
	IPDF_Font* pOldFont = m_curEditInfo.m_pCurFont;
	_LoadTextFormat(m_curEditInfo, pPara, iCaret);
	IPDF_Font* pF = m_curEditInfo.m_pCurFont;
	if (NULL == m_curEditInfo.m_pCurFont && pOldFont) {
		m_curEditInfo.m_pCurFont = pOldFont;
	}
	if (0 == m_curEditInfo.m_fFontSize && old_size > 0) {
		m_curEditInfo.m_fFontSize = old_size;
	}
	
	return 1;
}
int CAmdEdt_EditParaTool::EndTextEditing(IPDF_Paragraph* pPara, iAmdEdt_PageView* pPageView)
{
	if (pPageView) {
		pPageView->HideCaret();
	}
	
	BOOL bModifyPara = PAGE_MODIFY_PARA == (pPageView->GetModifyFlags() & PAGE_MODIFY_PARA);
	BOOL bModifyImg = PAGE_MODIFY_PAGEOBJ == (pPageView->GetModifyFlags() & PAGE_MODIFY_PAGEOBJ);
	if (bModifyPara || bModifyImg) {
		if (pPara) {
			pPara->GenerateForm();
		}
		pPageView->GetPDPage()->GenerateContent();
		
		pPageView->GetDocument()->UpdateUndoData();
	}

	m_curEditInfo.m_iCaret = -1;
	m_curEditInfo.m_iLastCaret = -1;
	m_curEditInfo.m_iEndCaret = -1;
	return 1; 
}
void CAmdEdt_EditParaTool::ShowCaret()
{
	if (!m_curEditInfo.m_pPara || !m_curEditInfo.m_pPageView || m_curEditInfo.m_iCaret < 0) {
		return;
	}
	int iCaret = m_curEditInfo.m_iCaret;
	if (m_curEditInfo.m_iEndCaret > iCaret) {
		iCaret = m_curEditInfo.m_iEndCaret;
	}
	PDSDK_FloatPoint top, bottom;
	m_curEditInfo.m_pPara->GetCaretPos(iCaret, &top, &bottom);
	m_curEditInfo.m_pPageView->ShowCaret(top, bottom);
}

static BOOL _IsRectContainOther(const PDSDK_FloatRect& src, const PDSDK_FloatRect& other) {
	if (other.left > src.left && other.right < src.right && other.bottom > src.bottom && other.top < src.top) {
		return TRUE;
	}
	return FALSE;
}

IPDF_PageObject* CAmdEdt_EditParaTool::GetObjectAt(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	PDSDK_FloatRect rcPara;
	IPDF_Paragraph* pClickedPara = NULL;
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (pAnalyser) {
		pClickedPara = pAnalyser->GetParagraph(&pt);
		if (pClickedPara) {
		
			PDSDK_FloatBox box;
			pClickedPara->GetBBox(&box);
			rcPara = PDSDK_FloatRect(box.left_bottom_x, box.left_bottom_y,
				box.right_top_x, box.right_top_y);
		}
	}

	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
	if (nSelObjs > 0) {
		iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
		if (pParam 
			&& pParam->GetPageView() == pPageView
			&& (0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
			|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

			IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
			if (pSelObj) {
				if (pSelObj->GetImageObject()) {
					if (m_pImgObjHandler) {
						if (m_pImgObjHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							return pSelObj;
						}
					}
				}
				else if (pSelObj->GetPathObject()) {
					if (m_pPathHandler) {
						if (m_pPathHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							return pSelObj;
						}
					}
				}

			}
			
		}
	}

	
	
	int iTopObj = -1;
	IPDF_PageObject* pTopObj = NULL;
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (pPage) {
		int nObjs = pPage->CountPageObjects();
		for (int i = nObjs-1; i >= 0; i--) {
			IPDF_PageObject* pObj = pPage->GetPageObject(i);
			if (NULL == pObj) {
				continue;
			}
			if (pObj->GetType() == PDF_PAGEOBJ_IMAGE || pObj->GetType() == PDF_PAGEOBJ_PATH) {
				PDSDK_FloatRect rcObj;
				pObj->GetBBox(&rcObj);
				if (rcObj.IsPointIn(pt.x, pt.y)) {
					pTopObj = pObj;
					iTopObj = i;
					break;
				}
			}
			else if(pObj->GetType() == PDF_PAGEOBJ_FORM){
				PDSDK_FloatRect rcObj;
				pObj->GetBBox(&rcObj);
				if (!rcObj.IsPointIn(pt.x, pt.y)) {
					continue;
				}
				IPDF_FormObject* pFromObj = pObj->GetFormObject();
				int n = pFromObj->GetPageObjCount();
				for (int j = 0; j < n; j++) {
					IPDF_PageObject* pSubObj = pFromObj->GetPageObj(j);
					if (pSubObj) {
						PDSDK_FloatRect rcSubObj;
						pSubObj->GetBBox(&rcSubObj);
						if (rcSubObj.IsPointIn(pt.x, pt.y)) {
							if (pSubObj->GetPathObject()|| pSubObj->GetImageObject()) {
								pTopObj = pSubObj;
								iTopObj = i;
							}
							break;
						}
						
					}
				}
			}
			
		}
		if (pTopObj) {
			if (pClickedPara) {
				unsigned long z = pClickedPara->GetZOrder();
				if (z > iTopObj) {
					if (pTopObj->GetType() == PDF_PAGEOBJ_PATH) {
						PDSDK_FloatRect rcObj;
						pTopObj->GetBBox(&rcObj);
						if (_IsRectContainOther(rcPara, rcObj)) {
							return pTopObj;
						}
					}
					return NULL;
				}
				
			}
			return pTopObj;
		}
	}
	
	return NULL;
}
static CRect _GetSelNodeRect(iAmdEdt_PageView* pPageView, iAmdEdt_ContentSelectionNode* pNode) {
	CRect rcBBox(0,0,0,0);
	int nType = pNode->GetDataType();
	if (nType == TYPE_SEL_NODE_PARA) {
		IPDF_Paragraph* pPara = (IPDF_Paragraph*)pNode->GetData();
		if (pPara) {
			PDSDK_FloatBox box;
			pPara->GetBBox(&box);
			if (pPara->IsRotate()) {

			}
			else {
				PDSDK_FloatRect rc(box.left_bottom_x, box.left_bottom_y, box.right_top_x, box.right_top_y);
				
				pPageView->PDFToView(rc, rcBBox);
			}
		}
	}
	else if (nType == TYPE_SEL_NODE_PATHOBJ || nType == TYPE_SEL_NODE_IMGOBJ) {
		IPDF_PageObject* pObj = (IPDF_PageObject*)pNode->GetData();
		if (pObj) {
			PDSDK_FloatRect rc;
			pObj->GetBBox(&rc);
			pPageView->PDFToView(rc, rcBBox);
		}
	}

	return rcBBox;
}


static void _GetCropControlRects(const CRect& rcBox, CRect& rcTL, CRect& rcLT, CRect& rcLB, CRect& rcBL,
	CRect& rcBR, CRect& rcRB, CRect& rcRT, CRect& rcTR)
{
	int w1 = 4;
	int w2 = 12;
	rcTL.SetRect(rcBox.left - w1, rcBox.top - w1, rcBox.left + w2, rcBox.top);
	rcLT.SetRect(rcBox.left - w1, rcBox.top, rcBox.left, rcBox.top + w2);
	rcLB.SetRect(rcBox.left - w1, rcBox.bottom - w2, rcBox.left, rcBox.bottom);
	rcBL.SetRect(rcBox.left - w1, rcBox.bottom, rcBox.left + w2, rcBox.bottom + w1);
	rcBR.SetRect(rcBox.right - w2, rcBox.bottom, rcBox.right + w1, rcBox.bottom + w1);
	rcRB.SetRect(rcBox.right, rcBox.bottom - w2, rcBox.right + w1, rcBox.bottom);
	rcRT.SetRect(rcBox.right, rcBox.top, rcBox.right + w1, rcBox.top + w2);
	rcTR.SetRect(rcBox.right - w2, rcBox.top - w1, rcBox.right + w1, rcBox.top);
}

static BOOL _SetCursor(BOOL bCroping, iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CPoint& point) {
	
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcWin;
	pPageView->PDFToView(rcBBox, rcWin);
	CRect rcInner = rcWin;
	
	
	LPWSTR type = IDC_ARROW;
	CRect rcLeftBottom; CRect rcBottomMid; CRect rcRightBottom;
	CRect rcRightMid; CRect rcRightTop; CRect rcTopMid;
	CRect rcLeftTop; CRect rcLeftMid;
	_GetParaControlRects(rcWin, rcLeftBottom, rcBottomMid, rcRightBottom, rcRightMid, rcRightTop, rcTopMid, rcLeftTop, rcLeftMid);
	CRect* pRects[8] = { &rcLeftBottom, &rcBottomMid, &rcRightBottom, &rcRightMid,
		&rcRightTop, &rcTopMid, &rcLeftTop,  &rcLeftMid };
	LPWSTR drags[8] = { IDC_SIZENESW, IDC_SIZENS, IDC_SIZENWSE , IDC_SIZEWE, IDC_SIZENESW, IDC_SIZENS, IDC_SIZENWSE , IDC_SIZEWE };
	BOOL bInDrags = FALSE;
	for (int i = 0; i < 8; i++) {
		if (pRects[i]->PtInRect(point)) {
			type = drags[i];
			bInDrags = TRUE;
			break;
		}
	}
	if (!bInDrags) {
		CRect rcOut = rcInner;
		rcOut.InflateRect(DRAGE_OBJ_SIZE + INNER_SPACE, DRAGE_OBJ_SIZE + INNER_SPACE);
		if (rcOut.PtInRect(point) && !rcInner.PtInRect(point)) {
			type = IDC_SIZEALL;
			::SetCursor(::LoadCursor(NULL, type));
			return TRUE;
		}
		else if (rcInner.PtInRect(point)) {
			type = MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT);
			HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), type);
			::SetCursor(hCursor);
			::DestroyCursor(hCursor);

			return TRUE;
		}

	}
	else {
		::SetCursor(::LoadCursor(NULL, type));
		return TRUE;
	}

	return FALSE;

}


int CAmdEdt_EditParaTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageView) {
		return 0;
	}
	iAmdEdt_Document* pAmdDoc = pPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return 0;
	}
	CloseFormatPane();

	
	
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
			return TRUE;
		}
	}

	
	
	IPDF_PageObject* pCurSelObj = NULL;
	BOOL bInSel = FALSE;
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
		if (pParam
			&& pParam->GetPageView() == pPageView
			&&
			(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
				|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

			IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
			if (pSelObj) {
				if (pSelObj->GetImageObject()) {
					if (m_pImgObjHandler) {
						if (m_pImgObjHandler->PtInObjEditRect(pSelObj, pPageView, point)
							&& !_IsParaAboveObjAt(pPageView, point, pSelObj)) {
							m_pImgObjHandler->Object_OnLButtonDown(pPageView, pSelObj, nFlags, point);
							bInSel = TRUE;
							pCurSelObj = pSelObj;
						}
					}
				}
				else if (pSelObj->GetPathObject()) {
					if (m_pPathHandler) {
						if (m_pPathHandler->PtInObjEditRect(pSelObj, pPageView, point)
							&& !_IsParaAboveObjAt(pPageView, point, pSelObj)) {
							m_pPathHandler->Object_OnLButtonDown(pPageView, pSelObj, nFlags, point);
							bInSel = TRUE;
							
						}
					}
				}

			}
		}
	}
	if (NULL == pCurSelObj) {
		m_pImgObjHandler->Object_OnLButtonDown(pPageView, NULL, 0, point);
	}

	m_bLBtnDown = TRUE;
	m_ptLBtnDown = point;
	m_ptOld = point;
	m_pCurHilightPara = NULL;

	

	iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();
	
	ClearSelection();
	CPoint ptBottom(0,0);
	

	
	if (bInSel) {
		pPageView->HideCaret();
		m_curEditInfo.Init();
		return TRUE;
	}
	else {
		pPageView->GetDocument()->ClearSelection();
	}

	
	BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
	BOOL bS = (HIBYTE(::GetKeyState(VK_SHIFT)) != 0);
	BOOL bA = (HIBYTE(::GetKeyState(VK_MENU)) != 0);
	if (!bC) {
		
		iAmdEdt_ContentSelectionNode* pNode = GetSelNode(pPageView, point);
		if (pNode) {
			CRect rcBBox = _GetSelNodeRect(pPageView, pNode);
			CRect rcOut = rcBBox;
			rcOut.InflateRect(8, 8);
			CRect rcInner = rcBBox;
			int x = rcInner.Width() >= 16 ? 4 : 0;
			int y = rcInner.Height() >= 16 ? 4 : 0;
			rcInner.DeflateRect(x, y);
			m_bMovingMulti = (rcOut.PtInRect(point) && !rcInner.PtInRect(point));
		}
		if (m_bMovingMulti) {
			m_curEditInfo.Init();
			return 1;
		}
		int nSels = pPageView->GetSelectedContentCount();
		if (nSels > 0) {
			pPageView->ClearSelectedContent();
			pPageView->GetContainView()->InvalidateView();
		}
		
	}
	else {
		m_curEditInfo.Init();
		if (m_pLbtnDownPageView && m_pLbtnDownPageView != pPageView) {
			m_pLbtnDownPageView->ClearSelectedContent();
			m_pLbtnDownPageView->GetContainView()->InvalidateView();
			m_pLbtnDownPageView = pPageView;
		}
		pPageView->GetDocument()->ClearSelection();
		DoMultiSelection(pPageView, point);
		m_bLBtnDown = FALSE;
		
		return TRUE;
	}
	m_pLbtnDownPageView = pPageView;
	
	
	
	IPDF_Paragraph* pFindPara = _GetParaByPoint(pPageView, point, 2);
	if (m_bAddTextModel) {
		if (!pFindPara) {
			return TRUE;
		}
		
	}
	BOOL bClickObjFirst = FALSE;
	if (pFindPara) {
		IPDF_PageObject* pClickedPageObj = GetObjectAt(pPageView, point);
		if (pClickedPageObj) {
			PDSDK_FloatRect box;
			pClickedPageObj->GetBBox(&box);
			float sObj = box.Width() * box.Height();
			PDSDK_FloatBox box2;
			pFindPara->GetBBox(&box2);
			float sPara = fabs((box2.right_bottom_x - box2.left_bottom_x)) * fabs((box2.left_top_y - box2.left_bottom_y));
			if (sPara > sObj) {
				pFindPara = NULL;
				bClickObjFirst = TRUE;
			}
			else {
				bClickObjFirst = FALSE;
			}
		}
	}
	
	
	if (NULL == m_curEditInfo.m_pPara || m_curEditInfo.m_nCurParaState != PARA_STATE_EDITING) {
		m_bSelectAll = FALSE;
		BOOL bInPara = FALSE;
		int iCurSelDrag = PARA_DRAGRECT_NONE;
		BOOL bInMoveArea = _GetMoveAndDragState(pPageView, point, iCurSelDrag, bInPara, pFindPara);
		if (bClickObjFirst) {
			pFindPara = NULL;
		}
		
		if (pFindPara) {
			m_curEditInfo.m_pPara = pFindPara;
			m_curEditInfo.m_pPageView = pPageView;
			m_curEditInfo.m_nCurParaState = PARA_STATE_EDITING;
			m_curEditInfo.m_iCurSelDragRect = PARA_DRAGRECT_NONE;
			if (!bInMoveArea && iCurSelDrag == PARA_DRAGRECT_NONE && bInPara) {
				StartTextEditing(pFindPara, pPageView, point);
			}
			if (bInMoveArea) {
				m_curEditInfo.m_iCaret = m_curEditInfo.m_iEndCaret = -1;
			}
			
			BOOL bInSel = FALSE;
			int nSels = pPageView->GetDocument()->GetSelectionCount();
			if (nSels > 0) {
				iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
				if (pParam 
					&& pParam->GetPageView() == pPageView
					&&
					(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
						|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {
					pPageView->GetDocument()->ClearSelection();
				}
			}
			pPageView->GetContainView()->InvalidateView();
			
		}
		else {
			
		
			
			
			
			if (!bInSel) {
				IPDF_PageObject* pPageObj = GetObjectAt(pPageView, point);
				if (pPageObj) {
					if (pPageObj->GetImageObject()) {
						if (m_pImgObjHandler) {
							m_pImgObjHandler->Object_OnLButtonDown(pPageView, pPageObj, nFlags, point);
						}
						pPageView->GetContainView()->SetDemoImgObj(pPageView, pPageObj, TRUE);
					}
					else if (pPageObj->GetPathObject()) {
						if (m_pPathHandler) {
							m_pPathHandler->Object_OnLButtonDown(pPageView, pPageObj, nFlags, point);
							pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, TRUE);
						}
					}
				}
				else {
					pPageView->GetDocument()->ClearSelection();
					
					if (m_pImgObjHandler) {
						m_pImgObjHandler->CropImg(NULL, NULL);
					}

					if (nSels > 0) {
						pPageView->GetContainView()->InvalidateView();
					}
					pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, TRUE);
				}
			}

		}
		return 1;
	}

	

	pFindPara = NULL;
	BOOL bInPara = FALSE;
	int iCurSelDrag = PARA_DRAGRECT_NONE;
	BOOL bInMoveArea = _GetMoveAndDragState(pPageView, point, iCurSelDrag, bInPara, pFindPara);
	if (NULL == pFindPara || (pFindPara && pFindPara != m_curEditInfo.m_pPara)) {
		if (m_curEditInfo.m_pPara) {
		
				CPoint pt(0, 0);
				pContainView->ShowFormatPane(FALSE, pt, pt, point, FALSE);
				

		
			EndTextEditing(m_curEditInfo.m_pPara, m_curEditInfo.m_pPageView);
			m_curEditInfo.m_nCurParaState = PARA_STATE_NONE;

			
			
















			
			
			
			IPDF_Paragraph* pOldEditing = m_curEditInfo.m_pPara;
			m_curEditInfo.m_pPara = NULL;
			m_curEditInfo.m_pPageView = pPageView;
			
		}
	}
	if (pFindPara) {
		IPDF_PageObject* pClickedPageObj = GetObjectAt(pPageView, point);
		if (pClickedPageObj) {
			PDSDK_FloatRect box;
			pClickedPageObj->GetBBox(&box);
			float sObj = box.Width() * box.Height();
			PDSDK_FloatBox box2;
			pFindPara->GetBBox(&box2);
			float sPara = fabs((box2.right_bottom_x - box2.left_bottom_x)) * fabs((box2.left_top_y - box2.left_bottom_y));
			if (sPara > sObj) {
				pFindPara = NULL;
			}
		}
	}
	if (pFindPara) {
		m_curEditInfo.m_nCurParaState = PARA_STATE_EDITING;
		m_curEditInfo.m_pPara = pFindPara;
		m_curEditInfo.m_pPageView = pPageView;
		m_curEditInfo.m_iCurSelDragRect = iCurSelDrag;
		
		CRect rcPage;
		pPageView->GetVisibleRect(rcPage);
		PDSDK_FloatBox box;
		_GetParaBoxInView(pPageView, pFindPara, box);
		if (bInMoveArea) {
			m_curEditInfo.m_nCurParaState = PARA_STATE_MOVING;
			if (!pFindPara->IsRotate()) {
				CRect rcBox(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
				rcBox.InflateRect(6, 6);
				m_curEditInfo.m_rcLastMoving = rcBox;
				m_curEditInfo.m_iCaret = m_curEditInfo.m_iLastCaret = -1;

				
			}
			else {
				
			}
		}
		else if (iCurSelDrag > PARA_DRAGRECT_NONE) {
			m_curEditInfo.m_nCurParaState = PARA_STATE_DRAGING;
			if (!pFindPara->IsRotate()) {
				CRect rcBox(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
				rcBox.InflateRect(6, 6);
				m_curEditInfo.m_rcLastMoving = rcBox;
			}
			else {
				
			}
			_InValidateParaRect(pPageView, pFindPara, CRect(0,0,0,0), PARA_STATE_EDITING);
			
		}
		else if (bInPara) {
			m_curEditInfo.m_nCurParaState = PARA_STATE_EDITING;
			m_curEditInfo.m_rcLastMoving.SetRectEmpty();
			m_curEditInfo.m_iCurSelDragRect = PARA_DRAGRECT_NONE;
			StartTextEditing(pFindPara, pPageView, point);
			_InValidateParaRect(pPageView, pFindPara, CRect(0,0,0,0), PARA_STATE_EDITING);
		}
		
	}
	else {
		
		
		BOOL bInSel = FALSE;
		int nSels = pPageView->GetDocument()->GetSelectionCount();
		if (nSels > 0) {
			iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
			if (pParam 
				&& pParam->GetPageView() == pPageView
				&& 
				(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
				|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

				IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
				if (pSelObj) {
					if (pSelObj->GetImageObject()) {
						if (m_pImgObjHandler) {
							if (m_pImgObjHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
								m_pImgObjHandler->Object_OnLButtonDown(pPageView, pSelObj, nFlags, point);
								bInSel = TRUE;
							}
							pPageView->GetContainView()->SetDemoImgObj(pPageView, pSelObj, TRUE);
						}
					}
					else if (pSelObj->GetPathObject()) {
						if (m_pPathHandler) {
							if (m_pPathHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
								m_pPathHandler->Object_OnLButtonDown(pPageView, pSelObj, nFlags, point);
								bInSel = TRUE;
							}
							pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, TRUE);
						}
					}
					
				}
			}	
		}
		
		if (!bInSel) {
			IPDF_PageObject* pPageObj = GetObjectAt(pPageView, point);
			if (pPageObj) {
				if (pPageObj->GetImageObject()) {
					if (m_pImgObjHandler) {
						m_pImgObjHandler->Object_OnLButtonDown(pPageView, pPageObj, nFlags, point);
					}
					pPageView->GetContainView()->SetDemoImgObj(pPageView, pPageObj, TRUE);
				}
				else if (pPageObj->GetPathObject()) {
					if (m_pPathHandler) {
						m_pPathHandler->Object_OnLButtonDown(pPageView, pPageObj, nFlags, point);
					}
					pPageView->GetContainView()->SetDemoImgObj(NULL, NULL, TRUE);
				}
				pPageView->HideCaret();
				m_curEditInfo.Init();
			}
			else {
				pPageView->GetDocument()->ClearSelection();

				if (m_pImgObjHandler) {
					m_pImgObjHandler->CropImg(NULL, NULL);
				}

				if (nSels > 0) {
					pPageView->GetContainView()->InvalidateView();
				}
				pPageView->GetContainView()->SetDemoImgObj(NULL, NULL, TRUE);
			}
		}
		
		
	}
	
	SetDragAndMoveCursor(pPageView, point);
	return 1;
}


static void _InvalidateMovingLines(iAmdEdt_PageContainView* pContainView, const CRect& rcMoveing, const CRect& rcPage)
{
	pContainView->InvalidateView();
	return;



	



































}
void CAmdEdt_EditParaTool::CloseFormatPane()
{
	if (m_pFormatPane) {
		CRect rcPane;
		m_pFormatPane->GetWindowRect(&rcPane);
		m_pFormatPane->ShowWindow(SW_HIDE);
		m_pFormatPane->DestroyWindow();
		delete m_pFormatPane;
		m_pFormatPane = NULL;

	}
}
void CAmdEdt_EditParaTool::ShowFormatPane(const CPoint& point)
{
	
	if (!m_curEditInfo.m_pPageView || !m_curEditInfo.m_pPara) {
		return;
	}

	iAmdEdt_PageContainView* pContainView = m_curEditInfo.m_pPageView->GetContainView();
	if (NULL == pContainView) {
		return;
	}
	if (NULL == m_pFormatPane) {
		m_pFormatPane = new CEditTextPane(pContainView->GetWnd());
		m_pFormatPane->Create(IDD_EDITTEXT_PANE);
		
		
		
		
		
	}
	
	CRect rcPane;
	m_pFormatPane->GetWindowRect(&rcPane);
	int iCaret = m_curEditInfo.m_iCaret;
	if (m_curEditInfo.m_iEndCaret >= 0 &&
		m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {
		iCaret = m_curEditInfo.m_iEndCaret;
	}
	else if (m_curEditInfo.m_iCaret >= 0) {
		iCaret = m_curEditInfo.m_iCaret;
	}
	else {
		iCaret = -1;
	}

	m_curEditInfo.m_clrText = iCaret >= 0 ? m_curEditInfo.m_pPara->GetFontColor(iCaret) : 0;
	if (iCaret >= 0) {
		m_pFormatPane->UpdateFormatUI(m_curEditInfo.m_pCurFont, m_curEditInfo.m_fFontSize,
			m_curEditInfo.m_pPara->GetAlign(iCaret), m_curEditInfo.m_pPara->IsItalic(iCaret),
			m_curEditInfo.m_pPara->IsBold(iCaret), m_curEditInfo.m_pPara->IsUnderline(iCaret),
			m_curEditInfo.m_pPara->IsStrikeout(iCaret), m_curEditInfo.m_nScript, m_curEditInfo.m_clrText,
			m_curEditInfo.m_fCharSpace, m_curEditInfo.m_fWordSpace, m_curEditInfo.m_fLineSpace);

	}
	
	

	CRect rcClient;
	pContainView->GetWnd()->GetClientRect(&rcClient);

	PDSDK_FloatBox box;
	m_curEditInfo.m_pPara->GetBBox(&box);
	PDSDK_FloatRect rcPara(box.left_bottom_x, box.left_bottom_y, box.right_top_x, box.right_top_y);
	CRect rcWin;
	m_curEditInfo.m_pPageView->PDFToView(rcPara, rcWin);


	CRect rcSel = rcWin;
	if (iCaret != -1) {
		rcSel.SetRect(point.x, point.y, point.x, point.y);
	}
	CRect rcNew = PlacePaneNearSelection(rcSel, point, rcPane.Size(), rcClient, 0);
	pContainView->View_ClientToScreen(rcNew);
	
	m_pFormatPane->MoveWindow(rcNew);

	
	m_pFormatPane->ShowWindow(SW_SHOW);
	m_pFormatPane->UpdateWindow();
}

void CAmdEdt_EditParaTool::MoveSelectedContent(iAmdEdt_PageView* pPageView, float xOffset, float yOffset)
{
	pPageView->GetDocument()->GetUndo()->BeginGroup(L"MoveMulti");
	int nSels = pPageView->GetSelectedContentCount();
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_ContentSelectionNode* pNode = pPageView->GetSelectedContent(i);
		if (pNode) {
			CRect rcNode;
			int nType = pNode->GetDataType();
			if (nType == TYPE_SEL_NODE_PARA) {
				IPDF_Paragraph* pPara = (IPDF_Paragraph*)pNode->GetData();
				if (pPara) {
					OffsetPara(pPageView, pPara, xOffset, yOffset);
				}
				
			}
			else if (nType == TYPE_SEL_NODE_IMGOBJ || nType == TYPE_SEL_NODE_PATHOBJ) {
				IPDF_PageObject* pObj = (IPDF_PageObject*)pNode->GetData();


				int iObj = pPageView->GetPDPage()->GetZOrder(pObj);
				
				if (0 == pObj->GetObjID()) {
					int nID = pPageView->GenerateObjID();
					pObj->SetObjID(nID);
				}
				CAmdEdt_PageObjUndo_Move* pUndoItem = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pObj);
				pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
				

				pObj->Offset(xOffset, yOffset);
				pUndoItem->CloneCurObj(pObj);
			}

		}
	}
	pPageView->GetDocument()->GetUndo()->EndGroup();
}
int CAmdEdt_EditParaTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	
	if (m_bLBtnDown && _IsClickDistance(m_ptLBtnDown, point)) {
		
		int nSels = pPageView->GetDocument()->GetSelectionCount();
		if (nSels > 0) {
			iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
			if (pParam
				&& pParam->GetPageView() == pPageView
				&&
				(0 == pParam->GetSelectionType().CompareNoCase("ImgObj"))) {

				IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
				if (pSelObj) {
					int nDragType = pPageView->GetCurDraggingType();
					if (nDragType > 0) {
						if (pSelObj->GetImageObject()) {
							if (m_pImgObjHandler 
								&& m_pImgObjHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
								m_pImgObjHandler->Object_OnMoved(pPageView, pSelObj, nDragType, m_ptLBtnDown, point);
								m_pImgObjHandler->Object_OnLButtonUp(pPageView, pSelObj, 0, point);
								m_bLBtnDown = FALSE;
								m_pLbtnDownPageView = NULL;
								return TRUE;
							}
						}
						
					}
				}
			}
		}
	}

	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
	
	if (m_bLBtnDown 
		&& m_pLbtnDownPageView == pPageView 
		&& NULL == m_curEditInfo.m_pPara
		&& nSelObjs == 0
		&& !m_rcSelBound.IsRectEmpty()
		&& m_rcSelBound.Width() > 10
		&& m_rcSelBound.Height() > 10) {

		if (!m_rcSelBound.IsRectEmpty() ) {
			SelectByBound(pPageView, m_rcSelBound);
		}
		CRect rcInv = m_rcSelBound;
		rcInv.InflateRect(10, 10);

		m_bLBtnDown = FALSE;
		m_pLbtnDownPageView = NULL;
		m_rcSelBound.SetRectEmpty();
		pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);

		return 1;
	}
	if (m_bMovingMulti) {
		if (_IsClickDistance(m_ptLBtnDown, point)) {
			m_bMovingMulti = FALSE;
			m_bLBtnDown = FALSE;
			m_pLbtnDownPageView = NULL;
			pPageView->GetContainView()->InvalidateView();
			return 1;
		}
		
		PDSDK_FloatPoint ptCur;
		pPageView->ViewToPDF(point, ptCur);
		PDSDK_FloatPoint ptStart;
		pPageView->ViewToPDF(m_ptLBtnDown, ptStart);
		float xOffset = ptCur.x - ptStart.x;
		float yOffset = ptCur.y - ptStart.y;

		MoveSelectedContent(pPageView, xOffset, yOffset);
		pPageView->GetDocument()->SetChanged(TRUE);
		m_bMovingMulti = FALSE;
		m_bLBtnDown = FALSE;
		m_pLbtnDownPageView = NULL;
		pPageView->GetContainView()->SetViewContentChanged();
		pPageView->GetContainView()->InvalidateView();
		return 1;
	}
	BOOL bLBtnDown = m_bLBtnDown;
	m_bLBtnDown = FALSE;
	m_pLbtnDownPageView = NULL;
	if (NULL == pPageView) {
		return 0;
	}
	
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (m_bAddTextModel) {
			
			IPDF_Paragraph* pFindPara = _GetParaByPoint(pPageView, point, 2);
			if (!pFindPara) {
				m_curEditInfo.m_pPageView = pPageView;
				PDSDK_FloatPoint ptDoc; ptDoc.x = 0; ptDoc.y = 0;
				pPageView->ViewToPDF(point, ptDoc);

				CString csFont = m_pApp->GetFontMapper()->GetDefualtFontName();
				int iFont = m_pApp->GetFontMapper()->FindFont(csFont);
				if (iFont > 0) {
					m_curEditInfo.m_pCurFont = m_pApp->GetFontMapper()->AddFontToPDF(pPageView->GetDocument()->GetPDDoc(), iFont);
				}
				else {
					
				}

				IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
				m_curEditInfo.m_pPara = pAnalyser->NewParagraphAt(&ptDoc, 20, 12);
				m_curEditInfo.m_bNewAdd = TRUE;
				m_curEditInfo.m_iCaret = 0;
				m_curEditInfo.m_fFontSize = 12.f;
				m_curEditInfo.m_clrText = COLOR_ARGB_MAKE(255, 0, 0, 0);
				m_curEditInfo.m_bItalic = FALSE;
				m_curEditInfo.m_bBold = FALSE;
				m_curEditInfo.m_nScript = 0;
				m_curEditInfo.m_nAlign = 0;
				ShowCaret();
				m_curEditInfo.m_nCurParaState = PARA_STATE_EDITING;

				m_bAddTextModel = FALSE;
				
				pPageView->GetContainView()->InvalidateView();
				pPageView->GetDocument()->SetChanged(TRUE);

				CAmdEdt_NewParaUndo* pUndo = new CAmdEdt_NewParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
					m_curEditInfo.m_pPageView->GetPageViewIndex());
				int iPara = -1;
				int nPara = pAnalyser->GetParagraphCount();
				for (int i = nPara - 1; i >= 0; i--) {
					IPDF_Paragraph* p = pAnalyser->GetParagraph(i);
					if (p && p == m_curEditInfo.m_pPara) {
						iPara = i;
						break;

					}
				}
				pUndo->SetUndoInfo(this, ptDoc, iPara, 20, 12);
				m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pUndo);
			}
			
			
		
	}
	else {
		
		int nSels = pPageView->GetDocument()->GetSelectionCount();
		if (nSels > 0) {
			iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
			if (pParam 
				&& pParam->GetPageView() == pPageView
				&&
				(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
					|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

				IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
				if (pSelObj) {
					int nDragType = pPageView->GetCurDraggingType();
					if (nDragType > 0) {
						if (pSelObj->GetImageObject()) {
							if (m_pImgObjHandler) {
								
								m_pImgObjHandler->Object_OnMoved(pPageView, pSelObj, nDragType, m_ptLBtnDown, point);
								return TRUE;
								
							}
						}
						else if (pSelObj->GetPathObject()) {
							if (m_pPathHandler) {
								
								m_pPathHandler->Object_OnMoved(pPageView, pSelObj, nDragType, m_ptLBtnDown, point);
								return TRUE;
								
							}
						}
					}


				}
			}
		}
	}

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara) {
		if (bLBtnDown) {
			if (PARA_STATE_MOVING == m_curEditInfo.m_nCurParaState ||
				PARA_STATE_DRAGING == m_curEditInfo.m_nCurParaState) {
				CloseFormatPane();
			}
			else {
				ShowFormatPane(point);
			}
			
		}
		else {
			CloseFormatPane();
		}
		if (PARA_STATE_EDITING == m_curEditInfo.m_nCurParaState) {
			if (m_curEditInfo.m_iEndCaret > -1 && m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret != m_curEditInfo.m_iCaret) {
				m_curEditInfo.m_pPageView->HideCaret();
			}
			 
		}
		else if (PARA_STATE_MOVING == m_curEditInfo.m_nCurParaState ||
			PARA_STATE_DRAGING == m_curEditInfo.m_nCurParaState) {
			CRgn oldRgn;
			_GetParaRgn(m_curEditInfo.m_pPara, pCTM, 12, oldRgn);
			PDSDK_FloatPoint ptCur; ptCur.x = point.x; ptCur.y = point.y;
			PDSDK_FloatPoint ptStart; ptStart.x = m_ptLBtnDown.x; ptStart.y = m_ptLBtnDown.y;

			IPDF_Matrix* pRevers = PDSDK_NewMatrix();
			pRevers->SetReverse(pCTM);
			pRevers->TransformPoint(&ptCur);
			pRevers->TransformPoint(&ptStart);
			pRevers->Release();
			

			if (PARA_STATE_MOVING == m_curEditInfo.m_nCurParaState) {
				float dx = ptCur.x - ptStart.x;
				float dy = ptCur.y - ptStart.y;
				OffsetPara(pPageView, m_curEditInfo.m_pPara, dx, dy);
				DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
				m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
				
				pPageView->GetDocument()->SetChanged(TRUE);
			}
			else if (PARA_STATE_DRAGING == m_curEditInfo.m_nCurParaState) {
				float dx = ptStart.x - ptCur.x;
				
				int nSide = -1;;
				if (m_curEditInfo.m_iCurSelDragRect == PARA_DRAGRECT_RIGHTMID) {
					nSide = 1;
				}else if(m_curEditInfo.m_iCurSelDragRect == PARA_DRAGRECT_LEFTMID) {
					nSide = 0;
				}
				if (nSide >= 0) {
					CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pPageView->GetDocument(),
						pPageView->GetPageViewIndex());
					IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_RESIZEWIDTH);

					m_curEditInfo.m_pPara->ResizeWidth(nSide, dx, pItem);

					if (pPageView->GetDocument()) {
						pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);
					}
					DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
					m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
					pPageView->GetDocument()->SetChanged(TRUE);
					
				}
				
			
			}
			
			if (PARA_STATE_MOVING == m_curEditInfo.m_nCurParaState ||
				PARA_STATE_DRAGING == m_curEditInfo.m_nCurParaState) {
				CRect rcMoveing = m_curEditInfo.m_rcLastMoving;
				m_curEditInfo.m_rcLastMoving.SetRectEmpty();

				CRgn newRgn;
				_GetParaRgn(m_curEditInfo.m_pPara, pCTM, 8, newRgn);
				iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();

				if (pContainView) {
					pContainView->SetViewContentChanged();
					pContainView->InvalidateViewRgn(&oldRgn);
					pContainView->InvalidateViewRgn(&newRgn);

					CRect rcPage;
					pPageView->GetVisibleRect(rcPage);
					_InvalidateMovingLines(pContainView, rcMoveing, rcPage);
				}
				newRgn.DeleteObject();
				oldRgn.DeleteObject();

				if (PARA_STATE_MOVING == m_curEditInfo.m_nCurParaState) {
					m_curEditInfo.m_pPageView->HideCaret();
				}
				else {
					ShowCaret();
				}

				m_curEditInfo.m_nCurParaState = PARA_STATE_EDITING;
				m_curEditInfo.m_iCurSelDragRect = -1;
				m_curEditInfo.m_rcLastMoving.SetRectEmpty();
				
				
			}

		}
	}
	else {
	}
	
	pCTM->Release();
	
	SetDragAndMoveCursor(pPageView, point);
	return 1;
}
int CAmdEdt_EditParaTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	IPDF_Paragraph* pFindPara = NULL;
	BOOL bInPara = FALSE;
	
	int iCurSelDragRect = PARA_STATE_NONE;
	BOOL bInMoveArea = _GetMoveAndDragState(pPageView, point, iCurSelDragRect, bInPara, pFindPara);
	if (bInPara && pFindPara) {
		
		
		m_curEditInfo.m_pPara = pFindPara;
		m_curEditInfo.m_nCurParaState = iCurSelDragRect;
	}
	return 1;
}


int CAmdEdt_EditParaTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageView || !pPageView->IsVisible()) {
		return 0;
	}
	m_ptCurMouse = point;
	
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
	if (!m_bLBtnDown && nSelObjs > 0) {
		iAmdEdt_HandlerParam* pSel = pPageView->GetDocument()->GetSelection(0);
		if (pSel  
			&& 
			(0 == pSel->GetSelectionType().CompareNoCase("ImgObj") 
						|| 0 == pSel->GetSelectionType().CompareNoCase("PathObj"))) {
			IPDF_PageObject* pSelObj = (IPDF_PageObject*)pSel->GetPrivate();
			if (pSelObj) {
			
			
			
				if (pSelObj->GetImageObject()) {
					if (m_pImgObjHandler) {
						m_pImgObjHandler->Object_OnMouseMove(pPageView, pSelObj, nFlags, point);
					}
				}
			}
		}
	}

	
	if (m_bLBtnDown && m_pLbtnDownPageView == pPageView 
		&& NULL == m_curEditInfo.m_pPara && nSelObjs == 0){
		CRect rc(m_ptLBtnDown, point);
		rc.NormalizeRect();

		CRect rcInv = rc;
		if (!m_rcSelBound.IsRectEmpty()) {
			rcInv.UnionRect(rc, m_rcSelBound);
		}
	
		rcInv.InflateRect(10, 10);
		m_rcSelBound = rc;
		pPageView->GetContainView()->InvalidateView();
		
		return 1;

	}

	int nSels = pPageView->GetSelectedContentCount();
	if (nSels > 0) {
		if (m_bMovingMulti) {
			m_ptOld = point;
			::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
			pPageView->GetContainView()->InvalidateView();
			return 1;
		}

		iAmdEdt_ContentSelectionNode* pNode = GetSelNode(pPageView, point);
		if (pNode) {
			int nInf = 4;
			CRect rcBBox = _GetSelNodeRect(pPageView, pNode);
			CRect rcOut = rcBBox;
			rcOut.InflateRect(8, 8);
			CRect rcInner = rcBBox;
			int x = rcInner.Width() >= 16 ? 4 : 0;
			int y = rcInner.Height() >= 16 ? 4 : 0;
			rcInner.DeflateRect(x, y);
			if ((rcOut.PtInRect(point) && !rcInner.PtInRect(point))) {
				::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
			}
			else if (!rcOut.PtInRect(point)) {
				::SetCursor(::LoadCursor(NULL, IDC_ARROW));
			}
			else {
				::SetCursor(::LoadCursor(NULL, IDC_ARROW));
			}
			
		}
		else {
			::SetCursor(::LoadCursor(NULL, IDC_ARROW));
		}
		return 1;
	}

	
	
	

	
	SetDragAndMoveCursor(pPageView, point);
	

	
	if (m_bLBtnDown) {
		int nSels = pPageView->GetDocument()->GetSelectionCount();
		if (nSels > 0) {
			iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
			if (pParam &&
				(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
					|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

				IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
				if (pSelObj) {
					
					if (m_ptOld == m_ptLBtnDown && _IsClickDistance(m_ptLBtnDown, point)) {
						return TRUE;
					}
					int nDragType = pPageView->GetCurDraggingType();
					if (nDragType > 0) {
						if (pSelObj->GetImageObject()) {
							if (m_pImgObjHandler) {
								
								m_pImgObjHandler->Object_OnMoving(pPageView, pSelObj, nDragType,
									m_ptLBtnDown, m_ptOld, point, m_ptOld == m_ptLBtnDown);
								m_ptOld = point;
								return TRUE;
								
							}
						}
						else if (pSelObj->GetPathObject()) {
							if (m_pPathHandler) {
								
								m_pPathHandler->Object_OnMoving(pPageView, pSelObj, nDragType,
									m_ptLBtnDown, m_ptOld, point, m_ptOld == m_ptLBtnDown);
								m_ptOld = point;
								return TRUE;
								
							}
						}
					}
				}
			}
		}
	}


	CRect rcPage;
	pPageView->GetVisibleRect(rcPage);
	iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();

	if (m_curEditInfo.m_nCurParaState == PARA_STATE_MOVING ||
		m_curEditInfo.m_nCurParaState == PARA_STATE_DRAGING){
		if (!m_curEditInfo.m_pPara || !m_curEditInfo.m_pPageView) {
			return 0;
		}
		m_pCurHilightPara = NULL;

		IPDF_Matrix* pCTM = PDSDK_NewMatrix();
		pPageView->GetCTM(pCTM);

		CRect rcPage;
		pPageView->GetVisibleRect(rcPage);
		PDSDK_FloatBox box;
		_GetParaBoxInView(pPageView, m_curEditInfo.m_pPara, box);

		if (m_curEditInfo.m_nCurParaState == PARA_STATE_DRAGING &&
			m_curEditInfo.m_iCurSelDragRect > PARA_DRAGRECT_NONE) {
			int dx = point.x - m_ptLBtnDown.x;
			int dy = point.y - m_ptLBtnDown.y;

			if (!m_curEditInfo.m_pPara->IsRotate()) {
				CRect rect(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
				CRect rcStore = rect;
				rcStore.DeflateRect(2, 2);
				if (PARA_DRAGRECT_LEFTBOTTOM == m_curEditInfo.m_iCurSelDragRect) {
					rect.left += dx;
					rect.bottom += dy;
				}
				else if (PARA_DRAGRECT_BOTTOMMID == m_curEditInfo.m_iCurSelDragRect) {
					rect.bottom += dy;
				}
				else if (PARA_DRAGRECT_RIGHTBOTTOM == m_curEditInfo.m_iCurSelDragRect) {
					rect.right += dx;
					rect.bottom += dy;
				}
				else if (PARA_DRAGRECT_RIGHTMID == m_curEditInfo.m_iCurSelDragRect) {
					rect.right += dx;
				}
				else if (PARA_DRAGRECT_RIGHTTOP == m_curEditInfo.m_iCurSelDragRect) {
					rect.right += dx;
					rect.top += dy;
				}
				else if (PARA_DRAGRECT_TOPMID == m_curEditInfo.m_iCurSelDragRect) {
					rect.top += dy;
				}
				else if (PARA_DRAGRECT_LEFTTOP == m_curEditInfo.m_iCurSelDragRect) {
					rect.left += dx;
					rect.top += dy;
				}
				else if (PARA_DRAGRECT_LEFTMID == m_curEditInfo.m_iCurSelDragRect) {
					rect.left += dx;
				}
				if (!m_curEditInfo.m_rcLastMoving.IsRectEmpty()) {
					CRect rcInv = m_curEditInfo.m_rcLastMoving;
					m_curEditInfo.m_rcLastMoving.SetRectEmpty();
					
					_InvalidateMovingLines(pContainView, rcInv, rcPage);
				}

				if (rect.right <= rcStore.left) {
					rect.right = rcStore.left;
				}
				if (rect.left >= rcStore.right) {
					rect.left = rcStore.right;
				}
				if (rect.bottom <= rcStore.top) {
					rect.bottom = rcStore.top;
				}
				if (rect.top >= rcStore.bottom) {
					rect.top = rcStore.bottom;
				}
				
				m_curEditInfo.m_rcLastMoving = rect;
				CRect rcInv = m_curEditInfo.m_rcLastMoving;
				_InvalidateMovingLines(pContainView, rcInv, rcPage);
			}
			else {
				
			}
		}
		else if (m_curEditInfo.m_nCurParaState == PARA_STATE_MOVING) {
			if (!m_curEditInfo.m_pPara->IsRotate()) {
				CRect rect(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
				
				if (!m_curEditInfo.m_rcLastMoving.IsRectEmpty()) {
					CRect rcInv = m_curEditInfo.m_rcLastMoving;
					m_curEditInfo.m_rcLastMoving.SetRectEmpty();
					_InvalidateMovingLines(pContainView, rcInv, rcPage);

				}
				int dx = point.x - m_ptLBtnDown.x;
				int dy = point.y - m_ptLBtnDown.y;
				rect.OffsetRect(dx, dy);
				m_curEditInfo.m_rcLastMoving = rect;

				CRect rcInv = m_curEditInfo.m_rcLastMoving;
				_InvalidateMovingLines(pContainView, rcInv, rcPage);

			}
			else {
				
			}
		}

		pCTM->Release();
	}
	else if (m_curEditInfo.m_nCurParaState == PARA_STATE_EDITING && m_bLBtnDown) {
		PDSDK_FloatPoint pt; pt.x = point.x; pt.y = point.y;
		m_curEditInfo.m_pPageView->ViewToPDF(point, pt);
		IPDF_Paragraph* pCurPara = _GetParaByPoint(pPageView, point);
		if (m_curEditInfo.m_pPara && pCurPara == m_curEditInfo.m_pPara) {
			int iEnd = m_curEditInfo.m_pPara->GetCaretAt(&pt);
			if (iEnd > -1 && iEnd != m_curEditInfo.m_iEndCaret) {
				if (m_curEditInfo.m_iCaret >= 0) {
					m_curEditInfo.m_iLastCaret = m_curEditInfo.m_iEndCaret;
					m_curEditInfo.m_iEndCaret = iEnd;
					this->DrawSelection_Moving();
				}
				
			}
		}
		
	}
	else {
		IPDF_Paragraph* pPara = _GetParaByPoint(pPageView, point);
		if (pPara) {
			if (m_curEditInfo.m_pPara == pPara || m_pCurHilightPara == pPara) {
				
			}
			else {
				IPDF_Paragraph* pOldHilight = m_pCurHilightPara;
				m_pCurHilightPara = pPara;
				CDC* pDC = pContainView->GetViewDC();
				if (pDC) {
					if (pOldHilight) {
						_DrawParaBound(pPageView, pOldHilight, FALSE, FALSE, FALSE, pDC->GetSafeHdc());
					}
					if (m_pCurHilightPara) {
						_DrawParaBound(pPageView, m_pCurHilightPara, FALSE, TRUE, FALSE, pDC->GetSafeHdc());
					}
					pContainView->ReleaseViewDC(pDC);
				}
			}
		}
		else {
			if (m_pCurHilightPara && m_pCurHilightPara != m_curEditInfo.m_pPara) {
				iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();
				CDC* pDC = pContainView->GetViewDC();
				if (pDC) {
					_DrawParaBound(pPageView, m_pCurHilightPara, FALSE, FALSE, FALSE, pDC->GetSafeHdc());
					pContainView->ReleaseViewDC(pDC);
				}
				m_pCurHilightPara = NULL;
				if (m_curEditInfo.m_nCurParaState != PARA_STATE_EDITING
					&& m_curEditInfo.m_nCurParaState != PARA_STATE_MOVING
					&& m_curEditInfo.m_nCurParaState != PARA_STATE_DRAGING) {
					m_curEditInfo.m_pPara = NULL;
					m_curEditInfo.m_pPageView = NULL;
				}
				
			}

			
		BOOL bDragObject = FALSE;
			if (m_bLBtnDown) {
				int nSels = pPageView->GetDocument()->GetSelectionCount();
				if (nSels > 0) {
					iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
					if (pParam 
						&& pParam->GetPageView() == pPageView
						&&
						(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
							|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

						IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
						if (pSelObj) {
							int nDragType = pPageView->GetCurDraggingType();
							if (nDragType > 0) {
								if (pSelObj->GetImageObject()) {
									if (m_pImgObjHandler) {
										
										m_pImgObjHandler->Object_OnMoving(pPageView, pSelObj, nDragType,
											m_ptLBtnDown, m_ptOld, point, m_ptOld == m_ptLBtnDown);
										bDragObject = TRUE;
										
									}
								}
								else if (pSelObj->GetPathObject()) {
									if (m_pPathHandler) {
										
										m_pPathHandler->Object_OnMoving(pPageView, pSelObj, nDragType,
											m_ptLBtnDown, m_ptOld, point, m_ptOld == m_ptLBtnDown);
										bDragObject = TRUE;
										
									}
								}
							}
						}
					}
				}
			}
			else {
				if (m_bAddTextModel) {
					m_ptOld = point;
					return 1;
				}
			BOOL bSetParaCursor = FALSE;
				if (m_curEditInfo.m_pPara) {
					PDSDK_FloatBox box;
					m_curEditInfo.m_pPara->GetBBox(&box);
					if (!m_curEditInfo.m_pPara->IsRotate()) {
						PDSDK_FloatRect rcPara(box.left_bottom_x, box.left_bottom_y, box.right_top_x, box.right_top_y);

						CRect rcWin;
						pPageView->PDFToView(rcPara, rcWin);
						CRect rcOut = rcWin;
						int nInflate = DRAGE_OBJ_SIZE + INNER_SPACE;
						rcOut.InflateRect(nInflate, nInflate);
						if (rcOut.PtInRect(point)) {
							bSetParaCursor = TRUE;
						}
					}
				}
				
				if (!bSetParaCursor) {
					IPDF_PageObject* pCatchObj = GetObjectAt(pPageView, point);
					if (pCatchObj) {
						if (pCatchObj->GetImageObject()) {
							if (m_pImgObjHandler) {
								m_pImgObjHandler->Object_OnMouseMove(pPageView, pCatchObj, nFlags, point);
							}
						}
						else if (pCatchObj->GetPathObject()) {
							if (m_pPathHandler) {
								m_pPathHandler->Object_OnMouseMove(pPageView, pCatchObj, nFlags, point);
							}
						}
					}
					else {
						IPDF_PageObject* pOldObj = pPageView->GetCurMouseOveringObj();
						if (pOldObj) {
							pPageView->SetCurMouseOveringObj(NULL);
							PDSDK_FloatRect rcBBox;
							pOldObj->GetBBox(&rcBBox);
							CRect rcWin;
							pPageView->PDFToView(rcBBox, rcWin);
							rcWin.InflateRect(2, 2);
							pPageView->GetContainView()->InvalidateViewRect(rcWin.left, rcWin.top, rcWin.right, rcWin.bottom);
							::SetCursor(::LoadCursor(NULL, IDC_ARROW));
						}

						

					}
				}
				
			}
		}
	}
	
	m_ptOld = point;
	return 1;
}
int CAmdEdt_EditParaTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) 
{ 
	CloseFormatPane();

	m_bLBtnDown = FALSE;
	m_bMovingMulti = FALSE;
	m_rcSelBound.SetRectEmpty();
	m_pCurHilightPara = NULL;

BOOL bInSel = FALSE;
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
	if (nSelObjs > 0) {
		iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
		if (pParam 
			&& pParam->GetPageView() == pPageView
			&&
			(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
				|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

			IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
			if (pSelObj) {
				if (pSelObj->GetImageObject()) {
					if (m_pImgObjHandler) {
						if (m_pImgObjHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							m_pImgObjHandler->Object_OnRButtonDown(pPageView, pSelObj, nFlags, point);
							bInSel = TRUE;
						}
					}
				}
				else if (pSelObj->GetPathObject()) {
					if (m_pPathHandler) {
						if (m_pPathHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							m_pPathHandler->Object_OnRButtonDown(pPageView, pSelObj, nFlags, point);
							bInSel = TRUE;
						}
					}
				}

			}
		}
	}
	if (bInSel) {
		return TRUE;
	}
	pPageView->GetDocument()->ClearSelection();
	
	
	if (!bInSel) {
		IPDF_PageObject* pPageObj = GetObjectAt(pPageView, point);
		if (pPageObj) {
			if (pPageObj->GetImageObject()) {
				iAmdEdt_ContentSelectionNode* pNode = GetSelNode(pPageView, point);
				if (!pNode) {
					if (m_pImgObjHandler) {
						m_pImgObjHandler->Object_OnRButtonDown(pPageView, pPageObj, nFlags, point);
					}
				}
				
				pPageView->GetContainView()->SetDemoImgObj(pPageView, pPageObj, TRUE);
			}
			else if (pPageObj->GetPathObject()) {
				iAmdEdt_ContentSelectionNode* pNode = GetSelNode(pPageView, point);
				if (!pNode) {
					if (m_pPathHandler) {
						m_pPathHandler->Object_OnRButtonDown(pPageView, pPageObj, nFlags, point);
						pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, TRUE);
					}
				}
			}
		}
		else {
			pPageView->GetDocument()->ClearSelection();

			if (m_pImgObjHandler) {
				m_pImgObjHandler->CropImg(NULL, NULL);
			}

			if (nSelObjs > 0) {
				pPageView->GetContainView()->InvalidateView();
			}
			pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, TRUE);
		}
	}

	
BOOL bReDraw = FALSE;
	IPDF_Paragraph* pFindPara = _GetParaByPoint(pPageView, point, 2);
	if (pFindPara && m_curEditInfo.m_pPara && pFindPara != m_curEditInfo.m_pPara) {
		ClearSelection();
		m_curEditInfo.m_pPara = pFindPara;
		bReDraw = TRUE;
	}
	else if(NULL == pFindPara){
		ClearSelection();
		m_curEditInfo.m_pPara = NULL;
		bReDraw = TRUE;
		
	}
	int nSels = pPageView->GetSelectedContentCount();
	if(nSels > 0){
		iAmdEdt_ContentSelectionNode* pNode = GetSelNode(pPageView, point);
		if (!pNode) {
			pPageView->ClearSelectedContent();
			bReDraw = TRUE;	
			m_bSelectAll = FALSE;
		}
	}
	if (bReDraw) {
		pPageView->GetContainView()->InvalidateView();
	}
	return TRUE; 
}
int CAmdEdt_EditParaTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{ 
	BOOL bInSel = FALSE;
	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
	if (nSelObjs > 0) {
		iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
		if (pParam 
			&& pParam->GetPageView() == pPageView
			&&
			(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
				|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

			IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
			if (pSelObj) {
				
				if (pSelObj->GetImageObject()) {
					if (m_pImgObjHandler) {
						if (m_pImgObjHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							
							CPoint pt = point;
							pPageView->GetContainView()->View_ClientToScreen(pt);

							CWnd* pParent = pPageView->GetContainView()->GetWnd();
							CAmdEdt_Menu m(pParent, IDR_MENU_EDIT_IMGE);
							m.SetMinWidth(200);
							
							m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
							
							









							UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
								pt.x, pt.y, pParent);

							if (uCmd > 0) {
								if (uCmd == ID_EIDTIMGE_CUT) {
									DoCut(pPageView);
								}
								else if (uCmd == ID_EIDTIMGE_COPY) {
									DoCopy(pPageView);

								}
								else if (uCmd == ID_EIDTIMGE_DELETE) {
									m_pImgObjHandler->OnDelete(pPageView, pSelObj);
								}
								else if (uCmd == ID_EIDTIMGE_CROPIMAGE) {
									m_pImgObjHandler->OnCrop(pPageView, pSelObj);
								}
								else if (uCmd == ID_EIDTIMGE_REPLACEIMAGE) {
									m_pImgObjHandler->OnReplace(pPageView, pSelObj);
								}
								else if (uCmd == ID_EIDTIMGE_EXPORTIMAGE) {
									m_pImgObjHandler->OnExport(pPageView, pSelObj);
								}
								else if (uCmd == ID_EIDTIMGE_ROTATELEFT) {
									m_pImgObjHandler->OnRotateLeft(pPageView, pSelObj);
								}
								else if (uCmd == ID_EIDTIMGE_ROTATERIGHT) {
									m_pImgObjHandler->OnRotateRight(pPageView, pSelObj);
								}
								else if (uCmd == ID_EIDTIMGE_SENDTOBACK) {
									m_pImgObjHandler->OnSendtoBack(pPageView, pSelObj);
								}
								else if (uCmd == ID_EIDTIMGE_BRINGTOTOP) {
									m_pImgObjHandler->OnBringtoTop(pPageView, pSelObj);
								}
							}


							
							bInSel = TRUE;
						}
					}
				}
				else if (pSelObj->GetPathObject()) {
					if (m_pPathHandler) {
						if (m_pPathHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							
							bInSel = TRUE;
						}
					}
				}

			}
		}
	}
	if (bInSel) {
		return TRUE;
	}
	
	int nSels = pPageView->GetSelectedContentCount();
	if (nSels > 0) {
		iAmdEdt_ContentSelectionNode* pNode = GetSelNode(pPageView, point);
		if (pNode) {
			CPoint pt = point;
			pPageView->GetContainView()->View_ClientToScreen(pt);

			CWnd* pParent = pPageView->GetContainView()->GetWnd();
			CAmdEdt_Menu m(pParent, IDR_MENU_EDIT_MUTISEL);
			m.SetMinWidth(200);
			
			m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
			
			









			if (m_bSelectAll) {
				m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
				m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);
				
			}
			else {
				m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
				m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);

			}
			UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, pParent);

			if (uCmd > 0) {
				if (uCmd == ID_MUTISEL_DELETE) {
					DoDelete(pPageView);
				}
				else if (uCmd == ID_MUTISEL_SELECTALL) {
					SelectAll(pPageView);
				}
				else if (uCmd == ID_MUTISEL_DESELECTALL) {
					DeselectAll(pPageView);
				}
			}
			
		}
		return 1;
		
	}
	
	IPDF_Paragraph* pFindPara = _GetParaByPoint(pPageView, point, 6);
	if (pFindPara && pFindPara != m_curEditInfo.m_pPara) {
		CPoint pt = point;
		pPageView->GetContainView()->View_ClientToScreen(pt);

		CWnd* pParent = pPageView->GetContainView()->GetWnd();
		CAmdEdt_Menu m(pParent, IDR_MENU_EDIT_MUTISEL);
		m.SetMinWidth(200);
		
		m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
		
		









		if (m_bSelectAll) {
			m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
			m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);

		}
		else {
			m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
			m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);

		}
		UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
			pt.x, pt.y, pParent);

		if (uCmd > 0) {
			if (uCmd == ID_MUTISEL_DELETE) {
				DoDelete(pPageView);
			}
			else if (uCmd == ID_MUTISEL_SELECTALL) {
				SelectAll(pPageView);
			}
			else if (uCmd == ID_MUTISEL_DESELECTALL) {
				DeselectAll(pPageView);
			}
		}
		
	}
	else if (pFindPara && pFindPara == m_curEditInfo.m_pPara) {
		CPoint pt = point;
		pPageView->GetContainView()->View_ClientToScreen(pt);

		CWnd* pParent = pPageView->GetContainView()->GetWnd();
		CAmdEdt_Menu m(pParent, IDR_MENU_EDIT_CONTEXT);
		m.SetMinWidth(200);
		
		m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
		
		









		if (m_bSelectAll) {
			m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
			m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);

		}
		else {
			m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
			m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);

		}
	
	
		BOOL bEnable = (m_curEditInfo.m_iCaret != -1 && m_curEditInfo.m_iEndCaret != -1)
			&& (m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret);
		m.EnableMenuItem(ID_EDITCONTEXT_CUT, bEnable ? MF_ENABLED : MF_DISABLED | MF_BYCOMMAND);
		m.EnableMenuItem(ID_EDITCONTEXT_COPY, bEnable ? MF_ENABLED : MF_DISABLED | MF_BYCOMMAND);
		
		
		if (m_bSelectAll) {
			m.EnableMenuItem(ID_EDITCONTEXT_SELECTALL, MF_DISABLED | MF_BYCOMMAND);
			m.EnableMenuItem(ID_EDITCONTEXT_DESELECTALL, MF_ENABLED | MF_BYCOMMAND);
		}
		else {
			m.EnableMenuItem(ID_EDITCONTEXT_SELECTALL, MF_ENABLED | MF_BYCOMMAND);
			m.EnableMenuItem(ID_EDITCONTEXT_DESELECTALL, MF_DISABLED | MF_BYCOMMAND);
		}
		UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
			pt.x, pt.y, pParent);

		if (uCmd > 0) {
			if (uCmd == ID_EDITCONTEXT_SELECTALL) {
				
				int iCount = 0;
				int iCaret = 0;
				while (1) {
					int iNext = m_curEditInfo.m_pPara->GetNextCaret(iCaret, PDF_CARET_RIGHT);
					if (iNext == iCaret) {

						break;
					}
					iCaret = iNext;
					++iCount;
					if (iCount >= 65535) {
						break;
					}
				}
				m_bSelectAll = TRUE;
				m_curEditInfo.m_iCaret = 0;
				m_curEditInfo.m_iEndCaret = iCaret;
				this->DrawSelection_Moving();
				ShowCaret();

			}
			else if (uCmd == ID_EDITCONTEXT_DESELECTALL) {
				
				
				m_bSelectAll = FALSE;
				m_curEditInfo.m_iCaret = m_curEditInfo.m_iEndCaret;
				ShowCaret();
				pPageView->GetContainView()->InvalidateView();
			}
			else if (uCmd == ID_EDITCONTEXT_PASTE) {
				DoPaste(pPageView);
			}
			else if (uCmd == ID_EDITCONTEXT_DELETE) {
				DoDelete(pPageView);
			}
			else if (uCmd == ID_EDITCONTEXT_CUT) {
				DoCut(pPageView);
			}
		}
		
	}
	else if (NULL == pFindPara) {
	CPoint pt = point;
	pPageView->GetContainView()->View_ClientToScreen(pt);

	CWnd* pParent = pPageView->GetContainView()->GetWnd();
	CAmdEdt_Menu m(pParent, IDR_MENU_EDIT_CONTEXT);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	
	









	if (m_bSelectAll) {
		m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
		m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);

	}
	else {
		m.EnableMenuItem(ID_MUTISEL_SELECTALL, MF_GRAYED);
		m.EnableMenuItem(ID_MUTISEL_DESELECTALL, MF_GRAYED);

	}
	
	
	BOOL bEnable = (m_curEditInfo.m_iCaret != -1 && m_curEditInfo.m_iEndCaret != -1)
		&& (m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret);
	m.EnableMenuItem(ID_EDITCONTEXT_CUT, bEnable ? MF_ENABLED : MF_DISABLED | MF_BYCOMMAND);
	m.EnableMenuItem(ID_EDITCONTEXT_COPY, bEnable ? MF_ENABLED : MF_DISABLED | MF_BYCOMMAND);
	
	
	if (m_bSelectAll) {
		m.EnableMenuItem(ID_EDITCONTEXT_SELECTALL, MF_DISABLED | MF_BYCOMMAND);
		m.EnableMenuItem(ID_EDITCONTEXT_DESELECTALL, MF_ENABLED | MF_BYCOMMAND);
	}
	else {
		m.EnableMenuItem(ID_EDITCONTEXT_SELECTALL, MF_ENABLED | MF_BYCOMMAND);
		m.EnableMenuItem(ID_EDITCONTEXT_DESELECTALL, MF_DISABLED | MF_BYCOMMAND);
	}
	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, pParent);

	if (uCmd > 0) {
		if (uCmd == ID_EDITCONTEXT_SELECTALL) {
			SelectAll(pPageView);
		}
		else if (uCmd == ID_EDITCONTEXT_DESELECTALL) {
			DeselectAll(pPageView);
		}
		else if (uCmd == ID_EDITCONTEXT_PASTE) {
			DoPaste(pPageView);
		}
		else if (uCmd == ID_EDITCONTEXT_ADDTEXT) {
			m_curEditInfo.m_pPageView = pPageView;
			PDSDK_FloatPoint ptDoc; ptDoc.x = 0; ptDoc.y = 0;
			pPageView->ViewToPDF(point, ptDoc);

			CString csFont = m_pApp->GetFontMapper()->GetDefualtFontName();
			int iFont = m_pApp->GetFontMapper()->FindFont(csFont);
			if (iFont > 0) {
				m_curEditInfo.m_pCurFont = m_pApp->GetFontMapper()->AddFontToPDF(pPageView->GetDocument()->GetPDDoc(), iFont);
			}
			IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
			m_curEditInfo.m_pPara = pAnalyser->NewParagraphAt(&ptDoc, 20, 12);
			m_curEditInfo.m_bNewAdd = TRUE;
			m_curEditInfo.m_iCaret = 0;
			m_curEditInfo.m_fFontSize = 12.f;
			m_curEditInfo.m_clrText = COLOR_ARGB_MAKE(255, 0, 0, 0);
			m_curEditInfo.m_bItalic = FALSE;
			m_curEditInfo.m_bBold = FALSE;
			m_curEditInfo.m_nScript = 0;
			m_curEditInfo.m_nAlign = 0;
			ShowCaret();
			m_curEditInfo.m_nCurParaState = PARA_STATE_EDITING;

			m_bAddTextModel = FALSE;
			
			pPageView->GetContainView()->InvalidateView();
			pPageView->GetDocument()->SetChanged(TRUE);
			DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
			m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
		}
		else if (uCmd == ID_EDITCONTEXT_ADDIMAGE) {
			CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDIMAGE_FILTER);
			CFileDialog dlg(TRUE, L"jpg", NULL, OFN_ENABLESIZING | OFN_HIDEREADONLY, csFilter);

			if (IDOK == dlg.DoModal())
			{
				CString csFile = dlg.GetPathName();
				if (!csFile.IsEmpty()) {
					pPageView->GetDocument()->ClearSelection();

					PDSDK_FloatPoint pt;
					pPageView->ViewToPDF(point, pt);

					int nPos = csFile.ReverseFind(L'.');
					if (-1 == nPos)
						return FALSE;

					int nWidth = 100;
					int nHeight = 100;
					IPDF_DIBitmap* pThumbBmp = PDSDK_LoadDIBitmap(csFile);
					if (pThumbBmp) {
						nWidth = pThumbBmp->GetWidth();
						nHeight = pThumbBmp->GetHeight();
						pThumbBmp->Release();
					}

					
					int nImgW = nWidth;
					int nImgH = nHeight;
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

					IPDF_PageObject* pImgObj = pPageView->GetPDPage()->AddImage(csFile, pt.x, pt.y - nImgH, nImgW, nImgH, 255);
					if (pImgObj) {
						
						int iObj = -1;
						int nObjs = pPageView->GetPDPage()->CountPageObjects();
						for (int i = nObjs - 1; i >= 0; i--) {
							IPDF_PageObject* p = pPageView->GetPDPage()->GetPageObject(i);
							if (p && p == pImgObj) {
								iObj = i;
								break;
							}
						}
						
						if (0 == pImgObj->GetObjID()) {
							int nID = pPageView->GenerateObjID();
							pImgObj->SetObjID(nID);
						}
						CAmdEdt_PageObjUndo_Create* pUndoItem = new CAmdEdt_PageObjUndo_Create(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pImgObj);
						pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

						
						pPageView->GetDocument()->ClearSelection();
						m_pApp->SetCurTool(TNAME_EDITPARA, TRUE);
						
						

						CAmdEdt_PageObjHandlerParam param(pImgObj, pPageView);
						pPageView->GetDocument()->AddSelection(&param);
						pPageView->GetContainView()->SetViewContentChanged();
						pPageView->GetContainView()->InvalidateView();

						DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
						m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
						pPageView->GetDocument()->SetChanged(TRUE);


					}


				}
			}
		}
	}
		
	}

	
	IPDF_PageObject* pAtObj = NULL;
	nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
		if (pParam &&
			(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
				|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

			IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
			if (pSelObj) {
				if (pSelObj->GetImageObject()) {
					if (m_pImgObjHandler) {
						if (m_pImgObjHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							m_pImgObjHandler->Object_OnLButtonDown(pPageView, pSelObj, nFlags, point);
							pAtObj = pSelObj;
						}
					}
				}
				else if (pSelObj->GetPathObject()) {
					if (m_pPathHandler) {
						if (m_pPathHandler->PtInObjEditRect(pSelObj, pPageView, point)) {
							m_pPathHandler->Object_OnLButtonDown(pPageView, pSelObj, nFlags, point);
							pAtObj = pSelObj;
						}
					}
				}

			}
		}
	}
	if (pAtObj) {


		return TRUE;
	}

	return TRUE;
}
int CAmdEdt_EditParaTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditParaTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) 
{
	CloseFormatPane();
	m_pCurHilightPara = NULL;
	if (!m_rcSelBound.IsRectEmpty()) {
		m_ptLBtnDown.y += zDelta;
		CRect rcOld = m_rcSelBound;
		m_rcSelBound.top += zDelta;
		pPageView->GetContainView()->InvalidateView();
		return TRUE;
	}
	else {
		int nSelObjs = pPageView->GetDocument()->GetSelectionCount();

		
		if (m_bLBtnDown && m_pLbtnDownPageView == pPageView
			&& NULL == m_curEditInfo.m_pPara && nSelObjs == 0) {
			m_ptLBtnDown.y += zDelta;
			CRect rc(m_ptLBtnDown, point);
			rc.NormalizeRect();

			CRect rcInv = rc;
			if (!m_rcSelBound.IsRectEmpty()) {
				rcInv.UnionRect(rc, m_rcSelBound);
			}

			rcInv.InflateRect(10, 10);
			m_rcSelBound = rc;
			pPageView->GetContainView()->InvalidateView();
			
			return 1;

		}
		if (nSelObjs > 0) {
			iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
			if (pParam &&
				(0 == pParam->GetSelectionType().CompareNoCase("ImgObj"))) {
				IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
					if (pSelObj) {
						if (pSelObj->GetImageObject()) {
							if (m_pImgObjHandler) {
								m_pImgObjHandler->Object_OnMouseWheel(pPageView, pSelObj, nFlags, zDelta, point);
							}
						}
					}
			}
		}

	}
	return FALSE;
}





int CAmdEdt_EditParaTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC)
{
	int nPages = pPageView->GetDocument()->GetPageCount();
	
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pView = pPageView->GetDocument()->GetPageView(i);
		if (pView) {
			if (pView->IsVisible()) {
				IPDF_LogicalStructAnalyser* pAnalyser = pView->GetLogicalStructAnalyser();
				if (pAnalyser) {
					int nParas = pAnalyser->GetParagraphCount();
					for (int i = 0; i < nParas; i++) {
						IPDF_Paragraph* pPara = pAnalyser->GetParagraph(i);
						if (pPara) {
							if (pPageView->IsSelectedContent(TYPE_SEL_NODE_PARA, pPara)) {
								_DrawParaBound(pPageView, pPara, TRUE, FALSE, FALSE, hDC);
							}
							else {
							BOOL bEditModel = m_curEditInfo.m_pPara == pPara;
								_DrawParaBound(pView, pPara, bEditModel, FALSE, FALSE, hDC);
							}
							
						}
					}
				}
			}
		}
	}

	
	int nSels = pPageView->GetSelectedContentCount();
	if (nSels > 0) {
		for (int i = 0; i < nSels; i++) {
			iAmdEdt_ContentSelectionNode* pNode = pPageView->GetSelectedContent(i);
			if (pNode) {
				CRect rcNode;
				int nType = pNode->GetDataType();
				if (nType == TYPE_SEL_NODE_PARA) {
					IPDF_Paragraph* pPara = (IPDF_Paragraph*)pNode->GetData();
					if (pPara) {
					

					}
				}
				else if (nType == TYPE_SEL_NODE_PATHOBJ || nType == TYPE_SEL_NODE_IMGOBJ) {
					IPDF_PageObject* pObj = (IPDF_PageObject*)pNode->GetData();
					if (pObj) {
						PDSDK_FloatRect rcBBox;
						pObj->GetBBox(&rcBBox);
						CRect rcWin;
						pPageView->PDFToView(rcBBox, rcWin);
						_DrawParaBound(rcWin, TRUE, FALSE, FALSE, hDC);
						
					}
				}


			}
		}

		
	}
	
	

	
	if (!m_rcSelBound.IsRectEmpty() && m_bLBtnDown) {
		PDSDK_PATHPOINT pts[5] = {
				{m_rcSelBound.left, m_rcSelBound.top, PDSDK_PT_MOVETO},
			{m_rcSelBound.right, m_rcSelBound.top, PDSDK_PT_LINETO},
			{m_rcSelBound.right, m_rcSelBound.bottom, PDSDK_PT_LINETO},
			{m_rcSelBound.left, m_rcSelBound.bottom, PDSDK_PT_LINETO},
			{m_rcSelBound.left, m_rcSelBound.top, PDSDK_PT_LINETO} };

		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(hDC);
		pWinDC->DrawPath(pts, 5, 2, COLOR_ARGB_MAKE(120, 0, 255, 255), COLOR_ARGB_MAKE(90, 0, 0, 255), PDSDK_FILL_ALTERNATE);
		pWinDC->Release();
		return 1;
	}

	
	if (m_bMovingMulti) {
		int nSels = pPageView->GetSelectedContentCount();
		if (nSels > 0) {
			DrawMultiMovingState(pPageView, hDC);
			return 1;
		}

	}


	
	if (m_curEditInfo.m_pPara && m_curEditInfo.m_pPageView && m_curEditInfo.m_pPageView->IsVisible()) {
		if (m_curEditInfo.m_nCurParaState == PARA_STATE_MOVING) {
			CDC dc;
			dc.Attach(hDC);
			CRect rcPage;
			pPageView->GetVisibleRect(rcPage);
			CRect rect = m_curEditInfo.m_rcLastMoving;
			rect.InflateRect(6, 6);
			_DrawParaMovingLines(&dc, RGB(0, 0, 255), FALSE, rect, rcPage);
			dc.Detach();
		}
		else if(m_curEditInfo.m_nCurParaState == PARA_STATE_DRAGING){
			PDSDK_FloatBox box;
			box.left_bottom_x = m_curEditInfo.m_rcLastMoving.left;
			box.left_bottom_y = m_curEditInfo.m_rcLastMoving.bottom;
			box.right_bottom_x = m_curEditInfo.m_rcLastMoving.right;
			box.right_bottom_y = m_curEditInfo.m_rcLastMoving.bottom;
			box.right_top_x = m_curEditInfo.m_rcLastMoving.right;
			box.right_top_y = m_curEditInfo.m_rcLastMoving.top;
			box.left_top_x = m_curEditInfo.m_rcLastMoving.left;
			box.left_top_y = m_curEditInfo.m_rcLastMoving.top;
			_DrawParaBound(box, TRUE, FALSE, FALSE, hDC);
		}
		else if (m_curEditInfo.m_nCurParaState == PARA_STATE_EDITING) {
			_DrawParaBound(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, TRUE, FALSE, FALSE, hDC);
		}
		
	}

	
	
	CDC dc;
	dc.Attach(hDC);
	DrawSelection(&dc);
	
	

	
	IPDF_PageObject* pPageObj = pPageView->GetCurMouseOveringObj();
	if (pPageObj) {
		if (pPageObj->GetImageObject()) {
			if (m_pImgObjHandler) {
				m_pImgObjHandler->Object_OnDraw(pPageObj, pPageView, &dc);
			}
		}
		else if (pPageObj->GetPathObject()) {
			if (m_pPathHandler) {
				m_pPathHandler->Object_OnDraw(pPageObj, pPageView, &dc);
			}
		}
	}

	int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
	if (nSelObjs > 0) {
		iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
		if (pParam && pParam->GetPageView() == pPageView) {
			if (0 == pParam->GetSelectionType().CompareNoCase("ImgObj")) {
				pPageObj = (IPDF_PageObject *)pParam->GetPrivate();
				if (m_pImgObjHandler) {
					m_pImgObjHandler->Object_OnDraw(pPageObj, pPageView, &dc);
				}
			}
			else if (0 == pParam->GetSelectionType().CompareNoCase("PathObj")) {
				pPageObj = (IPDF_PageObject *)pParam->GetPrivate();
				if (m_pPathHandler) {
					m_pPathHandler->Object_OnDraw(pPageObj, pPageView, &dc);
				}
			}
		}
	}
	
	dc.Detach();
	return 1;
}
void CAmdEdt_EditParaTool::DrawMultiMovingState(iAmdEdt_PageView* pPageView, HDC hDC) {
	CRect rcNavBox;
	CDC dc;
	dc.Attach(hDC);
	int nSels = pPageView->GetSelectedContentCount();
	for(int i=0; i<nSels; i++){
		iAmdEdt_ContentSelectionNode* pNode = pPageView->GetSelectedContent(i);
		if (pNode) {
			CRect rcNode;
			int nType = pNode->GetDataType();
			if (nType == TYPE_SEL_NODE_PARA) {
				IPDF_Paragraph* pPara = (IPDF_Paragraph*)pNode->GetData();
				if (pPara) {
					

					PDSDK_FloatBox box;
					pPara->GetBBox(&box);
					if (pPara->IsRotate()) {

					}
					else {
						PDSDK_FloatRect rc(box.left_bottom_x, box.left_bottom_y, box.right_top_x, box.right_top_y);
						pPageView->PDFToView(rc, rcNode);
						

					}
				}
			}
			else if (nType == TYPE_SEL_NODE_PATHOBJ || nType == TYPE_SEL_NODE_IMGOBJ) {
				IPDF_PageObject* pObj = (IPDF_PageObject*)pNode->GetData();
				if (pObj) {
					PDSDK_FloatRect rc;
					pObj->GetBBox(&rc);
					pPageView->PDFToView(rc, rcNode);

					
					if (pObj->GetImageObject()) {
						if (m_pImgObjHandler) {
						
						}
					}
					else if (pObj->GetPathObject()) {
						if (m_pPathHandler) {
						
						}
					}
					
				}
			}


			if (!rcNode.IsRectEmpty()) {
				if (rcNavBox.IsRectEmpty()) {
					rcNavBox = rcNode;
				}
				else {
					rcNavBox.UnionRect(rcNavBox, rcNode);
				}
			}

			
		}
	}

	
	if (!rcNavBox.IsRectEmpty()) {
		int xOffset = m_ptCurMouse.x - m_ptLBtnDown.x;
		int yOffset = m_ptCurMouse.y - m_ptLBtnDown.y;
		rcNavBox.OffsetRect(xOffset, yOffset);
		CRect rcPage;
		pPageView->GetVisibleRect(rcPage);
		_DrawParaMovingLines(&dc, RGB(0, 0, 255), FALSE, rcNavBox, rcPage);

	}
	dc.Detach();
}

int CAmdEdt_EditParaTool::OnKeyDown(UINT nKeyCode, UINT nFlags) 
{ 



	if (nKeyCode != VK_CONTROL && nKeyCode != VK_INSERT) {
		CloseFormatPane();
	}
	

	iAmdEdt_Document* pCurDoc = m_pApp->GetCurDoc();
	if (pCurDoc) {
		iAmdEdt_PageView* pPageView = pCurDoc->GetCurPageView();
		if (pPageView && pPageView->GetSelectedContentCount() > 0) {
			if (VK_DELETE == nKeyCode) {
				DoDelete(pPageView);
				return TRUE;
			}
		}
		else {
			if (VK_DELETE == nKeyCode) {
				if ((m_curEditInfo.m_pPara && m_curEditInfo.m_iCaret == -1 && m_curEditInfo.m_iEndCaret == -1)
					||(m_curEditInfo.m_pPara && m_curEditInfo.m_bNewAdd && (m_curEditInfo.m_iCaret == 0 || m_curEditInfo.m_iCaret == -1) && m_curEditInfo.m_iEndCaret == -1)
					) {
					DoDelete(pPageView);
					return TRUE;
				}
				
			}
			else if (VK_HOME == nKeyCode) {
				if (m_curEditInfo.m_pPara && m_curEditInfo.m_iCaret >= 0
					&& (m_curEditInfo.m_iEndCaret == m_curEditInfo.m_iCaret
						|| (m_curEditInfo.m_iEndCaret >= 0 && m_curEditInfo.m_iCaret == -1))) {
					m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetLineHeaderCaret(m_curEditInfo.m_iCaret);
					m_curEditInfo.m_iEndCaret = m_curEditInfo.m_iCaret;
					ShowCaret();
					return TRUE;
				}
			}
			else if (VK_END == nKeyCode) {
				if (m_curEditInfo.m_pPara && m_curEditInfo.m_iCaret >= 0
					&& (m_curEditInfo.m_iEndCaret == m_curEditInfo.m_iCaret  
						|| (m_curEditInfo.m_iEndCaret >=0 && m_curEditInfo.m_iCaret == -1))) {
					m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetLineTailCaret(m_curEditInfo.m_iCaret);
					m_curEditInfo.m_iEndCaret = m_curEditInfo.m_iCaret;
					ShowCaret();
					return TRUE;
				}
			}
		}
	}

	if (pCurDoc) {
		iAmdEdt_PageView* pPageView = pCurDoc->GetCurPageView();
		if (pPageView) {
			int nSels = pPageView->GetSelectedContentCount();
			if (nSels > 0) {
				if (VK_UP == nKeyCode
					|| VK_DOWN == nKeyCode
					|| VK_LEFT == nKeyCode
					|| VK_RIGHT == nKeyCode) {
					float dx = 0.f;
					float dy = 0.f;
					if (VK_UP == nKeyCode) {
						dy = 1.f;
					}
					else if (VK_DOWN == nKeyCode) {
						dy = -1.f;
					}
					else if (VK_LEFT == nKeyCode) {
						dx = -1.f;
					}
					else if (VK_RIGHT == nKeyCode) {
						dx = 1.f;
					}
					pPageView->GetDocument()->GetUndo()->BeginGroup(L"MoveMulti");
					IPDF_Matrix* pCTM = PDSDK_NewMatrix();
					pPageView->GetCTM(pCTM);
					for (int i = 0; i < nSels; i++) {
						CAmdEdt_SelectionNode* pNode = (CAmdEdt_SelectionNode*)pPageView->GetSelectedContent(i);
						if (pNode) {
							if (pNode->GetDataType() == TYPE_SEL_NODE_PARA) {
								IPDF_Paragraph* pPara = (IPDF_Paragraph*)pNode->GetData();
								if (pPara) {
									CRgn oldRgn;
									_GetParaRgn(pPara, pCTM, 12, oldRgn);
									CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pPageView->GetDocument(),
										pPageView->GetPageViewIndex());
									IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_OFFSETPARA);

									pPara->Offset(dx, dy, pItem);
									if (pPageView->GetDocument()) {
										pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);
									}

									iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();
									if (pContainView) {
										CRgn newRgn;
										_GetParaRgn(pPara, pCTM, 12, newRgn);
										pContainView->SetViewContentChanged();
										pContainView->InvalidateViewRgn(&oldRgn);
										pContainView->InvalidateViewRgn(&newRgn);
										newRgn.DeleteObject();
									}
									oldRgn.DeleteObject();
									ShowCaret();
								}
							}
							
						}
					}
					DWORD dwFlag = pPageView->GetModifyFlags();
					pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
					iAmdEdt_Document* pDoc = pPageView->GetDocument();
					pDoc->SetChanged(TRUE);
					pCTM->Release();
					pPageView->GetDocument()->GetUndo()->EndGroup();
				}
				return 1;
			}
		}
	}
	
	
	if (NULL != m_curEditInfo.m_pPara && m_curEditInfo.m_nCurParaState == PARA_STATE_EDITING) {
		
		
		IPDF_Matrix* pCTM = PDSDK_NewMatrix();
		m_curEditInfo.m_pPageView->GetCTM(pCTM);
		CRgn oldRgn;
		_GetParaRgn(m_curEditInfo.m_pPara, pCTM, 12, oldRgn);
		if (VK_DELETE == nKeyCode) {
			if (m_curEditInfo.m_iCaret > -1) {
				iAmdEdt_Document* pDoc = m_curEditInfo.m_pPageView->GetDocument();
				CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pDoc, m_curEditInfo.m_pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_DELETETEXT);

				int iEnd = m_curEditInfo.m_iEndCaret > -1 ? m_curEditInfo.m_iEndCaret : m_curEditInfo.m_iCaret;
				int n = m_curEditInfo.m_pPara->DeleteText(m_curEditInfo.m_iCaret, iEnd, pItem);
				if (n > 0) {
					pDoc->GetUndo()->AddItem(pParaUndo);
				}
				else {
					delete pParaUndo;
				}
				
				if (n > 0) {
					m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
					m_curEditInfo.m_iEndCaret = m_curEditInfo.m_iCaret;
					m_curEditInfo.m_iLastCaret = m_curEditInfo.m_iCaret;
					iAmdEdt_PageContainView* pContainView = m_curEditInfo.m_pPageView->GetContainView();
					if (pContainView) {
						CRgn newRgn;
						_GetParaRgn(m_curEditInfo.m_pPara, pCTM, 12, newRgn);
						pContainView->SetViewContentChanged();
						pContainView->InvalidateViewRgn(&oldRgn);
						pContainView->InvalidateViewRgn(&newRgn);
						newRgn.DeleteObject();
					}
					
					DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
					m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ); 
					m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);
				}
				ShowCaret();
			}
			oldRgn.DeleteObject();
			pCTM->Release();
			return 1;
		}
		else if (VK_BACK == nKeyCode) {
			if (m_curEditInfo.m_iCaret > -1) {
				iAmdEdt_Document* pDoc = m_curEditInfo.m_pPageView->GetDocument();
				CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pDoc, m_curEditInfo.m_pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_DELETETEXT);

				if (m_curEditInfo.m_iEndCaret > -1 && m_curEditInfo.m_iEndCaret != m_curEditInfo.m_iCaret) {
					if (m_curEditInfo.m_iEndCaret < m_curEditInfo.m_iCaret) {
						int temp = m_curEditInfo.m_iCaret;
						m_curEditInfo.m_iCaret = m_curEditInfo.m_iEndCaret;
						m_curEditInfo.m_iEndCaret = temp;
					}
					m_curEditInfo.m_pPara->DeleteText(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret, pItem);
				}
				else {
					m_curEditInfo.m_pPara->BackSpaceAt(m_curEditInfo.m_iCaret, pItem);
				}
				pDoc->GetUndo()->AddItem(pParaUndo);

				m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
				m_curEditInfo.m_iEndCaret = m_curEditInfo.m_iCaret;
				m_curEditInfo.m_iLastCaret = m_curEditInfo.m_iCaret;
				iAmdEdt_PageContainView* pContainView = m_curEditInfo.m_pPageView->GetContainView();
				if (pContainView) {
					CRgn newRgn;
					_GetParaRgn(m_curEditInfo.m_pPara, pCTM, 12, newRgn);
					pContainView->SetViewContentChanged();
					pContainView->InvalidateViewRgn(&oldRgn);
					pContainView->InvalidateViewRgn(&newRgn);
					newRgn.DeleteObject();

				}
				ShowCaret();

				DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
				m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
				pDoc->SetChanged(TRUE);
			}
			pCTM->Release();
			oldRgn.DeleteObject();
			return 1;
		}
		else if (VK_RETURN == nKeyCode) {
			if(m_curEditInfo.m_iCaret > -1) {

				iAmdEdt_Document* pDoc = m_curEditInfo.m_pPageView->GetDocument();
				CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pDoc, m_curEditInfo.m_pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_INSERTTEXT);
				pDoc->GetUndo()->AddItem(pParaUndo);
				m_curEditInfo.m_pPara->InsertReturn(m_curEditInfo.m_iCaret, pItem);

				DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
				m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
				pDoc->SetChanged(TRUE);

				m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
				m_curEditInfo.m_iEndCaret = -1;
				iAmdEdt_PageContainView* pContainView = m_curEditInfo.m_pPageView->GetContainView();
				if (pContainView) {
					CRgn newRgn;
					_GetParaRgn(m_curEditInfo.m_pPara, pCTM, 12, newRgn);
					pContainView->SetViewContentChanged();
					pContainView->InvalidateViewRgn(&oldRgn);
					pContainView->InvalidateViewRgn(&newRgn);
					newRgn.DeleteObject();

				}
				ShowCaret();
			}
			return 1;
		}
		else if (VK_UP == nKeyCode
			|| VK_DOWN == nKeyCode
			|| VK_LEFT == nKeyCode
			|| VK_RIGHT == nKeyCode) {
			if (m_curEditInfo.m_iCaret < 0) {
				if (VK_UP == nKeyCode) {
					OffsetPara(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, 0, 1.f);
					
				}
				else if (VK_DOWN == nKeyCode) {
					
					OffsetPara(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, 0, -1.f);
				}
				else if (VK_LEFT == nKeyCode) {
					
					OffsetPara(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, -1.f, 0);
				}
				else if (VK_RIGHT == nKeyCode) {
					
					OffsetPara(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, 1.f, 0);
				}

				iAmdEdt_PageContainView* pContainView = m_curEditInfo.m_pPageView->GetContainView();
				if (pContainView) {
					CRgn newRgn;
					_GetParaRgn(m_curEditInfo.m_pPara, pCTM, 12, newRgn);
					pContainView->SetViewContentChanged();
					pContainView->InvalidateViewRgn(&oldRgn);
					pContainView->InvalidateViewRgn(&newRgn);
					newRgn.DeleteObject();
				}
				ShowCaret();

				DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
				m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
				iAmdEdt_Document* pDoc = m_curEditInfo.m_pPageView->GetDocument();
				pDoc->SetChanged(TRUE);
			}
			else {
				
				CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

				int iCur = m_curEditInfo.m_iCaret;
				if (iCur < m_curEditInfo.m_iEndCaret) {
					iCur = m_curEditInfo.m_iEndCaret;
				}
				int iCaret = -1;
				if (m_curEditInfo.m_iCaret >= 0 && m_curEditInfo.m_iEndCaret >= 0
					&& m_curEditInfo.m_iEndCaret != m_curEditInfo.m_iCaret) {
					iCaret = m_curEditInfo.m_iCaret;
					if (iCaret > m_curEditInfo.m_iEndCaret) {
						iCaret = m_curEditInfo.m_iEndCaret;
					}

					
					
					_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcOldBox, PARA_STATE_EDITING, TRUE);
				}
				else if (m_curEditInfo.m_iCaret >= 0) {
					if (VK_UP == nKeyCode) {
						iCaret = m_curEditInfo.m_pPara->GetNextCaret(iCur, PDF_CARET_UP);
					}
					else if (VK_DOWN == nKeyCode) {
						iCaret = m_curEditInfo.m_pPara->GetNextCaret(iCur, PDF_CARET_DOWN);
					}
					else if (VK_LEFT == nKeyCode) {
						iCaret = m_curEditInfo.m_pPara->GetNextCaret(iCur, PDF_CARET_LEFT);
					}
					else if (VK_RIGHT == nKeyCode) {
						iCaret = m_curEditInfo.m_pPara->GetNextCaret(iCur, PDF_CARET_RIGHT);
					}
				}

				if (iCaret > -1) {
					m_curEditInfo.m_iEndCaret = iCaret;
					m_curEditInfo.m_iCaret = iCaret;
					ShowCaret();
				}
			}
		}
		
		pCTM->Release();
		oldRgn.DeleteObject();
	}
	else {
		iAmdEdt_Document* pCurDoc = m_pApp->GetCurDoc();
		if (pCurDoc) {
			iAmdEdt_PageView* pPageView = pCurDoc->GetCurPageView();
			int nSels = pCurDoc->GetSelectionCount();
			if (nSels > 0) {
				iAmdEdt_HandlerParam* pParam = pCurDoc->GetSelection(0);
				if (pParam &&
					(0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
						|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj"))) {

					IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
					if (pSelObj) {
						if (pSelObj->GetImageObject()) {
							if (m_pImgObjHandler) {
								m_pImgObjHandler->Object_OnKeyDown(pPageView, pParam, nKeyCode, nFlags);
							}
						}
						else if (pSelObj->GetPathObject()) {
							if (m_pPathHandler) {
								m_pPathHandler->Object_OnKeyDown(pPageView, pParam, nKeyCode, nFlags);
							}
						}

					}
				}
			}
		}
	}
	return 1; 
}
int CAmdEdt_EditParaTool::OnKeyUp(UINT nKeyCode, UINT nFlags) { return FALSE; }

static int CALLBACK FontEnumProc(
	const LOGFONTW *plf,
	const TEXTMETRICW *lpntme,
	DWORD FontType,
	LPARAM lParam
)
{
	LOGFONTW* pFont = new LOGFONTW;
	memcpy(pFont, plf, sizeof(LOGFONTW));
	CPtrArray* pMapper = (CPtrArray*)lParam;
	pMapper->Add(pFont);
	return 1;
}

static int _EnumFontsWithCharset(int charset, CPtrArray& arrLogFonts)
{
	CWindowDC dc(NULL);
	LOGFONTW lf;
	memset(&lf, 0, sizeof(LOGFONTW));
	lf.lfCharSet = charset;
	lf.lfFaceName[0] = 0;
	lf.lfPitchAndFamily = 0;
	return EnumFontFamiliesExW(dc.GetSafeHdc(), &lf, (FONTENUMPROCW)FontEnumProc, (LPARAM)&arrLogFonts, 0);
	
}
static void _FreeLogFonts(CPtrArray& arrLogFonts)
{
	int n = arrLogFonts.GetSize();
	for (int i = 0; i < n; i++) {
		LOGFONTW* pLogFont = (LOGFONTW*)arrLogFonts.GetAt(i);
		if (pLogFont) {
			delete pLogFont;
		}
	}
	arrLogFonts.RemoveAll();
}

IPDF_Font* CAmdEdt_EditParaTool::GetFont(UINT nChar, BOOL bUpdateFormatPane)
{
	if (!m_curEditInfo.m_pPageView || !m_curEditInfo.m_pPara || m_curEditInfo.m_iCaret < 0) {
		return NULL;
	}
	IPDF_Document* pPDDoc = m_curEditInfo.m_pPageView->GetDocument()->GetPDDoc();
	if (NULL == pPDDoc) {
		return NULL;
	}
	
	




	

	
	
	
	

	IPDF_Font* pCurFont = NULL;
	iAmdEdt_FontMapper* pFontMapper = m_pApp->GetFontMapper();

	int charset = AmdEdt_CharsetFromUnicode(nChar);
	if (-1 == m_curEditInfo.m_iSelFont) {
		
		if (NULL == pCurFont) {
			if (m_curEditInfo.m_iCaret >= 0) {
				pCurFont = m_curEditInfo.m_pPara->GetFont(m_curEditInfo.m_iCaret);

			}
		}
	BOOL bUseSysDef = FALSE;
		if (pCurFont) {
			if (pCurFont->IsCharExist(nChar)) {
				return pCurFont;
			}
			else {
				if (pCurFont->IsEmbbedded()) {
					int iFont = pFontMapper->FindFont(pCurFont, charset, pCurFont->IsVertical(),
						pCurFont->IsItalic(), pCurFont->IsBold(), FALSE, TRUE);
					if (iFont >= 0) {
						LOGFONTW* pLogFont = pFontMapper->GetFontInfo(iFont);
						if (pLogFont) {
							
							CPtrArray arr;
							_EnumFontsWithCharset(charset, arr);
							int nFits = arr.GetSize();
							if (nFits > 0) {
								int iToUse = -1;
								LOGFONTW logFont;
								for (int i = 0; i < nFits; i++) {
									LOGFONTW* pFont = (LOGFONTW*)arr.GetAt(i);
									if (pFont) {
										CString csFamily1(pFont->lfFaceName);
										if (0 == csFamily1.CompareNoCase(pLogFont->lfFaceName)) {
											iToUse = i;
										}
									}
								}
								if (iToUse == -1) {
									CString csDef = pFontMapper->GetDefualtFontName(charset);
									iFont = pFontMapper->FindFont(csDef);
									pLogFont = pFontMapper->GetFontInfo(iFont);
								}
								_FreeLogFonts(arr);
							}
							

							long weight = pLogFont->lfWeight;
							BYTE italic = pLogFont->lfItalic;
							
							pLogFont->lfWeight = pCurFont->IsBold() ? FW_BOLD : FW_NORMAL;
							pLogFont->lfItalic = pCurFont->IsItalic() ? 1 : 0;

							int old_charst = charset;
							pLogFont->lfCharSet = charset;
							pCurFont = pFontMapper->AddFontToPDF(pPDDoc, iFont);
							pLogFont->lfCharSet = old_charst;

							pLogFont->lfWeight = weight;
							pLogFont->lfItalic = italic;
						}
						if (pCurFont && pCurFont->IsCharExist(nChar)) {
							
							if (bUpdateFormatPane) {
								m_curEditInfo.m_pPageView->GetContainView()->SetTextFormat(pCurFont, m_curEditInfo.m_fFontSize,
									m_curEditInfo.m_nAlign, m_curEditInfo.m_bItalic, m_curEditInfo.m_bBold,
									m_curEditInfo.m_bUnderline, m_curEditInfo.m_bStrikeout, m_curEditInfo.m_nScript, m_curEditInfo.m_clrText,
									m_curEditInfo.m_fCharSpace, m_curEditInfo.m_fWordSpace, m_curEditInfo.m_fLineSpace);
							}
								
							return pCurFont;
						}
					}
				}
				else {
					

					bUseSysDef = TRUE;
					CPtrArray arr;
					_EnumFontsWithCharset(charset, arr);
					int nFits = arr.GetSize();
					if (nFits > 0) {
						int iToUse = 0;
						CString csDefFont = pFontMapper->GetDefualtFontName(charset);
						int iFindFont = pFontMapper->FindFont(csDefFont);
						if (iFindFont >= 0) {
							LOGFONTW* p = pFontMapper->GetFontInfo(iFindFont);
							csDefFont = p->lfFaceName;
						}
						LOGFONTW logFont;
					
					
					
						for (int i = 0; i < nFits; i++) {
							LOGFONTW* pFont = (LOGFONTW*)arr.GetAt(i);
							if (pFont) {
								CString csFamily1(pFont->lfFaceName);
								if (0 == csFamily1.CompareNoCase(csDefFont)) {
									iToUse = i;
								}
							}
						}
						if (iToUse > -1) {
							LOGFONTW* pFont = (LOGFONTW*)arr.GetAt(iToUse);
							if (pFont) {
								pCurFont = pPDDoc->AddWinFont(pFont, 0, TRUE);
								bUseSysDef = FALSE;
							}
						}
						_FreeLogFonts(arr);
					}
					
				}
			}	
		}
		else {
			CPtrArray arr;
			_EnumFontsWithCharset(charset, arr);
			int nFits = arr.GetSize();
			if (nFits > 0) {
				int iToUse = 0;
				CString csDefFont = pFontMapper->GetDefualtFontName(charset);
				int iFindFont = pFontMapper->FindFont(csDefFont);
				if (iFindFont >= 0) {
					LOGFONTW* p = pFontMapper->GetFontInfo(iFindFont);
					csDefFont = p->lfFaceName;
				}
				
				
				
				
				
				for (int i = 0; i < nFits; i++) {
					LOGFONTW* pFont = (LOGFONTW*)arr.GetAt(i);
					if (pFont) {
						CString csFamily1(pFont->lfFaceName);
						if (0 == csFamily1.CompareNoCase(csDefFont)) {
							iToUse = i;
						}
					}
				}
				if (iToUse > -1) {
					LOGFONTW* pFont = (LOGFONTW*)arr.GetAt(iToUse);
					if (pFont) {
						pCurFont = pPDDoc->AddWinFont(pFont, 0, TRUE);
						bUseSysDef = FALSE;
					}
				}
				_FreeLogFonts(arr);
			}
		}
		if (bUseSysDef) {
			LOGFONTW logFont;
			HFONT hFont = (HFONT)::GetStockObject(DEFAULT_GUI_FONT);
			GetObjectW(hFont, sizeof(logFont), &logFont);
			pCurFont = pPDDoc->AddWinFont(&logFont, 0, TRUE);
		}

		if (pCurFont && pCurFont->IsCharExist(nChar)) {
			
			






			
			if (bUpdateFormatPane) {
				m_curEditInfo.m_pPageView->GetContainView()->SetTextFormat(pCurFont, m_curEditInfo.m_fFontSize,
					m_curEditInfo.m_nAlign, m_curEditInfo.m_bItalic, m_curEditInfo.m_bBold,
					m_curEditInfo.m_bUnderline, m_curEditInfo.m_bStrikeout, m_curEditInfo.m_nScript, m_curEditInfo.m_clrText,
					m_curEditInfo.m_fCharSpace, m_curEditInfo.m_fWordSpace, m_curEditInfo.m_fLineSpace);

			}

			return pCurFont;
		}
		
	}
	else {
	
	if (m_curEditInfo.m_iSelFont == m_curEditInfo.m_iLastSelFont
		&& m_curEditInfo.m_pCurFont && m_curEditInfo.m_pCurFont->IsCharExist(nChar)) {
		return m_curEditInfo.m_pCurFont;
		}
		int iFont = m_curEditInfo.m_iSelFont;
		LOGFONTW* pLogFont = pFontMapper->GetFontInfo(iFont);
		if (charset == pLogFont->lfCharSet) {
			pCurFont = pFontMapper->AddFontToPDF(pPDDoc, iFont);
		}
		else {
			CPtrArray arr;
			_EnumFontsWithCharset(charset, arr);
			int nFits = arr.GetSize();
			if (nFits > 0) {
				int iToUse = 0;
				CString csDefFont = pFontMapper->GetDefualtFontName(charset);
				int iFindFont = pFontMapper->FindFont(csDefFont);
				if (iFindFont >= 0) {
					LOGFONTW* p = pFontMapper->GetFontInfo(iFindFont);
					csDefFont = p->lfFaceName;
				}

				
				
				
				
				for (int i = 0; i < nFits; i++) {
					LOGFONTW* pFont = (LOGFONTW*)arr.GetAt(i);
					if (pFont) {
						CString csFamily1(pFont->lfFaceName);
						if (0 == csFamily1.CompareNoCase(csDefFont)) {
							iToUse = i;
						}
					}
				}
				if (iToUse > -1) {
					LOGFONTW* pFont = (LOGFONTW*)arr.GetAt(iToUse);
					if (pFont) {
						pCurFont = pPDDoc->AddWinFont(pFont, 0, TRUE);
					}
				}
			}
			_FreeLogFonts(arr);
		}


		if (pCurFont && pCurFont->IsCharExist(nChar)) {
			m_curEditInfo.m_iLastSelFont = m_curEditInfo.m_iSelFont;
			
			






			
			if (bUpdateFormatPane) {
				m_curEditInfo.m_pPageView->GetContainView()->SetTextFormat(pCurFont, m_curEditInfo.m_fFontSize,
					m_curEditInfo.m_nAlign, m_curEditInfo.m_bItalic, m_curEditInfo.m_bBold,
					m_curEditInfo.m_bUnderline, m_curEditInfo.m_bStrikeout, m_curEditInfo.m_nScript, m_curEditInfo.m_clrText,
					m_curEditInfo.m_fCharSpace, m_curEditInfo.m_fWordSpace, m_curEditInfo.m_fLineSpace);

				iAmdEdt_FontMapper* pFontMapper = m_pApp->GetFontMapper();
				if (pFontMapper) {
					int iFont = pFontMapper->FindFont(pCurFont, -1, 0, m_curEditInfo.m_bItalic, m_curEditInfo.m_bBold, FALSE, FALSE);
					m_curEditInfo.m_iLastSelFont = iFont;
				}

			}

			return pCurFont;
		}

		
	}

	if (NULL == pCurFont) {
		LOGFONTW logFont;
		HFONT hFont = (HFONT)::GetStockObject(DEFAULT_GUI_FONT);
		GetObjectW(hFont, sizeof(logFont), &logFont);
		pCurFont = pPDDoc->AddWinFont(&logFont, 0, TRUE);
		if (pCurFont && pCurFont->IsCharExist(nChar)) {
			
			






			
			if (bUpdateFormatPane) {
				m_curEditInfo.m_pPageView->GetContainView()->SetTextFormat(pCurFont, m_curEditInfo.m_fFontSize,
					m_curEditInfo.m_nAlign, m_curEditInfo.m_bItalic, m_curEditInfo.m_bBold,
					m_curEditInfo.m_bUnderline, m_curEditInfo.m_bStrikeout, m_curEditInfo.m_nScript, m_curEditInfo.m_clrText,
					m_curEditInfo.m_fCharSpace, m_curEditInfo.m_fWordSpace, m_curEditInfo.m_fLineSpace);

				iAmdEdt_FontMapper* pFontMapper = m_pApp->GetFontMapper();
				if (pFontMapper) {
					int iFont = pFontMapper->FindFont(pCurFont, -1, 0, m_curEditInfo.m_bItalic, m_curEditInfo.m_bBold, FALSE, FALSE);
					m_curEditInfo.m_iLastSelFont = iFont;
				}

			}
			
			return pCurFont;
		}
	}
	return pCurFont;
}
int CAmdEdt_EditParaTool::OnChar(UINT nChar, UINT nFlags) {
	
	if (!m_curEditInfo.m_pPageView || !m_curEditInfo.m_pPara 
		|| m_curEditInfo.m_nCurParaState != PARA_STATE_EDITING
		|| m_curEditInfo.m_iCaret < 0) {
		return FALSE;
	}
	if (nChar == VK_BACK || nChar == VK_RETURN) {
		CloseFormatPane();
		return FALSE;
	}

	
	IPDF_Font* pFont = GetFont(nChar);
	if (NULL == pFont) {
		return FALSE;
	}
	
	int nBoldItalic = 0;
	if (m_curEditInfo.m_bBold) {
		nBoldItalic |= 1;
	}
	if (m_curEditInfo.m_bItalic) {
		nBoldItalic |= 2;
	}

	int nUnderlineStrikeout = 0;
	if (m_curEditInfo.m_bUnderline) {
		nUnderlineStrikeout |= 1;
	}
	if (m_curEditInfo.m_bStrikeout) {
		nUnderlineStrikeout |= 2;
	}
	
	CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

	
	CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
		m_curEditInfo.m_pPageView->GetPageViewIndex());
	IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_INSERTTEXT);

	
	wchar_t szText[2];
	memset(szText, 0, sizeof(szText));
	szText[0] = nChar;
	int nRet = m_curEditInfo.m_pPara->InsertText(m_curEditInfo.m_iCaret, pFont, 
		m_curEditInfo.m_fFontSize, m_curEditInfo.m_clrText, szText, 
		nBoldItalic, nUnderlineStrikeout, m_curEditInfo.m_nScript, pItem);

	m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);

	
	m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
	m_curEditInfo.m_iEndCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
	m_curEditInfo.m_pCurFont = m_curEditInfo.m_pPara->GetFont(m_curEditInfo.m_iCaret);
	if (nRet) {
		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
		iAmdEdt_Document* pDoc = m_curEditInfo.m_pPageView->GetDocument();
		pDoc->SetChanged(TRUE);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();
		rcOldBox.InflateRect(10, 10);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcOldBox, PARA_STATE_EDITING, TRUE);
	}




	return TRUE;
}

int CAmdEdt_EditParaTool::IsProcessing() 
{ 
	return FALSE; 
}
static void _SetClipBoardText(const CString& csText)
{
BOOL bOpened = ::OpenClipboard(NULL);
	if (!bOpened) {
		return;
	}
	::EmptyClipboard();
	
	if (!csText.IsEmpty())
	{
		DWORD dwBytes = csText.GetLength() * 2 + 32;
		HGLOBAL hMem;
		hMem = ::GlobalAlloc(0, dwBytes);
		wchar_t* pMem = (wchar_t*)::GlobalLock(hMem);

		if (pMem == NULL) {

			
			
			return;
		}
		memset(pMem, 0, dwBytes);
		wcscpy_s(pMem, csText.GetLength() + 1, (LPCWSTR)csText);

		::GlobalUnlock(hMem);
		::SetClipboardData(CF_UNICODETEXT, hMem);
	}
	::CloseClipboard();
}

static CString _GetClipboardText() {
	::OpenClipboard(NULL);
	HANDLE hClipMemory = ::GetClipboardData(CF_UNICODETEXT);
	if (NULL == hClipMemory) {
		return L"";
	}
	DWORD dwLen = ::GlobalSize(hClipMemory);
	LPBYTE lpClipMemory = (LPBYTE)::GlobalLock(hClipMemory);
	::GlobalUnlock(hClipMemory);

	wchar_t* pStr = new wchar_t[dwLen + 1];
	memset(pStr, 0, sizeof(wchar_t)*(dwLen + 1));
	memcpy_s(pStr, dwLen, lpClipMemory, dwLen);
	CString cs;
	cs = pStr;
	delete[] pStr;

	::CloseClipboard();
	return cs;
}

BOOL CAmdEdt_EditParaTool::XML2Clipboard(LPBYTE pData, DWORD nLen)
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

	if (!::EmptyClipboard()){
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
iAmd_XmlElement* CAmdEdt_EditParaTool::GetClipboardXML()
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
static IPDF_Font* _FindSupportFontInPara(wchar_t ch, IPDF_Paragraph* pPara) {
	int nCarets = pPara->CountCarets();
	int i = -1;
	while (1) {
		int iNext = pPara->GetNextCaret(++i, PDF_CARET_RIGHT);
		if (iNext < 0 || iNext >= nCarets) {
			break;
		}
		IPDF_Font* pFont = pPara->GetFont(iNext);
		if (pFont && pFont->IsCharExist(ch)) {
			return pFont;
		}
		if (iNext == i) {
			break;
		}
	}
	return NULL;
}
int CAmdEdt_EditParaTool::SplitByFont(const CString& csText, CTypedPtrArray<CPtrArray, _TextSeg*>& arrSegs)
{
	int nChars = csText.GetLength();
	for (int i = 0; i < nChars; i++) {
		wchar_t ch = csText[i];
		if (ch == L'\r' || ch == L'\n' || ch == L'\t') {
			continue;
		}
		int charset = AmdEdt_CharsetFromUnicode(ch);
		

	BOOL bAddToExistFont = FALSE;
		int nFonts = arrSegs.GetSize();
		if (nFonts > 0) {
			_TextSeg* pSeg = arrSegs.GetAt(nFonts-1);
			if (pSeg->m_Charset == charset) {
				bAddToExistFont = TRUE;
				pSeg->m_csText += ch;
				if (NULL == pSeg->m_pFont) {
					for (int i = 0; i < nFonts; i++) {
						_TextSeg* pOldSeg = arrSegs.GetAt(i);
						if (pOldSeg && pOldSeg->m_Charset == charset) {
							pSeg->m_pFont = pOldSeg->m_pFont;
							break;
						}
					}
				}
				
			}
			
		}
		
		if (!bAddToExistFont) {
			_TextSeg* pSeg = new _TextSeg;
			pSeg->m_csText = ch;
			if (charset == PDSDK_FONT_ARABIC_CHARSET) {
					
					
					

				CString csFont = L"Times New Roman";
				LOGFONTW lf;
				memset(&lf, 0, sizeof(LOGFONTW));
				lf.lfCharSet = PDSDK_FONT_ARABIC_CHARSET;
				memcpy(lf.lfFaceName, (LPCWSTR)csFont, csFont.GetLength() * sizeof(WCHAR));
				lf.lfPitchAndFamily = 0;

				IPDF_Document* pPDDoc = m_curEditInfo.m_pPageView->GetDocument()->GetPDDoc();
				pSeg->m_pFont = pPDDoc->AddWinFont(&lf, 0, TRUE);
			}
			else {
				
				if (m_curEditInfo.m_pPara) {
					pSeg->m_pFont = _FindSupportFontInPara(ch, m_curEditInfo.m_pPara);
				}
				if (NULL == pSeg->m_pFont) {
					pSeg->m_pFont = GetFont(ch, FALSE);
				}
			}
			
			
			pSeg->m_Charset = charset;
			arrSegs.Add(pSeg);
		}
		
	}
	return arrSegs.GetSize();
}
int CAmdEdt_EditParaTool::DoPaste(iAmdEdt_PageView* pPageView)
{
	BOOL bSelText = (m_curEditInfo.m_iCaret != -1 && m_curEditInfo.m_iEndCaret != -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret);
	BOOL bInPara = (m_curEditInfo.m_iCaret >= 0
		&& (m_curEditInfo.m_iCaret == m_curEditInfo.m_iEndCaret
			|| m_curEditInfo.m_iEndCaret == -1));

	
	if (pPageView == m_curEditInfo.m_pPageView 
		&& m_curEditInfo.m_pPara 
		&& (bSelText || bInPara)) {
		CString csText = _GetClipboardText();
		if (csText.IsEmpty()) {
			return FALSE;
		}

		
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->BeginGroup(L"Paste Text");
		
		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		if (bSelText) {
			CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
				m_curEditInfo.m_pPageView->GetPageViewIndex());
			IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_DELETETEXT);
			m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);

			m_curEditInfo.m_pPara->DeleteText(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret, pItem);
			m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
			m_curEditInfo.m_iEndCaret = -1;
			m_curEditInfo.m_pCurFont = m_curEditInfo.m_pPara->GetFont(m_curEditInfo.m_iCaret);
		}
		
		int nBoldItalic = 0;
		if (m_curEditInfo.m_bBold) {
			nBoldItalic |= 1;
		}
		if (m_curEditInfo.m_bItalic) {
			nBoldItalic |= 2;
		}

		int nUnderlineStrikeout = 0;
		if (m_curEditInfo.m_bUnderline) {
			nUnderlineStrikeout |= 1;
		}
		if (m_curEditInfo.m_bStrikeout) {
			nUnderlineStrikeout |= 2;
		}

		
		BOOL bHasLindFeed = FALSE;
		CString csFeed = L"";
		CTypedPtrArray<CPtrArray, _TextSeg*> arrSegs_LineFeed;
		for (int j = 0; j < csText.GetLength(); j++) {

			if (csText[j] == L'\r' || csText[j] == L'\n') {
				bHasLindFeed = TRUE;
				if (csText[j] == L'\n') {
					if (j - 1 >= 0 && csText[j - 1] == L'\r') {
						continue;
					}
				}

				_TextSeg* pSegFeed = new _TextSeg;
				pSegFeed->m_csText = csFeed;
				pSegFeed->m_bAddLineFeed = TRUE;
				arrSegs_LineFeed.Add(pSegFeed);
				csFeed = L"";
				continue;
			}
			else {
				csFeed += csText[j];
				if (j == csText.GetLength() - 1) {
					_TextSeg* pSegFeed = new _TextSeg;
					arrSegs_LineFeed.Add(pSegFeed);
					pSegFeed->m_csText = csFeed;
					csFeed = L"";
				}
			}
		}
		int nRet = 0;
		int nLines = arrSegs_LineFeed.GetSize();
		for (int k = 0; k < nLines; k++) {
			_TextSeg* pSegFeed = arrSegs_LineFeed.GetAt(k);
			CTypedPtrArray<CPtrArray, _TextSeg*> arrSegs;
			int nSegs = SplitByFont(pSegFeed->m_csText, arrSegs);
			for (int i = 0; i < nSegs; i++) {
				_TextSeg* pSeg = arrSegs.GetAt(i);


				CAmdEdt_ParaUndo* pParaUndo2 = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
					m_curEditInfo.m_pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem2 = pParaUndo2->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_INSERTTEXT);
				m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo2);
				
				nRet |= m_curEditInfo.m_pPara->InsertText(m_curEditInfo.m_iCaret,
					pSeg->m_pFont,
					m_curEditInfo.m_fFontSize, m_curEditInfo.m_clrText, pSeg->m_csText,
					nBoldItalic, nUnderlineStrikeout, m_curEditInfo.m_nScript, pItem2);

				m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
				m_curEditInfo.m_iEndCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
				m_curEditInfo.m_pCurFont = m_curEditInfo.m_pPara->GetFont(m_curEditInfo.m_iCaret);
			}

			
			if (pSegFeed->m_bAddLineFeed) {
				CAmdEdt_ParaUndo* pParaUndo3 = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
					m_curEditInfo.m_pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem3 = pParaUndo3->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_INSERTRETURN);
				m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo3);

				nRet |= m_curEditInfo.m_pPara->InsertReturn(m_curEditInfo.m_iCaret, pItem3);
				m_curEditInfo.m_iCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
				m_curEditInfo.m_iEndCaret = m_curEditInfo.m_pPara->GetCurrentCaret();
				m_curEditInfo.m_pCurFont = m_curEditInfo.m_pPara->GetFont(m_curEditInfo.m_iCaret);

			}
		}
		

		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->EndGroup();
		

		if (nRet) {
			ShowCaret();
			pPageView->GetContainView()->SetPDFContentChanged();
			CRect rcNewBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);
			rcNewBox.UnionRect(rcNewBox, rcOldBox);
			rcNewBox.InflateRect(10, 10);
			_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcNewBox, PARA_STATE_EDITING, TRUE);
			DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
			m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
			pPageView->GetDocument()->SetChanged(TRUE);
			return TRUE;
		}
	}
	else {
		iAmd_XmlElement* pElement = GetClipboardXML();
		if (pElement) {
			IPDF_Page* pPage = pPageView->GetPDPage();
			float xPos = pPage->GetWidth() / 2;
			float yPos = pPage->GetHeight() / 2;
			IPDF_PageObject* pPageObj = PDSDK_NewPageObjectFromXML(pElement, pPage, xPos, yPos);
			if (pPageObj) {
				PDSDK_FloatRect rcBBox;
				pPageObj->GetBBox(&rcBBox);
				pPageObj->Offset(-rcBBox.Width()/2, rcBBox.Height()/2);
				int nObjs = pPage->CountPageObjects();
				pPage->AddPageObject(nObjs, pPageObj);
				pPageObj->GetBBox(&rcBBox);

				
				CRect rcVis;
				pPageView->GetContainView()->GetWnd()->GetClientRect(rcVis);
				CRect rcObj;
				pPageView->PDFToView(rcBBox, rcObj);
				int dx = (rcObj.left + rcObj.Width() / 2) - (rcVis.left + rcVis.Width() / 2);
				int dy = (rcObj.top + rcObj.Height() / 2) - (rcVis.top + rcVis.Height() / 2);
				pPageView->GetContainView()->Scroll(dx, dy, TRUE);

				pPageView->GetDocument()->ClearSelection();
				CAmdEdt_PageObjHandlerParam param(pPageObj, pPageView);
				pPageView->GetDocument()->AddSelection(&param);

				pPageView->GetContainView()->SetViewContentChanged();
				pPageView->GetContainView()->InvalidateView();
				pPageView->GetDocument()->SetChanged(TRUE);
				DWORD dwFlag = pPageView->GetModifyFlags();
				pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
				pPageView->GetContainView()->SetDemoImgObj(pPageView, pPageObj, TRUE);
			}
			pElement->Release();
		}
		
		return TRUE;
	}

	return FALSE;
}

int CAmdEdt_EditParaTool::CopyAndCut(iAmdEdt_PageView* pPageView, BOOL bCut)
{
	BOOL bSelText = (m_curEditInfo.m_iCaret != -1 && m_curEditInfo.m_iEndCaret != -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret);
	if (m_curEditInfo.m_pPara && bSelText) {
		CString csText = m_curEditInfo.m_pPara->GetText(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		if (!csText.IsEmpty()) {
			_SetClipBoardText(csText);
			if (bCut) {
				
				CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
					m_curEditInfo.m_pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_INSERTTEXT);

				int ret = m_curEditInfo.m_pPara->DeleteText(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret, pItem);
				if (ret) {
					m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);

					DWORD dwFlag = pPageView->GetModifyFlags();
					pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
					pPageView->ClearSelectedContent();
					ClearSelection();
					
					pPageView->GetDocument()->SetChanged(TRUE);
					pPageView->GetContainView()->SetViewContentChanged();
					pPageView->GetContainView()->InvalidateView();
					
				}
				else {
					delete pParaUndo;
				}
			}
			return TRUE;
		}
	}
	else {
		int nSelObjs = pPageView->GetDocument()->GetSelectionCount();
		if (nSelObjs > 0) {
			iAmdEdt_HandlerParam* pParam = pPageView->GetDocument()->GetSelection(0);
			if (pParam) {
				IPDF_PageObject* pSelObj = (IPDF_PageObject*)pParam->GetPrivate();
				if (0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
					|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj")) {

					CString csTempPath;
					GetTempPath(MAX_PATH, csTempPath.GetBuffer(MAX_PATH));
					csTempPath.ReleaseBuffer();
					CString csTempFile;
					GetTempFileName(csTempPath, L"ImgObj", 0, csTempFile.GetBuffer(MAX_PATH));
					csTempFile.ReleaseBuffer();
					DeleteFile(csTempFile);

					iAmd_XmlElement* pElement = pSelObj->ToXML(csTempFile);
					if (pElement) {
						int nLen = pElement->OutputStream(NULL, -1);
						if (nLen > 0) {
							unsigned char* pBuf = new unsigned char[nLen];
							memset(pBuf, 0, nLen);
							pElement->OutputStream(pBuf, nLen);
							XML2Clipboard(pBuf, nLen);
							delete[] pBuf;
						}
						
					}
					if (bCut) {
						int iObj = pPageView->GetPDPage()->GetZOrder(pSelObj);
						
						if (0 == pSelObj->GetObjID()) {
							int nID = pPageView->GenerateObjID();
							pSelObj->SetObjID(nID);
						}
						CAmdEdt_PageObjUndo_Delete* pUndoItem = new CAmdEdt_PageObjUndo_Delete(pPageView->GetDocument(),
							pPageView->GetPageViewIndex(), iObj, pSelObj);
						pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

						
						DWORD dwFlag = pPageView->GetModifyFlags();
						pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
						pPageView->GetDocument()->ClearSelection();
						if (pPageView->GetCurMouseOveringObj() == pSelObj) {
							pPageView->SetCurMouseOveringObj(NULL);
						}

						pPageView->GetPDPage()->DeletePageObject(pSelObj);

						pPageView->GetDocument()->SetChanged(TRUE);
						pPageView->GetContainView()->SetViewContentChanged();
						pPageView->GetContainView()->InvalidateView();
						

					}

					return TRUE;
				}

			}

		}
	}
	

	return FALSE;
}
int CAmdEdt_EditParaTool::DoCopy(iAmdEdt_PageView* pPageView) 
{ 
	return CopyAndCut(pPageView, FALSE);
		
}
int CAmdEdt_EditParaTool::DoCut(iAmdEdt_PageView* pPageView) 
{
	return CopyAndCut(pPageView, TRUE);
}
int CAmdEdt_EditParaTool::DoReplace(iAmdEdt_PageView* pPageView) 
{ 
	return FALSE; 
}
int CAmdEdt_EditParaTool::DoSelectAll(iAmdEdt_PageView* pPageView)
{
	if (m_curEditInfo.m_pPara) {
		int nTail = m_curEditInfo.m_pPara->CountCarets();
		if (nTail > 1) {
			m_curEditInfo.m_iCaret = 0;
			m_curEditInfo.m_iEndCaret = nTail-1;
			
		
			if (m_curEditInfo.m_pPageView) {
				m_curEditInfo.m_pPageView->GetContainView()->InvalidateView();
			}
			return TRUE;
		}

	}
	return FALSE;
}
int	CAmdEdt_EditParaTool::DoDeselectAll(iAmdEdt_PageView* pPageView)
{
	if (m_curEditInfo.m_pPara) {
		int nTail = m_curEditInfo.m_pPara->CountCarets();
		if (nTail > 1) {
			if (m_curEditInfo.m_iCaret == 0 && m_curEditInfo.m_iEndCaret == nTail - 1)
			{
				m_curEditInfo.m_iCaret = -1;
				m_curEditInfo.m_iEndCaret = -1;
			}
			
			pPageView->GetContainView()->InvalidateView();
			return TRUE;
		}
	}
	return FALSE;
}
int CAmdEdt_EditParaTool::DoDelete(iAmdEdt_PageView* pPageView)
{ 
	
BOOL bDelText = FALSE;
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	int nSels = pPageView->GetSelectedContentCount();
	if (nSels > 0) {
		pDoc->GetUndo()->BeginGroup(L"Delete Selected Content");
		for (int i = 0; i < nSels; i++) {
			iAmdEdt_ContentSelectionNode* pNode = pPageView->GetSelectedContent(i);
			if (pNode) {
				int nType = pNode->GetDataType();
				if (nType == TYPE_SEL_NODE_PARA) {
					IPDF_Paragraph* pPara = (IPDF_Paragraph*)pNode->GetData();
					if (pPara) {
						IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
						if (pAnalyser) {
							CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pDoc, pPageView->GetPageViewIndex());
							IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_DELETEPARA);
							pAnalyser->DeleteParagraph(pPara, pItem);
							pDoc->GetUndo()->AddItem(pParaUndo);

							bDelText = TRUE;
						}
					}

				}
				else if (nType == TYPE_SEL_NODE_IMGOBJ || nType == TYPE_SEL_NODE_PATHOBJ) {
					IPDF_PageObject* pPageObj = (IPDF_PageObject*)pNode->GetData();
					if (pPageObj) {
						
						int iObj = -1;
						int nObjs = pPageView->GetPDPage()->CountPageObjects();
						for (int i = nObjs - 1; i >= 0; i--) {
							IPDF_PageObject* p = pPageView->GetPDPage()->GetPageObject(i);
							if (p && p == pPageObj) {
								iObj = i;
								break;
							}
						}
						
						if (0 == pPageObj->GetObjID()) {
							int nID = pPageView->GenerateObjID();
							pPageObj->SetObjID(nID);
						}
						CAmdEdt_PageObjUndo_Delete* pUndoItem = new CAmdEdt_PageObjUndo_Delete(pDoc,
							pPageView->GetPageViewIndex(), iObj, pPageObj);
						pDoc->GetUndo()->AddItem(pUndoItem);

						if (pPageView->GetCurMouseOveringObj() == pPageObj) {
							pPageView->SetCurMouseOveringObj(NULL);
						}
						
						pPageView->GetPDPage()->DeletePageObject(pPageObj);
						
						DWORD dwFlag = pPageView->GetModifyFlags();
						pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
					}
				}
			}
		}

		pPageView->GetDocument()->GetUndo()->EndGroup();

		pPageView->ClearSelectedContent();
		pPageView->GetContainView()->SetViewContentChanged();
		pPageView->GetContainView()->InvalidateView();
		pPageView->GetDocument()->SetChanged(TRUE);

		if (bDelText) {
			DWORD dwFlag = pPageView->GetModifyFlags();
			pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
			pPageView->ReLoadPageText();
		}
		pPageView->GetPDPage()->GenerateContent();
		return TRUE;
	}

	if(m_curEditInfo.m_pPara){
		IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
		if (pAnalyser) {
		BOOL bSelText = (m_curEditInfo.m_iCaret != -1 && m_curEditInfo.m_iEndCaret != -1)
				&& (m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret);
			if (bSelText) {
				CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pDoc, pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_DELETETEXT);

				m_curEditInfo.m_pPara->DeleteText(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret, pItem);

				pDoc->GetUndo()->AddItem(pParaUndo);
			}
			else {
				pPageView->HideCaret();

				CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pDoc, pPageView->GetPageViewIndex());
				IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_DELETEPARA);
				pAnalyser->DeleteParagraph(m_curEditInfo.m_pPara, pItem);
				pDoc->GetUndo()->AddItem(pParaUndo);
			}
			
			m_curEditInfo.m_pPara = NULL;
			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
			DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
			m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
			pPageView->GetDocument()->SetChanged(TRUE);

			pPageView->GetPDPage()->GenerateContent();
		}
	}
	return TRUE; 
}


void CAmdEdt_EditParaTool::SetDragAndMoveCursor(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	if (m_bAddTextModel) {
		IPDF_Paragraph* pFindPara = _GetParaByPoint(pPageView, point, 2);
		if (!pFindPara) {
			
			HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_ADDTEXT));
			::SetCursor(hCursor);
			::DestroyCursor(hCursor);
			
		}
		else {
			IPDF_PageObject* pCatchObj = GetObjectAt(pPageView, point);
			if (!pCatchObj) {
				::SetCursor(::LoadCursor(NULL, IDC_IBEAM));
			}
			
		}
		return;
	}
	
	BOOL bSetParaCursor = FALSE;
	if (m_curEditInfo.m_nCurParaState == PARA_STATE_MOVING ||
		m_curEditInfo.m_nCurParaState == PARA_STATE_DRAGING) {
		return;
	}
	else if (m_curEditInfo.m_nCurParaState == PARA_STATE_EDITING) {
		IPDF_Paragraph* pFindPara = NULL;
	
		LPWSTR type = IDC_ARROW;
		int iCurSelDragRect = PARA_DRAGRECT_NONE;
		if(m_curEditInfo.m_pPara){
			PDSDK_FloatBox box;
			m_curEditInfo.m_pPara->GetBBox(&box);
			if (!m_curEditInfo.m_pPara->IsRotate()) {
				PDSDK_FloatRect rcPara(box.left_bottom_x, box.left_bottom_y, box.right_top_x, box.right_top_y);

				CRect rcWin;
				pPageView->PDFToView(rcPara, rcWin);
				CRect rcOut = rcWin;
				int nInflate = DRAGE_OBJ_SIZE + INNER_SPACE;
				rcOut.InflateRect(nInflate, nInflate);
				if (rcOut.PtInRect(point)) {
				BOOL bInMoveArea = _GetMoveAndDragState(rcWin, point, iCurSelDragRect);
					if (bInMoveArea) {
						type = IDC_SIZEALL;
						
					}
					else if (iCurSelDragRect > -1 && iCurSelDragRect < 8) {
						LPWSTR drags[8] = { IDC_SIZENESW, IDC_SIZENS, IDC_SIZENWSE , IDC_SIZEWE, IDC_SIZENESW, IDC_SIZENS, IDC_SIZENWSE , IDC_SIZEWE };
						type = drags[iCurSelDragRect];
					}
					else if (rcWin.PtInRect(point)) {
						type = IDC_IBEAM;
					}
					bSetParaCursor = TRUE;
				}
				else {
					type = IDC_ARROW;
				}
			}
			else {

			}
			
		}
		else {
			type = IDC_ARROW;
		}
	
		IPDF_PageObject* pCatchObj = GetObjectAt(pPageView, point);
		if (!pCatchObj) {
			::SetCursor(::LoadCursor(NULL, type));
		}
		else {
			_SetCursor(FALSE, pPageView, pCatchObj, point);
			










		}
		
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}
}

static void _PDFBoxToViewBox(iAmdEdt_PageView* pPageView, PDSDK_FloatBox& box, POINT lpPoints[5]) {
	PDSDK_FloatPoint ptLB; ptLB.x = box.left_bottom_x; ptLB.y = box.left_bottom_y;
	PDSDK_FloatPoint ptRB; ptRB.x = box.right_bottom_x; ptRB.y = box.right_bottom_y;
	PDSDK_FloatPoint ptRT; ptRT.x = box.right_top_x; ptRT.y = box.right_top_y;
	PDSDK_FloatPoint ptLT; ptLT.x = box.left_top_x; ptLT.y = box.left_top_y;
	CPoint pt(0, 0);
	pPageView->PDFToView(ptLB, pt);
	lpPoints[0].x = pt.x; lpPoints[0].y = pt.y;
	lpPoints[4].x = pt.x; lpPoints[4].y = pt.y;

	pPageView->PDFToView(ptRB, pt);
	lpPoints[1].x = pt.x; lpPoints[1].y = pt.y;

	pPageView->PDFToView(ptRT, pt);
	lpPoints[2].x = pt.x; lpPoints[2].y = pt.y;

	pPageView->PDFToView(ptLT, pt);
	lpPoints[3].x = pt.x; lpPoints[3].y = pt.y;
}

void CAmdEdt_EditParaTool::GetSelRgn(CRgn& lastRgn, CRgn& curRgn)
{
	if (-1 == m_curEditInfo.m_iCaret || NULL == m_curEditInfo.m_pPara || NULL == m_curEditInfo.m_pPageView) {
		return;
	}
	int iStart = m_curEditInfo.m_iCaret;
	int iLast = m_curEditInfo.m_iLastCaret;
	int iCur = m_curEditInfo.m_iEndCaret;
	if (iLast >= 0 && iLast != iStart) {
		if (iLast < iStart) {
			int temp = iStart;
			iStart = iLast;
			iLast = temp;
		}
		int nBoxs = m_curEditInfo.m_pPara->CountSelBox(iStart, iLast);
		for (int i = 0; i < nBoxs; i++) {
			PDSDK_FloatBox box;
			m_curEditInfo.m_pPara->GetSelBox(i, &box);
			
			CRgn tempRgn;
			POINT lpPoints[5] = {{0,0},{0,0},{0,0},{0,0},{0,0}};
			_PDFBoxToViewBox(m_curEditInfo.m_pPageView, box, lpPoints);
		BOOL bRes = tempRgn.CreatePolygonRgn(lpPoints, 5, WINDING);
			if (bRes) {
				lastRgn.CombineRgn(&lastRgn, &tempRgn, RGN_OR);
			}
			tempRgn.DeleteObject();
		
		}
	}

	iStart = m_curEditInfo.m_iCaret;
	iLast = m_curEditInfo.m_iLastCaret;
	iCur = m_curEditInfo.m_iEndCaret;
	if (iCur >= 0 && iCur != iStart) {
		if (iCur < iStart) {
			int temp = iStart;
			iStart = iCur;
			iCur = temp;
		}
		int nBoxs = m_curEditInfo.m_pPara->CountSelBox(iStart, iCur);
		for (int i = 0; i < nBoxs; i++) {
			PDSDK_FloatBox box;
			m_curEditInfo.m_pPara->GetSelBox(i, &box);

			CRgn tempRgn;
			POINT lpPoints[5] = { {0,0},{0,0},{0,0},{0,0},{0,0} };
			_PDFBoxToViewBox(m_curEditInfo.m_pPageView, box, lpPoints);
		BOOL bRes = tempRgn.CreatePolygonRgn(lpPoints, 5, WINDING);
			if (bRes) {
				curRgn.CombineRgn(&curRgn, &tempRgn, RGN_OR);
			}
			tempRgn.DeleteObject();
		}
	}
}
static void _DrawRgn(CDC* pDC, CRgn* rgn)
{
	CRect rc(0, 0, 0, 0);
	rgn->GetRgnBox(rc);
	if (rc.IsRectNull()) {
		return;
	}
	CDC   memdc;
	CBitmap bmp, *pOldBitmap;
	memdc.CreateCompatibleDC(pDC);

	bmp.CreateCompatibleBitmap(pDC, rc.Width(), rc.Height());
	pOldBitmap = memdc.SelectObject(&bmp);
	pDC->SelectClipRgn(rgn);
	BLENDFUNCTION bf;
	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.SourceConstantAlpha = 0x4f; 
	bf.AlphaFormat = 0;
	memdc.FillSolidRect(0, 0, rc.Width(), rc.Height(), RGB(0, 100, 150)); 
BOOL ret = AlphaBlend(pDC->GetSafeHdc(), rc.left, rc.top, rc.Width(), rc.Height(), memdc.GetSafeHdc(), 0, 0, rc.Width(), rc.Height(), bf);
	memdc.SelectObject(pOldBitmap);
	bmp.DeleteObject();
	memdc.DeleteDC();
	pDC->SelectClipRgn(NULL, RGN_COPY);
}
void CAmdEdt_EditParaTool::DrawSelection_Moving()
{
	POINT lpEmpty[5] = { {0,0},{0,0},{0,0},{0,0},{0,0} };
	CRgn oldRgn;
	oldRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);
	CRgn curRgn;
	curRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);
	GetSelRgn(oldRgn, curRgn);
	CRect rcOld;
	oldRgn.GetRgnBox(&rcOld);
	CRect rcCur;
	curRgn.GetRgnBox(&rcCur);

	if (rcOld.IsRectEmpty() && rcCur.IsRectEmpty()) {
		curRgn.DeleteObject();
		oldRgn.DeleteObject();
		return;
	}

	if (m_curEditInfo.m_pPageView->IsVisible()) {
		iAmdEdt_PageContainView* pContainView = m_curEditInfo.m_pPageView->GetContainView();
		if (pContainView) {
			CDC* pDC = pContainView->GetViewDC();
			if (pDC) {
				CRgn drawRgn, cleanRgn;
				drawRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);
				cleanRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);

				
				drawRgn.CombineRgn(&curRgn, &oldRgn, RGN_DIFF);
				cleanRgn.CombineRgn(&oldRgn, &curRgn, RGN_DIFF);

				CRect rcRgn;
				drawRgn.GetRgnBox(rcRgn);
				if (!rcRgn.IsRectEmpty()) {
					_DrawRgn(pDC, &drawRgn);
				}

				if (cleanRgn.m_hObject) {
					CRect rcClean;
					cleanRgn.GetRgnBox(rcClean);
					if (!rcClean.IsRectEmpty()) {
						pContainView->InvalidateViewRgn(&cleanRgn);
					}
					
					
				}

				if (drawRgn.m_hObject) {
					drawRgn.DeleteObject();
				}
				if (cleanRgn.m_hObject) {
					cleanRgn.DeleteObject();
				}
				pContainView->ReleaseViewDC(pDC);
			}
			
		}
		
		
	}
	if (oldRgn.m_hObject) {
		oldRgn.DeleteObject();
	}
	if (curRgn.m_hObject) {
		curRgn.DeleteObject();
	}

}
void CAmdEdt_EditParaTool::DrawSelection(CDC* pDC)
{
	POINT lpEmpty[5] = { {0,0},{0,0},{0,0},{0,0},{0,0} };
	CRgn oldRgn;
	oldRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);
	CRgn curRgn;
	curRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);
	GetSelRgn(oldRgn, curRgn);
	CRect rcOld;
	oldRgn.GetRgnBox(&rcOld);
	CRect rcCur;
	curRgn.GetRgnBox(&rcCur);

	if (rcCur.IsRectEmpty()) {
		curRgn.DeleteObject();
		oldRgn.DeleteObject();
		return;
	}
	_DrawRgn(pDC, &curRgn);
	if (oldRgn.m_hObject) {
		oldRgn.DeleteObject();
	}
	if (curRgn.m_hObject) {
		curRgn.DeleteObject();
	}

}
void CAmdEdt_EditParaTool::ClearSelection() {
	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara 
		&& m_curEditInfo.m_nCurParaState == PARA_STATE_EDITING && m_curEditInfo.m_iEndCaret > -1) {
		iAmdEdt_PageContainView* pContainView = m_curEditInfo.m_pPageView->GetContainView();
		
		POINT lpEmpty[5] = { {0,0},{0,0},{0,0},{0,0},{0,0} };
		CRgn oldRgn;
		oldRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);
		CRgn curRgn;
		curRgn.CreatePolygonRgn(lpEmpty, 5, WINDING);
		GetSelRgn(oldRgn, curRgn);
		CRect rcOld;
		oldRgn.GetRgnBox(&rcOld);
		CRect rcCur;
		curRgn.GetRgnBox(&rcCur);
		m_curEditInfo.m_iLastCaret = -1;
		m_curEditInfo.m_iEndCaret = -1;
		if (!rcCur.IsRectEmpty()) {
			pContainView->InvalidateViewRgn(&curRgn);
		}
		curRgn.DeleteObject();
		oldRgn.DeleteObject();
	}
	
}
void CAmdEdt_EditParaTool::OffsetPara(iAmdEdt_PageView* pPageView, IPDF_Paragraph* pPara, float dx, float dy)
{
	if (pPara) {
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(pPageView->GetDocument(),
			pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_OFFSETPARA);

		pPara->Offset(dx, dy, pItem);
		if (pPageView->GetDocument()) {
			pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);
		}
	}
	
}

void CAmdEdt_EditParaTool::OnDocActive(iAmdEdt_Document* pDoc) 
{
	iAmdEdt_PageContainView* pContainView = NULL;
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (pView) {
			if (pView->IsVisible()) {
				pView->GetLogicalStructAnalyser();
			}
			pContainView = pView->GetContainView();
		}
	}
	if (m_pApp->GetCurTool() == this) {
		if (pContainView) {
			pContainView->InvalidateView();
		
		}
		if (m_curEditInfo.m_pPageView) {
			m_curEditInfo.m_pPageView->HideCaret();
		}
	}
	
	m_curEditInfo.Init();
	m_pCurHilightPara = NULL;
	
}
void CAmdEdt_EditParaTool::OnDocDeActive(iAmdEdt_Document* pDoc){
	if (m_curEditInfo.m_pPageView) {
		m_curEditInfo.m_pPageView->HideCaret();
	}
	m_curEditInfo.Init();
	m_pCurHilightPara = NULL;

	CloseFormatPane();
	if (m_pImgObjHandler) {
		m_pImgObjHandler->CloseImgPane();
	}
}
void CAmdEdt_EditParaTool::OnDocWillOpen(iAmdEdt_Document* pDoc){}
void CAmdEdt_EditParaTool::OnDocDidOpen(iAmdEdt_Document* pDoc){}
void CAmdEdt_EditParaTool::OnDocWillClose(iAmdEdt_Document* pDoc){}
void CAmdEdt_EditParaTool::OnDocDidClose(iAmdEdt_Document* pDoc)
{

	m_curEditInfo.Init();
	m_pCurHilightPara = NULL;
	
}
void CAmdEdt_EditParaTool::OnDocWillSave(iAmdEdt_Document* pDoc){
	if (m_curEditInfo.m_pPara
		&& m_curEditInfo.m_pPageView
		&& (PAGE_MODIFY_PARA & m_curEditInfo.m_pPageView->GetModifyFlags())) {
		EndTextEditing(m_curEditInfo.m_pPara, m_curEditInfo.m_pPageView);
		m_curEditInfo.m_pPageView->ReLoadPageText();
	}
	else {
		int nPages = pDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			iAmdEdt_PageView* pView = pDoc->GetPageView(i);
			if (pView && pView->GetModifyFlags()) {
				pView->GetPDPage()->GenerateContent();
			}
		}
	}
	
}
void CAmdEdt_EditParaTool::OnDocDidSave(iAmdEdt_Document* pDoc){}
void CAmdEdt_EditParaTool::OnDocWillPrint(iAmdEdt_Document* pDoc){}
void CAmdEdt_EditParaTool::OnDocDidPrint(iAmdEdt_Document* pDoc){}
void CAmdEdt_EditParaTool::OnAppMinimized(iAmdEdt_PageView* pPageView)
{
	if (m_pImgObjHandler) {
		m_pImgObjHandler->CloseImgPane();
	}
	CloseFormatPane();
}

void CAmdEdt_EditParaTool::OnFontDefault(int iFont)
{
	if (iFont < 0) {
		return;
	}
	m_curEditInfo.m_iSelFont = iFont;
	m_curEditInfo.m_pCurFont = NULL;
}
void CAmdEdt_EditParaTool::OnFontChanged(int iFont)
{
	m_curEditInfo.m_iSelFont = iFont;

	if (iFont < 0) {
		return;
	}
	if (NULL == m_curEditInfo.m_pPageView || NULL == m_curEditInfo.m_pPara) {
		return;
	}
	IPDF_Document* pPDDoc = m_curEditInfo.m_pPageView->GetDocument()->GetPDDoc();
	if (NULL == pPDDoc) {
		return;
	}
	iAmdEdt_FontMapper* pFontMapper = m_pApp->GetFontMapper();
	if (pFontMapper) {
		int nFonts = pFontMapper->GetFontCount();
		LOGFONTW* pLogFont = pFontMapper->GetFontInfo(iFont);
		if (pLogFont) {
			CString csFontName(pLogFont->lfFaceName);
			if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara){
				if(m_curEditInfo.m_iCaret == m_curEditInfo.m_iEndCaret){
					m_curEditInfo.m_pCurFont = pPDDoc->AddWinFont(pLogFont, 0, TRUE);
				}
				else if (m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1) {
					
					int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
					int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);

				BOOL bCJK = pLogFont->lfCharSet == PDSDK_FONT_SHIFTJIS_CHARSET ||
						pLogFont->lfCharSet == PDSDK_FONT_HANGEUL_CHARSET
						|| pLogFont->lfCharSet == PDSDK_FONT_GB2312_CHARSET
						|| pLogFont->lfCharSet == PDSDK_FONT_CHINESEBIG5_CHARSET;
				BOOL bAllNotSuport = TRUE;
					for (int i = iStart + 1; i <= iEnd; i++) {
						int charset = m_curEditInfo.m_pPara->GetCharsetAt(i);
						if (charset == pLogFont->lfCharSet || (bCJK && charset == 0))
						{
							bAllNotSuport = FALSE;
							break;
						}
					}
					if (bAllNotSuport) {
						return;
					}
					else {
						IPDF_Document* pPDDoc = m_curEditInfo.m_pPageView->GetDocument()->GetPDDoc();
						if (pPDDoc) {
							IPDF_Font* pFont = pPDDoc->AddWinFont(pLogFont, 0, TRUE);
							if (pFont) {
								
								CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

								CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
									m_curEditInfo.m_pPageView->GetPageViewIndex());
								IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_FONT);


								
								m_curEditInfo.m_pPara->SetFont(iStart, iEnd, pFont, pItem);
								m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
								
								m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);
								









								DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
								m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
								m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

								m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();
								
								
								
								_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcOldBox,
									m_curEditInfo.m_nCurParaState, TRUE);
							}
						}
					}
				}
			}
				
		}
	}
	m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
}
void CAmdEdt_EditParaTool::OnFontSizeChanged(float font_size){
	if (!m_curEditInfo.m_pPageView || !m_curEditInfo.m_pPara || font_size < 1) {
		return;
	}
	m_curEditInfo.m_fFontSize = font_size;

	
	PDSDK_FloatBox box_old;
	m_curEditInfo.m_pPara->GetBBox(&box_old);
	
	CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara) {
		if (m_curEditInfo.m_iCaret == m_curEditInfo.m_iEndCaret) {
			m_curEditInfo.m_fFontSize = font_size;
		}
		else if (m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1) {
			
			CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
				m_curEditInfo.m_pPageView->GetPageViewIndex());
			IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_FONTSIZE);
			m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


			
			int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
			int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
			m_curEditInfo.m_pPara->SetFontSize(iStart, iEnd, font_size, pItem);

			m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
			ShowCaret();
			m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

			DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
			m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
			m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

			
			PDSDK_FloatBox box;
			m_curEditInfo.m_pPara->GetBBox(&box);
			if (!m_curEditInfo.m_pPara->IsRotate()) {
				PDSDK_FloatRect rc_old;
				rc_old.left = box_old.left_bottom_x;
				rc_old.bottom = box_old.left_bottom_y;
				rc_old.right = box_old.right_top_x;
				rc_old.top = box_old.right_top_y;
				CRect rect_old;
				m_curEditInfo.m_pPageView->PDFToView(rc_old, rect_old);
				rect_old.NormalizeRect();

				PDSDK_FloatRect rc;
				rc.left = box.left_bottom_x;
				rc.bottom = box.left_bottom_y;
				rc.right = box.right_top_x;
				rc.top = box.right_top_y;
				CRect rect;
				m_curEditInfo.m_pPageView->PDFToView(rc, rect);
				rect.NormalizeRect();
				CRect rcUnion;
				rcUnion.UnionRect(rect, rect_old);
				rcUnion.InflateRect(20, 20);
				
				m_curEditInfo.m_pPageView->GetContainView()->InvalidateViewRect(rcUnion.left, rcUnion.top, rcUnion.right, rcUnion.bottom);
			}
			else {
				
				_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcOldBox,
					m_curEditInfo.m_nCurParaState, TRUE);
			}
		}
		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
	}
}
void CAmdEdt_EditParaTool::OnAlignChanged(int nAlign){
	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara) {
		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_ALIGN);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);

	
	
		
		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		if (iStart == -1) {
			return;
		}
		if (iEnd == -1) {
			iEnd = iStart;
		}

		m_curEditInfo.m_pPara->SetAlign(iStart, iEnd, nAlign, pItem);
		
		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara,rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);

		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);
		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
	}
}
void CAmdEdt_EditParaTool::OnItalicChanged(BOOL bItalic){
	m_curEditInfo.m_bItalic = bItalic;

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {

		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_ITALIC);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		m_curEditInfo.m_pPara->SetItalic(iStart, iEnd, pItem);

		









		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();

	}
}
void CAmdEdt_EditParaTool::OnBoldChanged(BOOL bBold){
	m_curEditInfo.m_bBold = bBold;
	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {

		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_BOLD);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		m_curEditInfo.m_pPara->SetBold(iStart, iEnd, pItem);

		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);

		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();

	}
}
void CAmdEdt_EditParaTool::OnUnderlineChanged(BOOL bUnderline){
	m_curEditInfo.m_bUnderline = bUnderline;

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {
		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_UNDERLINE);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		m_curEditInfo.m_pPara->SetUnderline(iStart, iEnd, pItem);

		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara,rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);
		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();

	}
}
void CAmdEdt_EditParaTool::OnStrikeoutChanged(BOOL bStrikeout){
	m_curEditInfo.m_bStrikeout = bStrikeout;

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {

		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_STRIKEOUT);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		m_curEditInfo.m_pPara->SetStrikeout(iStart, iEnd, pItem);

		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara,rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);

		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);
		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
	}
}
void CAmdEdt_EditParaTool::OnFontClrChanged(unsigned int clr){
	m_curEditInfo.m_clrText = clr;

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {
		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_COLOR);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		m_curEditInfo.m_pPara->SetTextColor(iStart, iEnd, clr, pItem);

		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara,rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);

		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
	}
}

void CAmdEdt_EditParaTool::OnScriptChanged(int nScript){

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {
		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		int nType = nScript == 0 ? PDSDK_PARA_UNDOTYPE_NOSCRIPT : 
			(nScript == 1 ? PDSDK_PARA_UNDOTYPE_SUPPERSCRIPT : PDSDK_PARA_UNDOTYPE_SUBSCRIPT);
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(nType);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);



		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);

		m_curEditInfo.m_pPara->SetScript(iStart, iEnd, nScript, pItem);
		

		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara,rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);

		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
	}
}
void CAmdEdt_EditParaTool::OnCharSpaceChanged(float charSpace){
	m_curEditInfo.m_fCharSpace = charSpace;

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {

		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_CHARSPACE);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);

		m_curEditInfo.m_pPara->SetCharSpace(iStart, iEnd, charSpace, pItem);


		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara,rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);

		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
	}
}
void CAmdEdt_EditParaTool::OnWordSpaceChanged(float wordSpace){
	m_curEditInfo.m_fWordSpace = wordSpace;

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {
		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_WORDSPACE);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);


		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);

		m_curEditInfo.m_pPara->SetWordSpace(iStart, iEnd, wordSpace, pItem);

		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara,rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);

		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);

		m_curEditInfo.m_pPageView->GetContainView()->SetWindowFocus();
	}
}
void CAmdEdt_EditParaTool::OnLineSpaceChanged(float lineSpace){
	m_curEditInfo.m_fLineSpace = lineSpace;

	if (m_curEditInfo.m_pPageView && m_curEditInfo.m_pPara
		&& m_curEditInfo.m_iCaret > -1 && m_curEditInfo.m_iEndCaret > -1
		&& m_curEditInfo.m_iCaret != m_curEditInfo.m_iEndCaret) {
		
		CRect rcOldBox = _GetParaBoundingRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara);

		
		CAmdEdt_ParaUndo* pParaUndo = new CAmdEdt_ParaUndo(m_curEditInfo.m_pPageView->GetDocument(),
			m_curEditInfo.m_pPageView->GetPageViewIndex());
		IPDF_ParaUndoItem* pItem = pParaUndo->CreateSDKUndoItem(PDSDK_PARA_UNDOTYPE_LINESPACE);
		m_curEditInfo.m_pPageView->GetDocument()->GetUndo()->AddItem(pParaUndo);

		int iStart = min(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);
		int iEnd = max(m_curEditInfo.m_iCaret, m_curEditInfo.m_iEndCaret);

		m_curEditInfo.m_pPara->SetLineSpace(iStart, iEnd, lineSpace, pItem);


		m_curEditInfo.m_pPara->GetCurCaretRange(&m_curEditInfo.m_iCaret, &m_curEditInfo.m_iEndCaret);
		ShowCaret();
		m_curEditInfo.m_pPageView->GetContainView()->SetPDFContentChanged();

		
		PDSDK_FloatBox box;
		m_curEditInfo.m_pPara->GetBBox(&box);
		_InValidateParaRect(m_curEditInfo.m_pPageView, m_curEditInfo.m_pPara, rcOldBox,
			m_curEditInfo.m_nCurParaState, TRUE);

		DWORD dwFlag = m_curEditInfo.m_pPageView->GetModifyFlags();
		m_curEditInfo.m_pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PARA);

		m_curEditInfo.m_pPageView->GetDocument()->SetChanged(TRUE);
	}
}
void CAmdEdt_EditParaTool::OnHScaleChanged(float scale){}

void CAmdEdt_EditParaTool::DeselectAll(iAmdEdt_PageView* pPageView)
{
	m_bSelectAll = FALSE;
	m_curEditInfo.m_pPara = NULL;
	pPageView->ClearSelectedContent();
	pPageView->GetContainView()->InvalidateView();
}
void CAmdEdt_EditParaTool::SelectAll(iAmdEdt_PageView* pPageView)
{
	pPageView->ClearSelectedContent();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (pAnalyser) {
		int nParas = pAnalyser->GetParagraphCount();
		for (int i = 0; i < nParas; i++) {
			IPDF_Paragraph* pPara = pAnalyser->GetParagraph(i);
			if (pPara) {
				CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_PARA, pPara);
				pPageView->AddSelectedContent(pNode);

			}
		}
	}
	
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (pPage) {
		int nObjs = pPage->CountPageObjects();
		for (int i = 0; i < nObjs; i++) {
			IPDF_PageObject* pObj = pPage->GetPageObject(i);
			if (pObj) {
				if (pObj->GetTextObject()) {
					continue;
				}
				
				if (pObj->GetImageObject()) {
					CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_IMGOBJ, pObj);
					pPageView->AddSelectedContent(pNode);
				}
				else if (pObj->GetPathObject()) {
					CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_PATHOBJ, pObj);
					pPageView->AddSelectedContent(pNode);
				}
			}
		}

	}

	pCTM->Release();
	m_bSelectAll = TRUE;
	pPageView->GetContainView()->InvalidateView();
}
BOOL CAmdEdt_EditParaTool::SelectByBound(iAmdEdt_PageView* pPageView, const CRect& rcBound)
{
BOOL bNewSel = FALSE;
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
	if (pAnalyser) {
		int nParas = pAnalyser->GetParagraphCount();
		for (int i = 0; i < nParas; i++) {
			IPDF_Paragraph* pPara = pAnalyser->GetParagraph(i);
			if (pPara) {
				PDSDK_FloatBox box;
				pPara->GetBBox(&box);
				pCTM->TransformBox(&box);
				
				box.left_bottom_x += 0.5f; box.left_bottom_y += 0.5f; box.right_bottom_x += 0.5f; box.right_bottom_y += 0.5f;
				box.right_top_x += 0.5f; box.right_top_y += 0.5f; box.left_top_x += 0.5f; box.left_top_y += 0.5f;
				if (pPara->IsRotate()) {
					
				}
				else {
					CRect rcPara(box.left_top_x, box.left_top_y, box.right_bottom_x, box.right_bottom_y);
					CRect rcAnd;
					CRect rcTemp = rcBound;
					rcAnd.IntersectRect(rcPara, rcBound);
					if (!rcAnd.IsRectEmpty() && rcAnd == rcPara) {
						CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_PARA, pPara);
						pPageView->AddSelectedContent(pNode);
						bNewSel = TRUE;
					}
				}
				
			}
		}
	}
	
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (pPage) {
		int nObjs = pPage->CountPageObjects();
		for (int i = 0; i < nObjs; i++) {
			IPDF_PageObject* pObj = pPage->GetPageObject(i);
			if (pObj) {
				if (pObj->GetTextObject()) {
					continue;
				}
				PDSDK_FloatRect box;
				pObj->GetBBox(&box);
				CRect rcBBox;
				pPageView->PDFToView(box, rcBBox);
				
				

				CRect rcAnd;
				CRect rcTemp = rcBound;
				rcAnd.IntersectRect(rcBBox, rcBound);
				if (!rcAnd.IsRectEmpty() && rcAnd == rcBBox) {
					if (pObj->GetImageObject()) {
						CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_IMGOBJ, pObj);
						pPageView->AddSelectedContent(pNode);
						bNewSel = TRUE;
					}
					else if (pObj->GetPathObject()) {
						CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_PATHOBJ, pObj);
						pPageView->AddSelectedContent(pNode);
						bNewSel = TRUE;
					}

					
				}
			}
		}
		
	}

	pCTM->Release();

	return bNewSel;
}

void CAmdEdt_EditParaTool::DoMultiSelection(iAmdEdt_PageView* pPageView, const CPoint& point)
{
BOOL bNewSel = FALSE;
	IPDF_Paragraph* pFindPara = _GetParaByPoint(pPageView, point, 2);
	if (pFindPara) {
		CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_PARA, pFindPara);
		pPageView->AddSelectedContent(pNode);
		bNewSel = TRUE;
	}
	else {
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (pPage) {
			PDSDK_FloatPoint pt;
			pPageView->ViewToPDF(point, pt);
			IPDF_PageObject* pPageObj = pPage->GetPageObject(&pt);
			if (pPageObj) {
				if (pPageObj->GetImageObject()) {
					CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_IMGOBJ, pPageObj);
					pPageView->AddSelectedContent(pNode);
					bNewSel = TRUE;
				}
				else if (pPageObj->GetPathObject()) {
					CAmdEdt_SelectionNode* pNode = new CAmdEdt_SelectionNode(TYPE_SEL_NODE_PATHOBJ, pPageObj);
					pPageView->AddSelectedContent(pNode);
					bNewSel = TRUE;
				}
			}
		}
	}
	if (bNewSel) {
		pPageView->GetContainView()->InvalidateView();
	}
}

iAmdEdt_ContentSelectionNode* CAmdEdt_EditParaTool::GetSelNode(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	int nSels = pPageView->GetSelectedContentCount();
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_ContentSelectionNode* pNode = pPageView->GetSelectedContent(i);
		if (pNode) {
			CRect rcNode;
			int nType = pNode->GetDataType();
			if (nType == TYPE_SEL_NODE_PARA) {
				IPDF_Paragraph* pPara = (IPDF_Paragraph*)pNode->GetData();
				if (pPara) {
					PDSDK_FloatBox box;
					pPara->GetBBox(&box);
					if (pPara->IsRotate()) {

					}
					else {
						PDSDK_FloatRect rcBox(box.left_bottom_x, box.left_bottom_y,
							box.right_top_x, box.right_top_y);
						
						pPageView->PDFToView(rcBox, rcNode);
					}
				}
			}
			else if (nType == TYPE_SEL_NODE_IMGOBJ || nType == TYPE_SEL_NODE_PATHOBJ) {
				IPDF_PageObject* pPageObj = (IPDF_PageObject*)pNode->GetData();
				if (pPageObj) {
					PDSDK_FloatRect rcBox;
					pPageObj->GetBBox(&rcBox);
					pPageView->PDFToView(rcBox, rcNode);
				}
			}

			if (!rcNode.IsRectEmpty()) {
				rcNode.InflateRect(8, 8);
				if (rcNode.PtInRect(point)) {
					return pNode;
				}
				
			}
		}
	}
	return NULL;
}