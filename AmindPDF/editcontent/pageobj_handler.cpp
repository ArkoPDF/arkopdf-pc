#include "pch.h"
#include "pageobj_handler.h"
#include "module_editconten.h"
#include "../Resource.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../Amd_Language.h"
#include "editcontent_undo.h"
#include "../floatwnd/EditImgPane.h"
#include "../floatwnd/floatingpane_place.h"
#include "../SkinMgr/SkinMgr.h"

CAmdEdt_ImgObjHandler::CAmdEdt_ImgObjHandler()
{

	m_bLBtnDown = FALSE;
	m_bCroping = FALSE;
	m_pCurMovingUndo = NULL;
	m_pContextPane = NULL;
	m_bFixedWH = FALSE;
}
CAmdEdt_ImgObjHandler::~CAmdEdt_ImgObjHandler(){
	CloseImgPane();
}

int CAmdEdt_ImgObjHandler::GetObjType()
{
	return PAGEOBJ_IMAGE;
}
BOOL CAmdEdt_ImgObjHandler::CanAnswer(IPDF_PageObject* pObj)
{
	return NULL != pObj->GetImageObject(); 
}
void CAmdEdt_ImgObjHandler::RotateImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, int nAngle)
{
	if (NULL == pObj) {
		return;
	}
	int iObj = pPageView->GetPDPage()->GetZOrder(pObj);
	
	if (0 == pObj->GetObjID()) {
		int nID = pPageView->GenerateObjID();
		pObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_Move* pUndoItem = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pObj);
	pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

	pObj->Rotate((float)nAngle);

	pPageView->GetContainView()->SetPDFContentChanged();
	pPageView->GetContainView()->InvalidateView();
	pUndoItem->CloneCurObj(pObj);
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
}
void CAmdEdt_ImgObjHandler::CropImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView)
{
	if (NULL == pObj) {
		m_bCroping = FALSE;
	}
	else {
		m_bCroping = TRUE;
		
		pPageView->GetContainView()->InvalidateView();
	}
	
}
IPDF_PageObject* CAmdEdt_ImgObjHandler::ReplaceImg(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CString& csNewImgPath)
{
	if (NULL == pPageView || pObj == NULL) {
		return NULL;
	}
	
	int iObj = pPageView->GetPDPage()->GetZOrder(pObj);
	
	int nID = 0;
	if (0 == pObj->GetObjID()) {
		nID = pPageView->GenerateObjID();
		pObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_Move* pUndoItem = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pObj);
	pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

	IPDF_PageObject* pNewObj = pPageView->GetPDPage()->ReplaceImage(pObj, csNewImgPath);
	if (pNewObj) {
		if (pNewObj->GetObjID() == 0) {
			pNewObj->SetObjID(nID);
		}
		
		pPageView->SetCurMouseOveringObj(NULL);
		pPageView->GetContainView()->SetDemoImgObj(pPageView, pObj, FALSE);
		pPageView->GetDocument()->ClearSelection();
		CAmdEdt_PageObjHandlerParam param(pNewObj, pPageView);
		pPageView->GetDocument()->AddSelection(&param);
		pPageView->GetContainView()->SetPDFContentChanged();
		pPageView->GetContainView()->InvalidateView();
		pPageView->GetDocument()->SetChanged(TRUE);

		pUndoItem->CloneCurObj(pNewObj);
		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
		if (m_pContextPane && m_pContextPane->IsWindowVisible()) {
			m_pContextPane->Init(pPageView, pNewObj);
			m_pContextPane->UpdateImgSize();
		}
		return pNewObj;
	}
	return NULL;
}
void CAmdEdt_ImgObjHandler::Export(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CString& dest_jpg_path)
{
	
	IPDF_ImageObject* pImgObj = pObj->GetImageObject();
	if (pImgObj) {
		pImgObj->SaveImgAsJpeg(dest_jpg_path);
	}
}
void CAmdEdt_ImgObjHandler::Delete(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView)
{
	pPageView->GetDocument()->ClearSelection();
	pPageView->SetCurMouseOveringObj(NULL);
	

	
	int iObj = pPageView->GetPDPage()->GetZOrder(pObj);

	
	if (0 == pObj->GetObjID()) {
		int nID = pPageView->GenerateObjID();
		pObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_Delete* pUndoItem = new CAmdEdt_PageObjUndo_Delete(pPageView->GetDocument(),
		pPageView->GetPageViewIndex(), iObj, pObj);
	pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

	if (pPageView->GetCurMouseOveringObj() == pObj) {
		pPageView->SetCurMouseOveringObj(NULL);
	}

	pPageView->GetPDPage()->DeletePageObject(pObj);


	pPageView->GetContainView()->SetPDFContentChanged();
	pPageView->GetContainView()->InvalidateView();
	pPageView->GetDocument()->SetChanged(TRUE);
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
}
void CAmdEdt_ImgObjHandler::SetImgSize(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, float w, float h)
{
	if (!pObj->GetImageObject()) {
		return;
	}
	PDSDK_FloatRect rcObj;
	pObj->GetBBox(&rcObj);
	float left = rcObj.left;
	float bottom = rcObj.bottom;
	float right = left + w;
	float top = bottom + h;
	pObj->GetImageObject()->FitRect(left, bottom, right, top);

	pPageView->GetContainView()->SetPDFContentChanged();
	pPageView->GetContainView()->InvalidateView();
	pPageView->GetDocument()->SetChanged(TRUE);
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
}


#define DRAGE_OBJ_SIZE	8
#define INNER_SPACE		0

static void _GetParaControlRects(const CRect& rcBox, CRect& rcLeftBottom, CRect& rcBottomMid, CRect& rcRightBottom,
	CRect& rcRightMid, CRect& rcRightTop, CRect& rcTopMid, CRect& rcLeftTop, CRect& rcLeftMid) {

	int nInflate = DRAGE_OBJ_SIZE / 2;
	rcLeftBottom.SetRect(rcBox.left, rcBox.bottom, rcBox.left, rcBox.bottom);
	rcLeftBottom.InflateRect(nInflate, nInflate);

	rcBottomMid.SetRect(rcBox.left + rcBox.Width() / 2, rcBox.bottom, rcBox.left + rcBox.Width() / 2, rcBox.bottom);
	rcBottomMid.InflateRect(nInflate, nInflate);

	rcRightBottom.SetRect(rcBox.right, rcBox.bottom, rcBox.right, rcBox.bottom);
	rcRightBottom.InflateRect(nInflate, nInflate);

	rcRightMid.SetRect(rcBox.right, rcBox.bottom - rcBox.Height() / 2, rcBox.right, rcBox.bottom - rcBox.Height() / 2);
	rcRightMid.InflateRect(nInflate, nInflate);

	rcRightTop.SetRect(rcBox.right, rcBox.top, rcBox.right, rcBox.top);
	rcRightTop.InflateRect(nInflate, nInflate);

	rcTopMid.SetRect(rcBox.left + rcBox.Width() / 2, rcBox.top, rcBox.left + rcBox.Width() / 2, rcBox.top);
	rcTopMid.InflateRect(nInflate, nInflate);

	rcLeftTop.SetRect(rcBox.left, rcBox.top, rcBox.left, rcBox.top);
	rcLeftTop.InflateRect(nInflate, nInflate);

	rcLeftMid.SetRect(rcBox.left, rcBox.bottom - rcBox.Height() / 2, rcBox.left, rcBox.bottom - rcBox.Height() / 2);
	rcLeftMid.InflateRect(nInflate, nInflate);

}
static void _DrawParaBound(CRect& rcBBox, BOOL bEditModel, BOOL bHilight, BOOL bErase, HDC hDC) {
	
	
	
	Gdiplus::Graphics g(hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	Color clrBg = (bEditModel || bHilight) ? CSkinMgr::Get()->m_clrEditingBound : CSkinMgr::Get()->m_clrEditObjBound;
	
	if (bEditModel || bHilight) {
		int w1 = 4;
		int w2 = 12;
		int hw2 = w2 / 2;
		int l = rcBBox.left;
		int r = rcBBox.right;
		int t = rcBBox.top;
		int b = rcBBox.bottom;
		
		if (bEditModel) {
			CRect rcLeftBottom; CRect rcBottomMid; CRect rcRightBottom;
			CRect rcRightMid; CRect rcRightTop; CRect rcTopMid; CRect rcLeftTop; CRect rcLeftMid;
			
			_GetParaControlRects(rcBBox, rcLeftBottom, rcBottomMid, rcRightBottom, rcRightMid, rcRightTop, rcTopMid, rcLeftTop, rcLeftMid);
			Gdiplus::SolidBrush br(clrBg);
			g.FillEllipse(&br, rcLeftBottom.left, rcLeftBottom.top, rcLeftBottom.Width(), rcLeftBottom.Height());
			g.FillEllipse(&br, rcRightBottom.left, rcRightBottom.top, rcRightBottom.Width(), rcRightBottom.Height());
			g.FillEllipse(&br, rcRightTop.left, rcRightTop.top, rcRightTop.Width(), rcRightTop.Height());
			g.FillEllipse(&br, rcLeftTop.left, rcLeftTop.top, rcLeftTop.Width(), rcLeftTop.Height());

			CSkinMgr::DrawLine(g, clrBg, 1, l + hw2, b, r - hw2, b);
			CSkinMgr::DrawLine(g, clrBg, 1, r, b - hw2, r, t + hw2);
			CSkinMgr::DrawLine(g, clrBg, 1, l + hw2, t, r - hw2, t);
			CSkinMgr::DrawLine(g, clrBg, 1, l, b - hw2, l, t + hw2);

		}
		else {
			CSkinMgr::DrawLine(g, clrBg, 1, l, b, r, b);
			CSkinMgr::DrawLine(g, clrBg, 1, r, b, r, t);
			CSkinMgr::DrawLine(g, clrBg, 1, l, t, r, t);
			CSkinMgr::DrawLine(g, clrBg, 1, l, b, l, t);
		}
		
		
	}
}

static void _GetCropControlRects(const CRect& rcBox, CRect& rcTL, CRect& rcLT, CRect& rcLB, CRect& rcBL,
	CRect& rcBR, CRect& rcRB, CRect& rcRT, CRect& rcTR, CRect& rcL, CRect& rcB, CRect& rcR, CRect& rcT)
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

	CRect rcInner = rcBox;
	rcInner.DeflateRect(w2, w2);
	rcL.SetRect(rcBox.left, rcInner.top, rcInner.left, rcInner.bottom);
	rcB.SetRect(rcInner.left, rcInner.bottom, rcInner.right, rcBox.bottom);
	rcR.SetRect(rcInner.right, rcInner.top, rcBox.right, rcInner.bottom);
	rcT.SetRect(rcInner.left, rcBox.top, rcInner.right, rcInner.top);
}
static void _DrawDropControlRects(const CRect& rcImgBox, CDC* pDC)
{
	Color clr = CSkinMgr::Get()->m_clrEditingBound;
	COLORREF clrBorder = clr.ToCOLORREF();
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, clrBorder);
	CPen* pOldPen = (CPen*)pDC->SelectObject(&pen);
	pDC->MoveTo(rcImgBox.left, rcImgBox.bottom);
	pDC->LineTo(rcImgBox.right, rcImgBox.bottom);
	pDC->LineTo(rcImgBox.right, rcImgBox.top);
	pDC->LineTo(rcImgBox.left, rcImgBox.top);
	pDC->LineTo(rcImgBox.left, rcImgBox.bottom);
	pDC->SelectObject(pOldPen);
	pen.DeleteObject();

	CRect rcTL; CRect rcLT; CRect rcLB; CRect rcBL;
	CRect rcBR; CRect rcRB; CRect rcRT; CRect rcTR;
	CRect rcL, rcB, rcR, rcT;
	_GetCropControlRects(rcImgBox, rcTL, rcLT, rcLB, rcBL, rcBR, rcRB, rcRT, rcTR, rcL, rcB, rcR, rcT);
	CRect* arr[] = { &rcTL, &rcLT, &rcLB, &rcBL, &rcBR, &rcRB, &rcRT, &rcTR };
	int nRects = sizeof(arr) / sizeof(CRect*);
	for (int i = 0; i < nRects; i++) {
		CRect* pRect = arr[i];
		pDC->FillSolidRect(pRect, clrBorder);
	}

}

BOOL CAmdEdt_ImgObjHandler::PtInObjEditRect(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CPoint& point)
{
	
	PDSDK_FloatRect rcBBox;
	pObj->GetBBox(&rcBBox);
	CRect rcWin;
	pPageView->PDFToView(rcBBox, rcWin);
	CRect rcInner = rcWin;


	if (rcWin.PtInRect(point)) {
		return TRUE;
	}
	else {
		if (m_bCroping) {
			CRect rcTL; CRect rcLT; CRect rcLB; CRect rcBL;
			CRect rcBR; CRect rcRB; CRect rcRT; CRect rcTR;
			CRect rcL, rcB, rcR, rcT;
			_GetCropControlRects(rcWin, rcTL, rcLT, rcLB, rcBL, rcBR, rcRB, rcRT, rcTR, rcL, rcB, rcR, rcT);
			CRect* arr[] = { &rcTL, &rcLT, &rcLB, &rcBL, &rcBR, &rcRB, &rcRT, &rcTR, &rcL, &rcB, &rcR, &rcT };
			int nRects = sizeof(arr) / sizeof(CRect*);
			for (int i = 0; i < nRects; i++) {
				CRect* pRect = arr[i];
				if (pRect->PtInRect(point)) {
					return TRUE;
				}
			}
		}
		else {
			CRect rcLeftBottom; CRect rcBottomMid; CRect rcRightBottom;
			CRect rcRightMid; CRect rcRightTop; CRect rcTopMid;
			CRect rcLeftTop; CRect rcLeftMid;

			
			_GetParaControlRects(rcWin, rcLeftBottom, rcBottomMid, rcRightBottom, rcRightMid, rcRightTop, rcTopMid, rcLeftTop, rcLeftMid);
			CRect* pRects[8] = { &rcLeftBottom, &rcBottomMid, &rcRightBottom, &rcRightMid,
			&rcRightTop, &rcTopMid, &rcLeftTop,  &rcLeftMid };
			for (int i = 0; i < 8; i++) {
				if (pRects[i]->PtInRect(point)) {
					return TRUE;
				}
			}

			CRect rcOut = rcInner;
			rcOut.InflateRect(DRAGE_OBJ_SIZE + INNER_SPACE, DRAGE_OBJ_SIZE + INNER_SPACE);
			if (rcOut.PtInRect(point) && !rcInner.PtInRect(point)) {
				return TRUE;
			}
			else if (rcInner.PtInRect(point)) {
				return TRUE;
			}
		}
	}
	return FALSE;
}

static void _DrawCropingRect(const CRect& rcCrop, CDC* pDC) {
	Color clr = CSkinMgr::Get()->m_clrEditObjBound;
	COLORREF clrBorder = clr.ToCOLORREF();
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, clrBorder);
	CPen* pOldPen = (CPen*)pDC->SelectObject(&pen);
	pDC->MoveTo(rcCrop.left, rcCrop.bottom);
	pDC->LineTo(rcCrop.right, rcCrop.bottom);
	pDC->LineTo(rcCrop.right, rcCrop.top);
	pDC->LineTo(rcCrop.left, rcCrop.top);
	pDC->LineTo(rcCrop.left, rcCrop.bottom);
	pDC->SelectObject(pOldPen);
	pen.DeleteObject();
}

void CAmdEdt_ImgObjHandler::Object_OnDraw(IPDF_PageObject* pPageObj, iAmdEdt_PageView* pPageView, CDC* pDC)
{
	
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcWin;
	pPageView->PDFToView(rcBBox, rcWin);

	
	if (pPageView->IsPageObjSelected(pPageObj)) {
		if (m_bCroping) {
			_DrawDropControlRects(rcWin, pDC);

			if (!m_rcCroping.IsRectEmpty()) {
				_DrawCropingRect(m_rcCroping, pDC);
			}
		}
		else {
			_DrawParaBound(rcWin, TRUE, FALSE, FALSE, pDC->GetSafeHdc());
		}
		
	}
	else{
	
		_DrawParaBound(rcWin, FALSE, TRUE, FALSE, pDC->GetSafeHdc());
	}


}
static int _GetMovingType(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CPoint& point)
{
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcWin;
	pPageView->PDFToView(rcBBox, rcWin);
	CRect rcImg = rcWin;
	
	

	CRect rcLeftBottom; CRect rcBottomMid; CRect rcRightBottom;
	CRect rcRightMid; CRect rcRightTop; CRect rcTopMid;
	CRect rcLeftTop; CRect rcLeftMid;
	_GetParaControlRects(rcWin, rcLeftBottom, rcBottomMid, rcRightBottom, rcRightMid, rcRightTop, rcTopMid, rcLeftTop, rcLeftMid);
	CRect* pRects[8] = { &rcLeftTop,  &rcLeftMid, &rcLeftBottom, &rcBottomMid, &rcRightBottom, &rcRightMid,
		&rcRightTop, &rcTopMid };
	for (int i = 0; i < 8; i++) {
		if (pRects[i]->PtInRect(point)) {
			return i + 2;
		}
	}
	CRect rcOut = rcImg;
	CRect rcInner = rcImg;
	rcInner.DeflateRect(DRAGE_OBJ_SIZE + INNER_SPACE, DRAGE_OBJ_SIZE + INNER_SPACE);
	if (rcOut.PtInRect(point) && !rcInner.PtInRect(point)) {
		
		if (point.y > rcInner.top && point.y < rcInner.bottom) {
			if (point.x < rcInner.left && point.x >= rcOut.left) {
				return ANNOT_MOVINGTYPE_LEFTCENTER;
			}
			else if (point.x > rcInner.right && point.x <= rcOut.right) {
				return ANNOT_MOVINGTYPE_RIGHTCENTER;
			}
			else {
				return ANNOT_MOVINGTYPE_MOVING;
			}
		}
		if (point.x > rcInner.left && point.x < rcInner.right) {
			if (point.y < rcInner.top && point.y >= rcOut.top) {
				return ANNOT_MOVINGTYPE_TOPCENTER;
			}
			else if (point.y > rcInner.bottom && point.y <= rcOut.bottom) {
				return ANNOT_MOVINGTYPE_BOTTOMCENTER;
			}
			else {
				return ANNOT_MOVINGTYPE_MOVING;
			}
		}

		int n = DRAGE_OBJ_SIZE + INNER_SPACE;
		CRect rcLT(rcOut.left, rcOut.top, rcOut.left + n, rcOut.top + n);
		CRect rcLB(rcOut.left, rcOut.bottom - n, rcOut.left + n, rcOut.bottom);
		CRect rcRB(rcOut.right - n, rcOut.bottom - n, rcOut.right, rcOut.bottom);
		CRect rcRT(rcOut.right - n, rcOut.top, rcOut.right, rcOut.top + n);

		CRect* pCorners[] = { &rcLT, &rcLB , &rcRB , &rcRT };
		int uFlags[] = { ANNOT_MOVINGTYPE_LEFTTOP, ANNOT_MOVINGTYPE_LEFTBOTTOM, ANNOT_MOVINGTYPE_RIGHTBOTTOM, ANNOT_MOVINGTYPE_RIGHTTOP };
		for (int i = 0; i < sizeof(pCorners) / sizeof(CRect*); i++) {
			if (pCorners[i]->PtInRect(point)) {
				return uFlags[i];
			}
		}
	}
	else if (rcInner.PtInRect(point)) {
		return ANNOT_MOVINGTYPE_MOVING;
	}
	return ANNOT_MOVINGTYPE_NONE;

}
static void _AdjustDragType(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bCroping, const CPoint& point) {
	if (bCroping) {
		pPageView->SetCurDraggingType(IMGOBJ_CROPING_NONE);
		PDSDK_FloatRect rcBBox;
		pPageObj->GetBBox(&rcBBox);
		CRect rcWin;
		pPageView->PDFToView(rcBBox, rcWin);
		CRect rcTL; CRect rcLT; CRect rcLB; CRect rcBL;
		CRect rcBR; CRect rcRB; CRect rcRT; CRect rcTR;
		CRect rcL; CRect rcB; CRect rcR; CRect rcT;
		_GetCropControlRects(rcWin, rcTL, rcLT, rcLB, rcBL, rcBR, rcRB, rcRT, rcTR, rcL, rcB, rcR, rcT);
		CRect* arr[] = { &rcTL, &rcLT, &rcLB, &rcBL, &rcBR, &rcRB, &rcRT, &rcTR, &rcL, &rcB, &rcR, &rcT };
		int nTypes[] = { IMGOBJ_CROPING_LEFTTOP,IMGOBJ_CROPING_LEFTTOP, IMGOBJ_CROPING_LEFTBOTTOM,IMGOBJ_CROPING_LEFTBOTTOM,
		IMGOBJ_CROPING_RIGHTBOTTOM, IMGOBJ_CROPING_RIGHTBOTTOM, IMGOBJ_CROPING_RIGHTTOP,IMGOBJ_CROPING_RIGHTTOP,  
		IMGOBJ_CROPING_LEFT, IMGOBJ_CROPING_BOTTOM, IMGOBJ_CROPING_RIGHT, IMGOBJ_CROPING_TOP };
		int nType = IMGOBJ_CROPING_NONE;
		int nRects = sizeof(arr) / sizeof(CRect*);
		for (int i = 0; i < nRects; i++) {
			CRect* pRect = arr[i];
			if (pRect->PtInRect(point)) {
				nType = nTypes[i];
				break;
			}
		}
		if (IMGOBJ_CROPING_NONE == nType) {
			CRect rcLT; CRect rcLB, rcRB, rcRT;
			rcLT.UnionRect(rcTL, rcLT);
			rcLB.UnionRect(rcLB, rcBL);
			rcRB.UnionRect(rcBR, rcRB);
			rcRT.UnionRect(rcRT, rcTR);
			CRect* cns[] = { &rcLT, &rcLB, &rcRB, &rcRT };
			int nCornerTypes[] = { IMGOBJ_CROPING_LEFTTOP,  IMGOBJ_CROPING_LEFTBOTTOM, IMGOBJ_CROPING_RIGHTBOTTOM, IMGOBJ_CROPING_RIGHTTOP };
			for (int i = 0; i < sizeof(cns) / sizeof(CRect*); i++) {
				if (cns[i]->PtInRect(point)) {
					nType = nCornerTypes[i];
						break;
				}
			}
		}
		if (nType > 0) {
			pPageView->SetCurDraggingType(nType);
		}
	}
	else {
		int nDragType = _GetMovingType(pPageView, pPageObj, point);
		if (nDragType > 0) {
			pPageView->SetCurDraggingType(nDragType);
		}
	}
}

void CAmdEdt_ImgObjHandler::Object_OnMouseEnter(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj){}
void CAmdEdt_ImgObjHandler::Object_OnMouseExit(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj){}

static void _SetCursor(BOOL bCroping, iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CPoint& point) {
	
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcWin;
	pPageView->PDFToView(rcBBox, rcWin);
	CRect rcInner = rcWin;


	if (bCroping) {
		CRect rcTL; CRect rcLT; CRect rcLB; CRect rcBL;
		CRect rcBR; CRect rcRB; CRect rcRT; CRect rcTR;
		CRect rcL, rcB, rcR, rcT;
		_GetCropControlRects(rcWin, rcTL, rcLT, rcLB, rcBL, rcBR, rcRB, rcRT, rcTR, rcL, rcB, rcR, rcT);
		CRect* arr[] = { &rcTL, &rcLT, &rcLB, &rcBL, &rcBR, &rcRB, &rcRT, &rcTR, &rcL, &rcB, &rcR, &rcT };
		LPWSTR types[] = { IDC_SIZENWSE,IDC_SIZENWSE, IDC_SIZENESW,IDC_SIZENESW, IDC_SIZENWSE, IDC_SIZENWSE, IDC_SIZENESW,IDC_SIZENESW,
		IDC_SIZEWE,  IDC_SIZENS, IDC_SIZEWE, IDC_SIZENS };
		LPWSTR type = IDC_ARROW;
		int nRects = sizeof(arr) / sizeof(CRect*);
		for (int i = 0; i < nRects; i++) {
			CRect* pRect = arr[i];
			if (pRect->PtInRect(point)) {
				type = types[i];
				::SetCursor(::LoadCursor(NULL, type));
				return;
			}
		}
		return;
	}
	else {
		LPWSTR type = IDC_ARROW;
		int nType = _GetMovingType(pPageView, pPageObj, point);
		LPWSTR types[10] = { IDC_ARROW, IDC_SIZEALL, IDC_SIZENWSE, IDC_SIZEWE, IDC_SIZENESW, IDC_SIZENS, IDC_SIZENWSE,IDC_SIZEWE, IDC_SIZENESW, IDC_SIZENS };
		
		::SetCursor(::LoadCursor(NULL, types[nType]));
	}

	




}


BOOL CAmdEdt_ImgObjHandler::Object_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageObj) {
		CloseImgPane();
		return TRUE;
	}
	m_ptLBtnDown = point;
	m_bLBtnDown = TRUE;
	int nDragType = _GetMovingType(pPageView, pPageObj, point);
	if (ANNOT_MOVINGTYPE_NONE != nDragType) {
		CloseImgPane();
	}
	_SetCursor(m_bCroping, pPageView, pPageObj, point);
	
	_AdjustDragType(pPageView, pPageObj, m_bCroping, point);
	
	
	if (pPageView->IsPageObjSelected(pPageObj)) {
		return TRUE;
	}
	else {
		CAmdEdt_PageObjHandlerParam* pOldSelObj = NULL;
		int nSels = pPageView->GetDocument()->GetSelectionCount();
		if (nSels > 0) {
			iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
			if (pObj) {
				pPageView->GetDocument()->RemoveSelection(pObj);
			}
		}
		
		CAmdEdt_PageObjHandlerParam param(pPageObj, pPageView);
		pPageView->GetDocument()->AddSelection(&param);
		pPageView->GetContainView()->InvalidateView();
		return TRUE;
	}
	return FALSE;
}
BOOL CAmdEdt_ImgObjHandler::Object_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point)
{
	ShowImgPane(pPageView, pPageObj, point);
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0, 0);
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
		if (pObj && 0 == pObj->GetSelectionType().CompareNoCase("ImgObj")) {
			if (pPageObj == pObj->GetPrivate()) {
				_SetCursor(m_bCroping, pPageView, pPageObj, point);
			}
		}
	}
	
	return TRUE;
}
BOOL CAmdEdt_ImgObjHandler::Object_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) { return TRUE; }
BOOL CAmdEdt_ImgObjHandler::Object_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point)
{
	IPDF_PageObject* pOldObj = pPageView->GetCurMouseOveringObj();
	if (pOldObj != pPageObj) {
		pPageView->SetCurMouseOveringObj(pPageObj);
		pPageView->GetContainView()->InvalidateView();
	}
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {

		iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
		if (pObj && 0 == pObj->GetSelectionType().CompareNoCase("ImgObj")) {
			if (pPageObj == pObj->GetPrivate()) {
				_SetCursor(m_bCroping, pPageView, pPageObj, point);
			}
			else {
				HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
				::SetCursor(hCursor);
				::DestroyCursor(hCursor);
			}
		}
	}
	else {
	
	
	
	}
	return TRUE;
}
BOOL CAmdEdt_ImgObjHandler::Object_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, short zDelta, const CPoint& point)
{
	CloseImgPane();
	return FALSE;
}
BOOL CAmdEdt_ImgObjHandler::Object_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point)
{
	CloseImgPane();
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
		if (pObj) {
			pPageView->GetDocument()->RemoveSelection(pObj);
		}
	}

	CAmdEdt_PageObjHandlerParam param(pPageObj, pPageView);
	pPageView->GetDocument()->AddSelection(&param);
	pPageView->GetContainView()->SetDemoImgObj(pPageView, pPageObj, TRUE);
	pPageView->GetContainView()->InvalidateView();
	return TRUE;
}
BOOL CAmdEdt_ImgObjHandler::Object_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point)
{
	
	
	return TRUE;
}
void CAmdEdt_ImgObjHandler::OnRotateLeft(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	RotateImg(pPageObj, pPageView, 90);
}
void CAmdEdt_ImgObjHandler::OnRotateRight(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	RotateImg(pPageObj, pPageView, -90);
}
void CAmdEdt_ImgObjHandler::OnCrop(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	CropImg(pPageObj, pPageView);
}
void CAmdEdt_ImgObjHandler::OnExport(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	CFileDialog dlg(FALSE, L"Image File(*.jpg)|*.jpg", L"ExportImg.jpg",
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, L"Jpg Files(*.jpg)|*.jpg|Png Files(*.png)|*.png|Bitmap Files(*.bmp)|*.bmp|All Files (*.*)|*.*||");
	if (IDOK == dlg.DoModal()) {
		CString csJpg = dlg.GetPathName();
		Export(pPageObj, pPageView, csJpg);
		CString csPath;
		int nPos = csJpg.ReverseFind(L'.');
		if (nPos > 0) {
			CString csParam(L"/select,");
			csParam += csJpg;
			if (!csJpg.IsEmpty()) {
				ShellExecute(NULL, L"open", L"explorer.exe", csParam, NULL, SW_SHOWNORMAL);

			}
			
		}

	}
}
void CAmdEdt_ImgObjHandler::OnReplace(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	CFileDialog dlg(TRUE, L"Image File(*.jpg)|*.jpg", NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, L"Jpg Files(*.jpg)|*.jpg|Png Files(*.png)|*.png|Bitmap Files(*.bmp)|*.bmp|All Files (*.*)|*.*||");
	if (IDOK == dlg.DoModal()) {
		CString csJpg = dlg.GetPathName();
		IPDF_PageObject* pImgObj = ReplaceImg(pPageObj, pPageView, csJpg);
		pPageView->GetContainView()->SetDemoImgObj(pPageView, pImgObj, TRUE);
	}
}
void CAmdEdt_ImgObjHandler::OnDelete(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	Delete(pPageObj, pPageView);
	pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, TRUE);
}
void CAmdEdt_ImgObjHandler::OnCut(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{

}
void CAmdEdt_ImgObjHandler::OnCopy(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	
}
void CAmdEdt_ImgObjHandler::OnSendtoBack(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	
	int iObj = pPageView->GetPDPage()->GetZOrder(pPageObj);
	
	if (0 == pPageObj->GetObjID()) {
		int nID = pPageView->GenerateObjID();
		pPageObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_TopBack* pUndoItem = new CAmdEdt_PageObjUndo_TopBack(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pPageObj);

	
	pPageView->GetPDPage()->SendObjToBack(pPageObj);

	pUndoItem->m_nBackOrTop = _SEND_BACK_IMG;
	pUndoItem->m_iCurObjIndex = 0;
	pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

	pPageView->GetContainView()->SetPDFContentChanged();
	pPageView->GetContainView()->InvalidateView();
	pPageView->GetDocument()->SetChanged(TRUE);

	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
}
void CAmdEdt_ImgObjHandler::OnBringtoTop(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj)
{
	
	int iObj = pPageView->GetPDPage()->GetZOrder(pPageObj);
	
	if (0 == pPageObj->GetObjID()) {
		int nID = pPageView->GenerateObjID();
		pPageObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_TopBack* pUndoItem = new CAmdEdt_PageObjUndo_TopBack(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pPageObj);

	pPageView->GetPDPage()->BringObjToFront(pPageObj);

	pUndoItem->m_nBackOrTop = _BRING_TOP_IMG;
	pUndoItem->m_iCurObjIndex = pPageView->GetPDPage()->CountPageObjects() - 1;
	pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

	pPageView->GetContainView()->SetPDFContentChanged();
	pPageView->GetContainView()->InvalidateView();
	pPageView->GetDocument()->SetChanged(TRUE);

	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
}

BOOL CAmdEdt_ImgObjHandler::Object_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
BOOL CAmdEdt_ImgObjHandler::Object_OnKeyDown(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags)
{
	IPDF_PageObject* pSelObj = NULL;
	if (selData &&
		(0 == selData->GetSelectionType().CompareNoCase("ImgObj"))) {

		pSelObj = (IPDF_PageObject*)selData->GetPrivate();
	}
	if (!pSelObj) {
		return FALSE;
	}

	
	int iObj = pPageView->GetPDPage()->GetZOrder(pSelObj);
	
	if (0 == pSelObj->GetObjID()) {
		int nID = pPageView->GenerateObjID();
		pSelObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_Move* pUndoItem = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pSelObj);
BOOL bModify = FALSE;
	switch (nKeyCode) {
	case VK_UP:
	{
		pSelObj->Offset(0.f, 1.f);
		bModify = TRUE;
	}
	break;
	case VK_DOWN:
	case VK_PRIOR:
	case VK_NEXT:
	{
		
		pSelObj->Offset(0.f, -1.f);
		bModify = TRUE;
	}
	break;
	case VK_LEFT:
	{
		pSelObj->Offset(-1.f, 0);
		bModify = TRUE;
	}
	break;
	case VK_RIGHT:
	{
		pSelObj->Offset(1.f, 0);
		bModify = TRUE;
	}
	break;
	case VK_DELETE:
	{
		Delete(pSelObj, pPageView);
		pUndoItem->Release();
		return TRUE;
	}
	break;
	default:
		break;
	}
	if (bModify) {
		pUndoItem->CloneCurObj(pSelObj);
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

		pPageView->GetContainView()->SetViewContentChanged();
		pPageView->GetContainView()->InvalidateView();

		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
	}
	else {
		pUndoItem->Release();
	}

	return TRUE;
}
BOOL CAmdEdt_ImgObjHandler::Object_OnKeyUp(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags)
{
	return FALSE;
}

void CAmdEdt_ImgObjHandler::Object_OnMoving(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin,
	const CPoint& ptOld, const CPoint& ptNew, BOOL bFirst)
{

	BOOL bShift = (HIBYTE(::GetKeyState(VK_SHIFT)) != 0);
	BOOL bFixed = m_bFixedWH;
	
	
	
	bShift |= bFixed;
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcObj;
	pPageView->PDFToView(rcBBox, rcObj);

	PDSDK_FloatPoint ptOrg_Doc;
	pPageView->ViewToPDF(ptOrigin, ptOrg_Doc);

	PDSDK_FloatPoint ptOld_Doc;
	pPageView->ViewToPDF(ptOld, ptOld_Doc);

	PDSDK_FloatPoint ptNew_Doc;
	pPageView->ViewToPDF(ptNew, ptNew_Doc);

	PDSDK_FloatPoint ptLast = ptOld_Doc;
	if (bFirst) {
		ptLast = ptOrg_Doc;
	}

	CRect rcPane;
	if (m_pContextPane) {
		m_pContextPane->GetWindowRect(&rcPane);
	}
	_SetCursor(m_bCroping, pPageView, pPageObj, ptOrigin);
	if (m_bCroping) {
		if (bFirst) {
			m_rcCroping = rcObj;
		}
		else {
		
			CRect rcLast = m_rcCroping;
			switch (nMovingType)
			{
			case IMGOBJ_CROPING_LEFTTOP:
				m_rcCroping = CRect(ptNew.x, ptNew.y, m_rcCroping.right, m_rcCroping.bottom);
				break;
			case IMGOBJ_CROPING_LEFTBOTTOM:
				m_rcCroping = CRect(ptNew.x, m_rcCroping.top, m_rcCroping.right, ptNew.y);
				break;
			case IMGOBJ_CROPING_RIGHTBOTTOM:
				m_rcCroping = CRect(m_rcCroping.left, m_rcCroping.top, ptNew.x, ptNew.y);
				break;
			case IMGOBJ_CROPING_RIGHTTOP:
				m_rcCroping = CRect(m_rcCroping.left, ptNew.y, ptNew.x, m_rcCroping.bottom);
				break;
			case IMGOBJ_CROPING_LEFT:
				m_rcCroping = CRect(ptNew.x, m_rcCroping.top, m_rcCroping.right, m_rcCroping.bottom);
				break;
			case IMGOBJ_CROPING_BOTTOM:
				m_rcCroping = CRect(m_rcCroping.left, m_rcCroping.top, m_rcCroping.right, ptNew.y);
				break;
			case IMGOBJ_CROPING_RIGHT:
				m_rcCroping = CRect(m_rcCroping.left, m_rcCroping.top, ptNew.x, m_rcCroping.bottom);
				break;
			case IMGOBJ_CROPING_TOP:
				m_rcCroping = CRect(m_rcCroping.left, ptNew.y, m_rcCroping.right, m_rcCroping.bottom);
				break;
			default:
				break;
			}
			rcLast.UnionRect(rcLast, m_rcCroping);
			rcLast.InflateRect(2, 2);
			pPageView->GetContainView()->InvalidateViewRect(rcLast.left, rcLast.top, rcLast.right, rcLast.bottom);

		}
	}
	else {
		
		if (NULL == m_pCurMovingUndo) {
			int iObj = pPageView->GetPDPage()->GetZOrder(pPageObj);
			
			if (0 == pPageObj->GetObjID()) {
				int nID = pPageView->GenerateObjID();
				pPageObj->SetObjID(nID);
			}
			m_pCurMovingUndo = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pPageObj);
			
			pPageView->GetDocument()->GetUndo()->AddItem(m_pCurMovingUndo);
		}
		
		if (nMovingType == ANNOT_MOVINGTYPE_MOVING) {
			float dx = 0.f;
			float dy = 0.f;
			dx = ptNew_Doc.x - ptLast.x;
			dy = ptNew_Doc.y - ptLast.y;
			pPageObj->Offset(dx, dy);
			
			if ((dx != 0 || dy != 0)
				&& m_pContextPane && m_pContextPane->IsWindowVisible()) {
				
				
				





















			}
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_LEFTTOP) {
			float dx = rcBBox.right - rcBBox.left;
			float dy = rcBBox.bottom - rcBBox.top;
			float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
			if (bShift) {
				fit_y = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.top;
			}
			PDSDK_FloatRect rcNew(ptNew_Doc.x, rcBBox.bottom, rcBBox.right, fit_y);
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();

			
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_LEFTCENTER) {
			PDSDK_FloatRect rcNew = rcBBox;
			rcNew.left = ptNew_Doc.x;
			if (bShift) {
				float dx = rcBBox.right - rcBBox.left;
				float dy = rcBBox.bottom - rcBBox.top;
				float top = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.top;
				dy = rcBBox.top - rcBBox.bottom;
				float bottom = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.bottom;
				float right = rcBBox.right - (ptNew_Doc.x - ptOld_Doc.x);
				rcNew = PDSDK_FloatRect(ptNew_Doc.x, bottom, right, top);
			}
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_LEFTBOTTOM) {
			float dx = rcBBox.right - rcBBox.left;
			float dy = rcBBox.top - rcBBox.bottom;
			float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
			if (bShift) {
				fit_y = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.bottom;
			}
			PDSDK_FloatRect rcNew(ptNew_Doc.x, fit_y, rcBBox.right, rcBBox.top);
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_BOTTOMCENTER) {
			PDSDK_FloatRect rcNew = rcBBox;
			rcNew.bottom = ptNew_Doc.y;
			if (bShift) {
				float dx = rcBBox.right - rcBBox.left;
				float dy = rcBBox.top - rcBBox.bottom;
				float left = (ptNew_Doc.y - rcBBox.bottom) / dy * dx + rcBBox.left;
				dy = rcBBox.bottom - rcBBox.top; 
				float right = (ptNew_Doc.y - rcBBox.top) / dy * dx + rcBBox.left;
				float top = rcBBox.top - (ptNew_Doc.y - ptOld_Doc.y);
				rcNew = PDSDK_FloatRect(left, ptNew_Doc.y, right, top);
			}
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_RIGHTBOTTOM) {
			float dx = rcBBox.right - rcBBox.left;
			float dy = rcBBox.bottom - rcBBox.top;
			float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
			if (bShift) {
				fit_y = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.top;
			}
			PDSDK_FloatRect rcNew(rcBBox.left, fit_y, ptNew_Doc.x, rcBBox.top);
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_RIGHTCENTER) {
			PDSDK_FloatRect rcNew = rcBBox;
			rcNew.right = ptNew_Doc.x;
			if (bShift) {
				float dx = rcBBox.right - rcBBox.left;
				float dy = rcBBox.bottom - rcBBox.top;
				float bottom = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.top;
				dy = rcBBox.top - rcBBox.bottom;
				float top = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.bottom;
				float left = rcBBox.left + (ptOld_Doc.x - ptNew_Doc.x);
				
				rcNew = PDSDK_FloatRect(left, bottom, ptNew_Doc.x, top);
			}
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_RIGHTTOP) {
			float dx = rcBBox.right - rcBBox.left;
			float dy = rcBBox.top - rcBBox.bottom;
			float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
			if (bShift) {
				fit_y = (ptNew_Doc.x - rcBBox.left) / dx * dy + rcBBox.bottom;
			}
			PDSDK_FloatRect rcNew(rcBBox.left, rcBBox.bottom, ptNew_Doc.x, fit_y);
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_TOPCENTER) {
			PDSDK_FloatRect rcNew = rcBBox;
			rcNew.top = ptNew_Doc.y;
			if (bShift) {
				float dx = rcBBox.right - rcBBox.left;
				float dy = rcBBox.bottom - rcBBox.top;
				float left = (ptNew_Doc.y - rcBBox.top) / dy * dx + rcBBox.left;
				dy = rcBBox.top - rcBBox.bottom;
				float right = (ptNew_Doc.y - rcBBox.bottom) / dy * dx + rcBBox.left;
				float bottom = rcBBox.bottom + (ptOld_Doc.y - ptNew_Doc.y);
				rcNew = PDSDK_FloatRect(left, bottom, right, ptNew_Doc.y);
			}
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pMatrix->MatchRect(&rcNew, &rcBBox);
			pPageObj->Transform(pMatrix);
			pMatrix->Release();
		}
		else if (nMovingType == ANNOT_MOVINGTYPE_ROATATE) {

		}

	
	
	
		
		
		pPageView->GetContainView()->SetViewContentChanged();
		pPageView->GetContainView()->InvalidateView();

		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
	}
	if (m_pContextPane && m_pContextPane->IsWindowEnabled()) {
		m_pContextPane->UpdateImgSize();
	}
}

void CAmdEdt_ImgObjHandler::Object_OnMoved(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj,
	int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
	if (m_bCroping) {
		PDSDK_FloatRect rcBBox;
		pPageObj->GetBBox(&rcBBox);
		CRect rcObj;
		pPageView->PDFToView(rcBBox, rcObj);
		if (!m_rcCroping.IsRectEmpty()) {
			
			int iObj = pPageView->GetPDPage()->GetZOrder(pPageObj);
			
			int nID = 0;
			if (0 == pPageObj->GetObjID()) {
				nID = pPageView->GenerateObjID();
				pPageObj->SetObjID(nID);
			}
			CAmdEdt_PageObjUndo_Move* pUndoItem = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pPageObj);
			pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

			PDSDK_FloatRect rcClip;
			pPageView->ViewToPDF(m_rcCroping, rcClip);
			pPageObj->GetImageObject()->SetClip(rcClip.left, rcClip.bottom, rcClip.right, rcClip.top);
			pPageView->GetContainView()->SetViewContentChanged();

			pUndoItem->CloneCurObj(pPageObj);
		}

		m_bCroping = FALSE;
		m_rcCroping.SetRectEmpty();
		pPageView->SetCurDraggingType(IMGOBJ_CROPING_NONE);
		pPageView->GetContainView()->InvalidateView();

		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
	}
	else {
		if (m_pCurMovingUndo) {
			m_pCurMovingUndo->CloneCurObj(pPageObj);
			m_pCurMovingUndo = NULL;
		}
		
		pPageView->SetCurDraggingType(ANNOT_MOVINGTYPE_NONE);
	}
	
	pPageView->GetDocument()->SetChanged(TRUE);
	pPageView->GetContainView()->InvalidateView();

	if (m_pContextPane && m_pContextPane->IsWindowVisible()) {
		CloseImgPane();
	}
	ShowImgPane(pPageView, pPageObj, ptNew);
	
}
void CAmdEdt_ImgObjHandler::ShowImgPane(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CPoint& point)
{
	
	iAmdEdt_PageContainView* pContainView = pPageView->GetContainView();
	if (NULL == pContainView) {
		return;
	}
	if (NULL == m_pContextPane) {
		m_pContextPane = new CEditImgPane(pContainView->GetWnd());
		m_pContextPane->SetFixedWH(m_bFixedWH);
		m_pContextPane->Init(pPageView, pPageObj);
		m_pContextPane->Create(IDD_EDITIMG_PANE);
		
	}
	else {
		m_pContextPane->Init(pPageView, pPageObj);
		m_pContextPane->UpdateImgSize();
	}
	
	CRect rcPane;
	m_pContextPane->GetWindowRect(&rcPane);
	CRect rcClient;
	pContainView->GetWnd()->GetClientRect(&rcClient);
	PDSDK_FloatRect rc;
	pPageObj->GetBBox(&rc);
	CRect rcObj;
	pPageView->PDFToView(rc, rcObj);
	CRect rcNew = PlacePaneNearSelection(rcObj, point, rcPane.Size(), rcClient, 6);
	pContainView->View_ClientToScreen(rcNew);
	m_pContextPane->MoveWindow(rcNew);
	m_pContextPane->ShowWindow(SW_SHOW);
	m_pContextPane->UpdateWindow();
}
void CAmdEdt_ImgObjHandler::DetachImgPane()
{
	if (m_pContextPane) {
		m_pContextPane->ClearObj();
		m_pContextPane->ShowWindow(SW_HIDE);
	}
}
void CAmdEdt_ImgObjHandler::CloseImgPane()
{
	if (m_pContextPane) {
		m_pContextPane->DestroyWindow();
		delete m_pContextPane;
		m_pContextPane = NULL;
	}
}


CAmdEdt_PathObjHandler::CAmdEdt_PathObjHandler() 
{
	m_bLBtnDown = FALSE;
	m_pCurMovingUndo = NULL;
}
CAmdEdt_PathObjHandler::~CAmdEdt_PathObjHandler() {}

int CAmdEdt_PathObjHandler::GetObjType()
{
	return PAGEOBJ_PATH;
}
void CAmdEdt_PathObjHandler::Delete(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView)
{
	pPageView->GetDocument()->ClearSelection();
	pPageView->SetCurMouseOveringObj(NULL);
	pPageView->GetContainView()->SetDemoImgObj(pPageView, NULL, FALSE);

	
	int iObj = pPageView->GetPDPage()->GetZOrder(pObj);
	
	if (0 == pObj->GetObjID()) {
		int nID = pPageView->GenerateObjID();
		pObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_Delete* pUndoItem = new CAmdEdt_PageObjUndo_Delete(pPageView->GetDocument(),
		pPageView->GetPageViewIndex(), iObj, pObj);
	pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

	if (pPageView->GetCurMouseOveringObj() == pObj) {
		pPageView->SetCurMouseOveringObj(NULL);
	}

	pPageView->GetPDPage()->DeletePageObject(pObj);
	pPageView->GetContainView()->SetPDFContentChanged();
	pPageView->GetContainView()->InvalidateView();
	pPageView->GetDocument()->SetChanged(TRUE);

	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);

}
BOOL CAmdEdt_PathObjHandler::CanAnswer(IPDF_PageObject* pObj)
{
	return NULL != pObj->GetPathObject();
}
void CAmdEdt_PathObjHandler::Object_OnDraw(IPDF_PageObject* pPageObj, iAmdEdt_PageView* pPageView, CDC* pDC) 
{
	
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcWin;
	pPageView->PDFToView(rcBBox, rcWin);

	
	if (pPageView->IsPageObjSelected(pPageObj)) {
		
		_DrawParaBound(rcWin, TRUE, FALSE, FALSE, pDC->GetSafeHdc());
	}
	else {
	
		_DrawParaBound(rcWin, FALSE, TRUE, FALSE, pDC->GetSafeHdc());
	}
}

void CAmdEdt_PathObjHandler::Object_OnMouseEnter(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj) {}
void CAmdEdt_PathObjHandler::Object_OnMouseExit(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj) {}

static void _SetPathCursor(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, const CPoint& point)
{
	
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcWin;
	pPageView->PDFToView(rcBBox, rcWin);
	rcWin.InflateRect(2, 2);
	if (rcWin.PtInRect(point)) {
		HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
		::SetCursor(hCursor);
		::DestroyCursor(hCursor);
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}
}

BOOL CAmdEdt_PathObjHandler::Object_OnLButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) 
{ 
	m_ptLBtnDown = point;
	m_bLBtnDown = TRUE;

	_SetPathCursor(pPageView, pPageObj, point);
	
	
	
	_AdjustDragType(pPageView, pPageObj, FALSE, point);

	if (pPageView->IsPageObjSelected(pPageObj)) {
		return TRUE;
	}
	else {
		
		int nSels = pPageView->GetDocument()->GetSelectionCount();
		if (nSels > 0) {
			iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
			if (pObj) {
				pPageView->GetDocument()->RemoveSelection(pObj);
			}
		}
		
		CAmdEdt_PageObjHandlerParam param(pPageObj, pPageView);
		pPageView->GetDocument()->AddSelection(&param);
		
		pPageView->GetContainView()->InvalidateView();
		return TRUE;
	}
	return FALSE;
}
BOOL CAmdEdt_PathObjHandler::Object_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) 
{ 
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0, 0);
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
		if (pObj && 0 == pObj->GetSelectionType().CompareNoCase("PathObj")) {
			if (pPageObj == pObj->GetPrivate()) {
				_SetPathCursor(pPageView, pPageObj, point);
			}
		}
	}
	return FALSE; 
}
BOOL CAmdEdt_PathObjHandler::Object_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) 
{ 
	return FALSE; 
}
BOOL CAmdEdt_PathObjHandler::Object_OnMouseMove(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) 
{ 
	IPDF_PageObject* pOldObj = pPageView->GetCurMouseOveringObj();
	if (pOldObj != pPageObj) {
		pPageView->SetCurMouseOveringObj(pPageObj);
		pPageView->GetContainView()->InvalidateView();
	}
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
		if (pObj && 0 == pObj->GetSelectionType().CompareNoCase("PathObj")) {
			if (pPageObj == pObj->GetPrivate()) {
				_SetPathCursor(pPageView, pPageObj, point);
			}
		}
	}
	else {
		HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
		::SetCursor(hCursor);
		::DestroyCursor(hCursor);
	}
	return TRUE;
}
BOOL CAmdEdt_PathObjHandler::Object_OnMouseWheel(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, short zDelta, const CPoint& point) { return FALSE; }
BOOL CAmdEdt_PathObjHandler::Object_OnRButtonDown(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) 
{ 
	
	int nSels = pPageView->GetDocument()->GetSelectionCount();
	if (nSels > 0) {
		iAmdEdt_HandlerParam* pObj = pPageView->GetDocument()->GetSelection(0);
		if (pObj) {
			pPageView->GetDocument()->RemoveSelection(pObj);
		}
	}

	CAmdEdt_PageObjHandlerParam param(pPageObj, pPageView);
	pPageView->GetDocument()->AddSelection(&param);
	pPageView->GetContainView()->InvalidateView();
	return TRUE; 
}
BOOL CAmdEdt_PathObjHandler::Object_OnRButtonUp(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) 
{ 
	return FALSE; 
}
BOOL CAmdEdt_PathObjHandler::Object_OnRButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, UINT nFlags, const CPoint& point) 
{
	return FALSE; 
}
BOOL CAmdEdt_PathObjHandler::Object_OnKeyDown(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags) 
{ 
	IPDF_PageObject* pSelObj = NULL;
	if (selData &&
		(0 == selData->GetSelectionType().CompareNoCase("PathObj"))) {

		pSelObj = (IPDF_PageObject*)selData->GetPrivate();
	}
	if (!pSelObj) {
		return FALSE;
	}
	
	int iObj = pPageView->GetPDPage()->GetZOrder(pSelObj);
	
	if (0 == pSelObj->GetObjID()) {
		int nID = pPageView->GenerateObjID();
		pSelObj->SetObjID(nID);
	}
	CAmdEdt_PageObjUndo_Move* pUndoItem = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pSelObj);

BOOL bModify = FALSE;
	switch (nKeyCode) {
	case VK_UP:
	{
		pSelObj->Offset(0.f, 1.f);
		bModify = TRUE;
	}
	break;
	case VK_DOWN:
	case VK_PRIOR:
	case VK_NEXT:
	{
		
		pSelObj->Offset(0.f, -1.f);
		bModify = TRUE;
	}
	break;
	case VK_LEFT:
	{
		pSelObj->Offset(-1.f, 0);
		bModify = TRUE;
	}
	break;
	case VK_RIGHT:
	{
		pSelObj->Offset(1.f, 0);
		bModify = TRUE;
	}
	break;
	case VK_DELETE:
	{
		
		Delete(pSelObj, pPageView);
		pUndoItem->Release();
		return TRUE;
	}
	break;
	default:
		break;
	}
	if (bModify) {
		pUndoItem->CloneCurObj(pSelObj);
		pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);

		pPageView->GetContainView()->SetViewContentChanged();
		pPageView->GetContainView()->InvalidateView();


		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
	}
	else {
		pUndoItem->Release();
	}

	return TRUE;
}
BOOL CAmdEdt_PathObjHandler::Object_OnKeyUp(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* selData, UINT nKeyCode, UINT nFlags) 
{ 
	return FALSE;
}

void CAmdEdt_PathObjHandler::Object_OnMoving(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, int nMovingType, const CPoint& ptOrigin,
	const CPoint& ptOld, const CPoint& ptNew, BOOL bFirst)
{
	PDSDK_FloatRect rcBBox;
	pPageObj->GetBBox(&rcBBox);
	CRect rcObj;
	pPageView->PDFToView(rcBBox, rcObj);

	PDSDK_FloatPoint ptOrg_Doc;
	pPageView->ViewToPDF(ptOrigin, ptOrg_Doc);

	PDSDK_FloatPoint ptOld_Doc;
	pPageView->ViewToPDF(ptOld, ptOld_Doc);

	PDSDK_FloatPoint ptNew_Doc;
	pPageView->ViewToPDF(ptNew, ptNew_Doc);

	PDSDK_FloatPoint ptLast = ptOld_Doc;
	if (bFirst) {
		ptLast = ptOrg_Doc;
	}

	
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_SELECTANNOT));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);
	if (nMovingType == ANNOT_MOVINGTYPE_MOVING) {
		
		if (NULL == m_pCurMovingUndo) {
			int iObj = pPageView->GetPDPage()->GetZOrder(pPageObj);
			
			if (0 == pPageObj->GetObjID()) {
				int nID = pPageView->GenerateObjID();
				pPageObj->SetObjID(nID);
			}
			m_pCurMovingUndo = new CAmdEdt_PageObjUndo_Move(pPageView->GetDocument(), pPageView->GetPageViewIndex(), iObj, pPageObj);
			
			pPageView->GetDocument()->GetUndo()->AddItem(m_pCurMovingUndo);
		}

		float dx = 0.f;
		float dy = 0.f;
		dx = ptNew_Doc.x - ptLast.x;
		dy = ptNew_Doc.y - ptLast.y;
		pPageObj->Offset(dx, dy);
		
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_LEFTTOP) {
		float dx = rcBBox.right - rcBBox.left;
		float dy = rcBBox.bottom - rcBBox.top;
		float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
		PDSDK_FloatRect rcNew(ptNew_Doc.x, rcBBox.bottom, rcBBox.right, fit_y);
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();

	}
	else if (nMovingType == ANNOT_MOVINGTYPE_LEFTCENTER) {
		PDSDK_FloatRect rcNew = rcBBox;
		rcNew.left = ptNew_Doc.x;
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_LEFTBOTTOM) {
		float dx = rcBBox.right - rcBBox.left;
		float dy = rcBBox.top - rcBBox.bottom;
		float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
		
		PDSDK_FloatRect rcNew(ptNew_Doc.x, fit_y, rcBBox.right, rcBBox.top);
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_BOTTOMCENTER) {
		PDSDK_FloatRect rcNew = rcBBox;
		rcNew.bottom = ptNew_Doc.y;
		
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_RIGHTBOTTOM) {
		float dx = rcBBox.right - rcBBox.left;
		float dy = rcBBox.bottom - rcBBox.top;
		float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
		
		PDSDK_FloatRect rcNew(rcBBox.left, fit_y, ptNew_Doc.x, rcBBox.top);
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_RIGHTCENTER) {
		PDSDK_FloatRect rcNew = rcBBox;
		rcNew.right = ptNew_Doc.x;
		
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_RIGHTTOP) {
		float dx = rcBBox.right - rcBBox.left;
		float dy = rcBBox.top - rcBBox.bottom;
		float fit_y = (ptNew_Doc.x - ptLast.x) / dx * dy + ptNew_Doc.y;
	
		PDSDK_FloatRect rcNew(rcBBox.left, rcBBox.bottom, ptNew_Doc.x, fit_y);
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_TOPCENTER) {
		PDSDK_FloatRect rcNew = rcBBox;
		rcNew.top = ptNew_Doc.y;
		
		IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
		pMatrix->MatchRect(&rcNew, &rcBBox);
		pPageObj->Transform(pMatrix);
		pMatrix->Release();
	}
	else if (nMovingType == ANNOT_MOVINGTYPE_ROATATE) {

	}

	
	pPageView->GetContainView()->SetViewContentChanged();
	
	pPageView->GetContainView()->InvalidateView();

}
void CAmdEdt_PathObjHandler::Object_OnMoved(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj,
	int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew)
{
	if (nMovingType == ANNOT_MOVINGTYPE_MOVING) {
		if (m_pCurMovingUndo) {
			m_pCurMovingUndo->CloneCurObj(pPageObj);
			m_pCurMovingUndo = NULL;
		}
	}
	pPageView->SetCurDraggingType(ANNOT_MOVINGTYPE_NONE);
	_SetPathCursor(pPageView, pPageObj, ptNew);

	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
	pPageView->GetDocument()->SetChanged(TRUE);
}

