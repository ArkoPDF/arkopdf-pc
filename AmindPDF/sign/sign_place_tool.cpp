#include "pch.h"
#include "sign_place_tool.h"
#include "../internalSDK/iAmdEdt_App.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../Resource.h"
#include "../Amd_Language.h"
#include "../editcontent/editcontent_undo.h"
#include "../floatwnd/SignPane.h"
#include "../floatwnd/annot_panes.h"
#include "../floatwnd/floatingpane_place.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"

CAmdEdt_PlaceSignTool::CAmdEdt_PlaceSignTool()
{
	m_pAmdApp = NULL;
	m_pSignThumbBmp = NULL;
	m_pCurSignObj = NULL;
	m_pCurHilightSignObj = NULL;
	m_iDragType = -1;
	m_pCurSelSingView = NULL;

	m_pSignPane = NULL;
	m_pSignContextPage = NULL;
}
CAmdEdt_PlaceSignTool::~CAmdEdt_PlaceSignTool()
{
	if (m_pSignThumbBmp) {
		m_pSignThumbBmp->Release();
	}
}



void CAmdEdt_PlaceSignTool::Init(iAmdEdt_App* pApp)
{
	m_pAmdApp = pApp;

	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE) {
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, L"ArkoPDF\\PlaceSign");
	int res = SHCreateDirectory(NULL, tchProfileFile);
	BOOL bContinue = (ERROR_SUCCESS == res || ERROR_FILE_EXISTS == res || ERROR_ALREADY_EXISTS == res);
	if (!bContinue) {
		return;
	}

	
	
	
	m_csSign.Empty();
}

	
void CAmdEdt_PlaceSignTool::Destroy() 
{ 
	if (m_pSignPane) {
		m_pSignPane->DestroyWindow();
		delete m_pSignPane;
		m_pSignPane = NULL;
	}
	CloseContextPane();
	delete this; 
}

const char*	CAmdEdt_PlaceSignTool::GetName()
{
	return TNAME_PLACESIGN;
}
const wchar_t*	CAmdEdt_PlaceSignTool::Tool_GetLabel()
{
	return L"PlaceSign";
}
void CAmdEdt_PlaceSignTool::LoadSignThumbBmp()
{
	if (m_csSign.IsEmpty()) {
		return;
	}
	if (m_pSignThumbBmp) {
		m_pSignThumbBmp->Release();
		m_pSignThumbBmp = NULL;		
	}
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(m_csSign);
	if (n == PDF_OPEN_ERROR_SUCCESS) {
		int nPages = pDoc->GetPageCount();
		if (nPages <= 0) {
			return;
		}
		IPDF_Page* pPage = pDoc->GetPage(0);
		if (pPage) {
			pPage->ParseContent();
			int w = 180;
			int h = 80;
			IPDF_Matrix* pMatrix = PDSDK_NewMatrix();
			pPage->GetDisplayMatrix(pMatrix, 0, 0, w, h, 0);
			m_pSignThumbBmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
			m_pSignThumbBmp->Clear(COLOR_ARGB_MAKE(0,255, 255, 255));
			IPDF_RenderContext*pRender = PDSDK_NewRenderContext();
			pRender->Create(pPage, pMatrix);
			RENDER_OPTION opt;
			opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
			opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
			opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
			opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
			pRender->Render(m_pSignThumbBmp, pMatrix, &opt);

			pRender->Release();
			pMatrix->Release();
			pPage->Release();
		}
	}


	PDSDK_ReleaseDocument(pDoc);
}
void CAmdEdt_PlaceSignTool::OnSelSignChanged(const CString& csNewSign)
{
	if (csNewSign.IsEmpty()) {
		m_csSign = L"";
		m_pCurSelSingView = NULL;
		if (m_pSignThumbBmp) {
			m_pSignThumbBmp->Release();
			m_pSignThumbBmp = NULL;
		}
		return;
	}
	m_csSign = csNewSign;
	LoadSignThumbBmp();
	m_pCurSignObj = NULL;
	m_pCurSelSingView = NULL;

	
	
	if (m_pAmdApp && m_pAmdApp->GetCurTool() != this) {
		m_pAmdApp->SetCurTool((iAmdEdt_Tool*)this, TRUE);
	}
}
	
void CAmdEdt_PlaceSignTool::OnActivate(int bPersistent)
{
	LoadSignThumbBmp();

	if (!m_pSignPane) {
		m_pSignPane = new CSignPane(NULL);
		m_pSignPane->Create(IDD_Sign_PANE, NULL);
		UINT uID = ID_MBTN_PROTECT_SING;
		m_pSignPane->SetBtnCmdID(uID);
		m_pAmdApp->RegisterPopbarToMainBtn(uID, m_pSignPane);
	}
}
void CAmdEdt_PlaceSignTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool)
{
	if (m_pSignThumbBmp) {
		m_pSignThumbBmp->Release();
		m_pSignThumbBmp = NULL;
		
		m_pCurSignObj = NULL;
		m_pCurHilightSignObj = NULL;
		m_rcDraging.SetRectEmpty();
		m_iDragType = -1;
		m_pCurSelSingView = NULL;
	}
	m_csSign = L"";
	CloseContextPane();
	if (m_pSignPane) {
		m_pSignPane->DestroyWindow();
		delete m_pSignPane;
		m_pSignPane = NULL;
		UINT uID = ID_MBTN_PROTECT_SING;
		m_pAmdApp->RegisterPopbarToMainBtn(uID, NULL);
	}
}

BOOL CAmdEdt_PlaceSignTool::OnKeyDown(UINT nKeyCode, UINT nFlags) 
{ 
	iAmdEdt_Document* pCurDoc = m_pAmdApp->GetCurDoc();
	if (pCurDoc) {
		iAmdEdt_PageView* pPageView = pCurDoc->GetCurPageView();
		if (pPageView && m_pCurSignObj) {
			if (VK_DELETE == nKeyCode) {
				IPDF_PageObject* pPageObj = m_pCurSignObj;
				
				




















				if (pPageView->GetCurMouseOveringObj() == pPageObj) {
					pPageView->SetCurMouseOveringObj(NULL);
				}

				
				pPageView->GetPDPage()->DeletePageObject(pPageObj);

				m_pCurSignObj = NULL;

				DWORD dwFlag = pPageView->GetModifyFlags();
				pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
				pPageView->GetDocument()->SetChanged(TRUE);
				pPageView->GetContainView()->SetViewContentChanged();
				pPageView->GetContainView()->InvalidateView();
				return TRUE;
				
			}
		}
	}
	return FALSE; 
}
BOOL CAmdEdt_PlaceSignTool::OnKeyUp(UINT nKeyCode, UINT nFlags){ return FALSE; }
BOOL CAmdEdt_PlaceSignTool::OnChar(UINT nKeyCode, UINT nFlags){ return FALSE; }

void CAmdEdt_PlaceSignTool::OnLeavePage(iAmdEdt_PageView* pPageView){}

	
BOOL CAmdEdt_PlaceSignTool::IsEnabled()
{
	return TRUE;
}
static void _GetDragRects(const CRect& rcObj, CTypedPtrArray<CPtrArray, CRect*>& lsRects) {
	int w = 4;
	int mx = rcObj.left + rcObj.Width() / 2;
	int my = rcObj.top + rcObj.Height() / 2;
	CRect* pRC0 = new CRect(rcObj.left - w, rcObj.top - w, rcObj.left + w, rcObj.top + w);

	CRect* pRC2 = new CRect(rcObj.right - w, rcObj.top - w, rcObj.right + w, rcObj.top + w);

	CRect* pRC4 = new CRect(rcObj.right - w, rcObj.bottom - w, rcObj.right + w, rcObj.bottom + w);

	CRect* pRC6 = new CRect(rcObj.left - w, rcObj.bottom - w, rcObj.left + w, rcObj.bottom + w);

	
	lsRects.Add(pRC0);
	lsRects.Add(pRC2);
	lsRects.Add(pRC4);
	lsRects.Add(pRC6);
}
int CAmdEdt_PlaceSignTool::GetDragRect(const CRect& rcObj, const CPoint& point)
{
	if (!m_pCurSignObj) {
		return -1;
	}
	int iType = -1;
	CTypedPtrArray<CPtrArray, CRect*> lsRects;
	_GetDragRects(rcObj, lsRects);
	int n = lsRects.GetSize();
	for (int i = 0; i < n; i++) {
		CRect* p = lsRects[i];
		if (p->PtInRect(point)) {
			iType = i*2;
		}
		delete p;
	}
	if (iType >= 0) {
		return iType;
	}
	int w1 = 4;
	int w2 = 12;
	CRect rcInner = rcObj;
	rcInner.DeflateRect(w2, w2);
	CRect rcL, rcB, rcR, rcT;
	rcL.SetRect(rcObj.left, rcInner.top, rcInner.left, rcInner.bottom);
	rcB.SetRect(rcInner.left, rcInner.bottom, rcInner.right, rcObj.bottom);
	rcR.SetRect(rcInner.right, rcInner.top, rcObj.right, rcInner.bottom);
	rcT.SetRect(rcInner.left, rcObj.top, rcInner.right, rcInner.top);
	CRect* pCorners[] = { &rcL, &rcB , &rcR , &rcT };
	int uFlags[] = { 7, 5, 3, 1 };
	for (int i = 0; i < sizeof(pCorners) / sizeof(CRect*); i++) {
		if (pCorners[i]->PtInRect(point)) {
			return uFlags[i];
		}
	}
	if (rcInner.PtInRect(point)) {
		return 8;
	}
	return iType;
}
void CAmdEdt_PlaceSignTool::SetDragCursor()
{
	LPWSTR type = IDC_ARROW;
	LPWSTR drags[9] = { IDC_SIZENWSE, IDC_SIZENS,  IDC_SIZENESW, IDC_SIZEWE, IDC_SIZENWSE, IDC_SIZENS,  IDC_SIZENESW, IDC_SIZEWE, IDC_SIZEALL };
	if (m_iDragType >= 0 && m_iDragType < 9) {
		type = drags[m_iDragType];
	}
	::SetCursor(::LoadCursor(NULL, type));
	
}
	
BOOL CAmdEdt_PlaceSignTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{

	
	if (m_pSignContextPage) {
		m_pSignContextPage->ShowWindow(SW_HIDE);
	}
	m_ptLBtnDown = point;
	IPDF_Page* pPDPage = pPageView->GetPDPage();
	if (NULL == pPDPage) {
		return FALSE;
	}

	int w = 180;
	int h = 80;
	CRect rcDest(point.x, point.y, point.x + w, point.y + h);
	PDSDK_FloatRect rc2;
	pPageView->ViewToPDF(rcDest, rc2);
	float h2 = rc2.Width();

	PDSDK_FloatPoint pt;
	pt.x = 0; pt.y = 0;
	pPageView->ViewToPDF(point, pt);
	if (!m_csSign.IsEmpty()) {
		if (m_pSignThumbBmp) {
			IPDF_Signer* pSigner = PDSDK_CreateSigner();
			if (pSigner) {
				IPDF_Document* pSignDoc = PDSDK_NewDocument();
				if (0 == pSignDoc->Open(m_csSign)) {
					IPDF_Page* pPage = pSignDoc->GetPage(0);
					if (pPage) {
						w = pPage->GetWidth()/2;
						h = pPage->GetHeight()/2;
						float r1 = 1.f;
						if (w > 200) {
							r1 = 200.f / w;
						}
						float r2 = 1.f;
						if (h > 200) {
							r1 = 200.f / h;
						}
						float r = 1.f;
						if (r1 != 1.f || r2 != 1.f) {
							r = r1 <= r2 ? r1 : r2;
						}
						w *= r;
						h *= r;
					}
					
					m_pCurSignObj = pSigner->PlaceSignature(pPDPage, pt.x, pt.y-h, w, h, pSignDoc);
					pSignDoc->Close();

					if (m_pCurSignObj) {
						m_pCurSelSingView = pPageView;
						m_rcDraging.SetRectEmpty();
						








					}
					
				}
				
				PDSDK_ReleaseDocument(pSignDoc);
				pSigner->Release();
			}
			m_pSignThumbBmp->Release();
			m_pSignThumbBmp = NULL;

			
			DWORD dwFlag = pPageView->GetModifyFlags();
			pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);

			pPageView->GetContainView()->SetViewContentChanged();
			pPageView->GetContainView()->InvalidateView();
			pPageView->GetDocument()->SetChanged(TRUE);
		
		}
		m_csSign = L"";
		SetDragCursor();
		return TRUE;
	}
	else {
		if (m_pCurSignObj) {
			PDSDK_FloatRect box;
			m_pCurSignObj->GetBBox(&box);
			CRect rcObj;
			pPageView->PDFToView(box, rcObj);
			m_iDragType = GetDragRect(rcObj, point);
			if (m_iDragType >= 0) {
				m_pCurSelSingView = pPageView;
				SetDragCursor();
				m_rcDraging.SetRectEmpty();

				return TRUE;
			}
			
		}

		IPDF_PageObject* pSignObj = pPDPage->GetPlaceSignature(pt.x, pt.y);
		if (pSignObj != m_pCurSignObj) {
			IPDF_PageObject* pOld = m_pCurSignObj;
			m_pCurSignObj = pSignObj;
			if (pOld != m_pCurSignObj) {
				pPageView->GetContainView()->InvalidateView();
			}
			m_pCurSelSingView = pPageView;
		}

		if (m_pCurSignObj) {
			PDSDK_FloatRect box;
			m_pCurSignObj->GetBBox(&box);
			CRect rcObj;
			pPageView->PDFToView(box, rcObj);
			m_iDragType = GetDragRect(rcObj, point);
			SetDragCursor();
			m_rcDraging.SetRectEmpty();
		}
		else {
			m_pCurSelSingView = NULL;
		}
	}
	return FALSE;
}
static void _CalcDragedRect(CRect& rcObj, int iType, const CPoint& point, BOOL bShift) {
	switch (iType)
	{
	case 0:
	{
		
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.bottom - rcObj.top;
			float fit_top = (point.x - rcObj.left) / dx * dy + rcObj.top;
			rcObj.left = point.x;
			rcObj.top = fit_top+0.5f;
			
		}
		else {
			rcObj.left = point.x;
			rcObj.top = point.y;
		}
	}
		
		break;
	case 1:
	{
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.bottom - rcObj.top;
			float fit_left = (point.y - rcObj.top) / dy * dx + rcObj.left;
			
			dy = rcObj.top - rcObj.bottom;
			float fit_right = (point.y - rcObj.bottom) / dy * dx + rcObj.left;

			rcObj.left = fit_left + 0.5f;
			rcObj.right = fit_right + 0.5f;
		}
		rcObj.top = point.y;
		
	}
		break;
	case 2:
	{
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.top - rcObj.bottom;
			float fit_top = (point.x - rcObj.left) / dx * dy + rcObj.bottom;
			rcObj.right = point.x;
			rcObj.top = fit_top+0.5f;
		}
		else {
			rcObj.right = point.x;
			rcObj.top = point.y;
		}
		
	}
		break;
	case 3:
	{
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.bottom - rcObj.top;
			float fit_bottom = (point.x - rcObj.left) / dx * dy + rcObj.top;
			dy = rcObj.top - rcObj.bottom;
			float fit_top = (point.x - rcObj.left) / dx * dy + rcObj.bottom;
			rcObj.top = fit_top + 0.5f;
			rcObj.bottom = fit_bottom + 0.5f;
		}
		rcObj.right = point.x;
	}
		break;
	case 4:
	{
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.bottom - rcObj.top;
			float fit_top = (point.x - rcObj.left) / dx * dy + rcObj.top;
			rcObj.right = point.x;
			rcObj.bottom = fit_top + 0.5f;
		}
		else {
			rcObj.right = point.x;
			rcObj.bottom = point.y;
		}
		
	}
		break;
	case 5:
	{
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.bottom - rcObj.top;
			float fit_left = (point.y - rcObj.top) / dy * dx + rcObj.left;
			

			dy = rcObj.top - rcObj.bottom;
			float fit_right = (point.y - rcObj.bottom) / dy * dx + rcObj.left;

			rcObj.left = fit_left + 0.5f;
			rcObj.right = fit_right + 0.5f;
		}
		rcObj.bottom = point.y;
	}
		break;
	case 6:
	{
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.top - rcObj.bottom;
			float fit_top = (point.x - rcObj.left) / dx * dy + rcObj.bottom;
			rcObj.left = point.x;
			rcObj.bottom = fit_top + 0.5f;
		}
		else {
			rcObj.left = point.x;
			rcObj.bottom = point.y;
		}
		
	}
		break;
	case 7:
	{
		if (bShift) {
			float dx = rcObj.right - rcObj.left;
			float dy = rcObj.bottom - rcObj.top;
			float fit_bottom = (point.x - rcObj.left) / dx * dy + rcObj.top;
			dy = rcObj.top - rcObj.bottom;
			float fit_top = (point.x - rcObj.left) / dx * dy + rcObj.bottom;
			rcObj.top = fit_top + 0.5f;
			rcObj.bottom = fit_bottom + 0.5f;
		}
		rcObj.left = point.x;
	}
		break;
	case 8:
		break;
	default:
		break;
	}
	rcObj.NormalizeRect();
}
BOOL CAmdEdt_PlaceSignTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	
	BOOL bShift = (HIBYTE(::GetKeyState(VK_SHIFT)) != 0);
	
	
	if (m_pCurSignObj) {
		ShowAnnotContextPane(m_pCurSignObj, pPageView, point);
		
		











		
		PDSDK_FloatRect box;
		m_pCurSignObj->GetBBox(&box);
		CRect rcObj;
		pPageView->PDFToView(box, rcObj);
		CRect rcNew = rcObj;
		if (m_iDragType == 8) {
			int dx = point.x - m_ptLBtnDown.x;
			int dy = point.y - m_ptLBtnDown.y;
			rcNew.OffsetRect(dx, dy);
		}
		else {
			_CalcDragedRect(rcNew, m_iDragType, point, bShift);
		}
		m_rcDraging = rcNew;
		PDSDK_FloatRect box_new;
		pPageView->ViewToPDF(rcNew, box_new);
		IPDF_Matrix* pMt = PDSDK_NewMatrix();
		pMt->MatchRect(&box_new, &box);
		m_pCurSignObj->Transform(pMt);
		pMt->Release();

		pPageView->GetContainView()->SetViewContentChanged();

		CRect rcInv = rcNew;
		rcInv.UnionRect(rcNew, rcObj);
		rcInv.InflateRect(6, 6);
		pPageView->GetContainView()->InvalidateViewRect(rcInv.left, rcInv.top, rcInv.right, rcInv.bottom);

	}
	m_ptLBtnDown = CPoint(0, 0);
	m_iDragType = -1;
	return TRUE;
}
BOOL CAmdEdt_PlaceSignTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (m_pSignContextPage) {
		m_pSignContextPage->ShowWindow(SW_HIDE);
	}
	return FALSE;
}
BOOL CAmdEdt_PlaceSignTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	
	BOOL bShift = (HIBYTE(::GetKeyState(VK_SHIFT)) != 0);
	CPoint ptOld = m_ptCurMouse;
	m_ptCurMouse = point;

	IPDF_Page* pPDPage = pPageView->GetPDPage();
	if (NULL == pPDPage) {
		return FALSE;
	}
	PDSDK_FloatPoint pt;
	pt.x = 0; pt.y = 0;
	pPageView->ViewToPDF(point, pt);
	if (!m_csSign.IsEmpty()) {
		if (m_pSignThumbBmp) {
			
			int w = m_pSignThumbBmp->GetWidth();
			int h = m_pSignThumbBmp->GetHeight();
			CRect rcOld(ptOld.x, ptOld.y, ptOld.x + w, ptOld.y + h);
			CRect rcCur(m_ptCurMouse.x, m_ptCurMouse.y, m_ptCurMouse.x + w, m_ptCurMouse.y + h);
			CRect rcUnion = rcCur;
			rcUnion.UnionRect(rcCur, rcOld);
			rcUnion.InflateRect(2, 2);
			pPageView->GetContainView()->InvalidateViewRect(rcUnion.left, rcUnion.top, rcUnion.right, rcUnion.bottom);;
		
		}
		return TRUE;
	}
	else {
		if (m_iDragType >= 0 && ((nFlags & MK_LBUTTON) == MK_LBUTTON)) {
			SetDragCursor();
			if (m_pCurSignObj) {
				PDSDK_FloatRect box;
				m_pCurSignObj->GetBBox(&box);
				CRect rcObj;
				pPageView->PDFToView(box, rcObj);
				CRect rcNew = rcObj;
				if (m_iDragType == 8) {
					int dx = point.x - m_ptLBtnDown.x;
					int dy = point.y - m_ptLBtnDown.y;
					rcNew.OffsetRect(dx, dy);
				}
				else {
					_CalcDragedRect(rcNew, m_iDragType, point, bShift);
					
				}
				m_rcDraging = rcNew;
				CRect rcInv = rcNew;
				rcInv.UnionRect(rcNew, rcObj);
				rcInv.InflateRect(6, 6);
			
				pPageView->GetContainView()->InvalidateView();
			}
		}
		else {
			IPDF_PageObject* pSignObj = pPDPage->GetPlaceSignature(pt.x, pt.y);
			if (pSignObj != m_pCurHilightSignObj) {
				IPDF_PageObject* pOld = m_pCurHilightSignObj;
				m_pCurHilightSignObj = pSignObj;
				if (pSignObj == m_pCurSignObj) {
					m_pCurHilightSignObj = NULL;
				}
				if (pOld != m_pCurHilightSignObj) {
					pPageView->GetContainView()->InvalidateView();
				}
				
			}
			
			if (m_iDragType >= 0) {
				SetDragCursor();
			}
			else {
				int iDragType = -1;
				if (m_pCurSignObj) {
					PDSDK_FloatRect box;
					m_pCurSignObj->GetBBox(&box);
					CRect rcObj;
					pPageView->PDFToView(box, rcObj);
					iDragType = GetDragRect(rcObj, point);
				}
				
				LPWSTR type = IDC_ARROW;
				LPWSTR drags[9] = { IDC_SIZENWSE, IDC_SIZENS,  IDC_SIZENESW, IDC_SIZEWE, IDC_SIZENWSE, IDC_SIZENS,  IDC_SIZENESW, IDC_SIZEWE, IDC_SIZEALL };
				if (iDragType >= 0 && iDragType < 9) {
					type = drags[iDragType];
				}
				::SetCursor(::LoadCursor(NULL, type));
			}
			return TRUE;
		}
		
	}
	return FALSE;
}
BOOL CAmdEdt_PlaceSignTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (m_pSignContextPage) {
		m_pSignContextPage->ShowWindow(SW_HIDE);
	}
	return FALSE;
}
void CAmdEdt_PlaceSignTool::DeleteSelObj(iAmdEdt_PageView* pPageView)
{
	if (m_pCurSignObj) {
		if (m_pCurHilightSignObj == m_pCurSignObj) {
			m_pCurHilightSignObj = NULL;
		}

		
		pPageView->GetPDPage()->DeletePageObject(m_pCurSignObj);

		m_pCurSignObj = NULL;

		DWORD dwFlag = pPageView->GetModifyFlags();
		pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
		pPageView->GetDocument()->SetChanged(TRUE);
		pPageView->GetContainView()->SetViewContentChanged();
		pPageView->GetContainView()->InvalidateView();
	}
}
BOOL CAmdEdt_PlaceSignTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if(m_pCurSignObj){
		PDSDK_FloatRect box;
		m_pCurSignObj->GetBBox(&box);
		CRect rcObj;
		pPageView->PDFToView(box, rcObj);
		CWnd* pWnd = pPageView->GetContainView()->GetWnd();
		if (rcObj.PtInRect(point)) {
			CAmdEdt_Menu m(pWnd, IDR_MENU_EDITSIGN);
			m.SetMinWidth(200);
			
			m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
			
			










			CPoint pt = point;
			pPageView->GetContainView()->View_ClientToScreen(pt);
			UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, pWnd);

			if (uCmd == ID_EDITSIGN_REMOVE) {
				DeleteSelObj(pPageView);
			}
			return TRUE;

			CMenu menu;
			menu.LoadMenu(IDR_MENU_EDITSIGN);
			CMenu* pSubMenu = menu.GetSubMenu(0);
			if (pSubMenu) {
				CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF", menu.GetSafeHmenu(), MAKEINTRESOURCE(IDR_MENU_EDITSIGN));
				CPoint pt = point;
				pPageView->GetContainView()->View_ClientToScreen(pt);
				UINT uCmd = pSubMenu->TrackPopupMenu(TPM_RETURNCMD, pt.x, pt.y, pPageView->GetContainView()->GetWnd());
				if (uCmd == ID_EDITSIGN_REMOVE) {
					DeleteSelObj(pPageView);
				}
				return TRUE;
			}
		}
	}
	return FALSE;
}
BOOL CAmdEdt_PlaceSignTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (m_pSignContextPage) {
		m_pSignContextPage->ShowWindow(SW_HIDE);
	}
	return FALSE;
}

void CAmdEdt_PlaceSignTool::OnDocActive(iAmdEdt_Document* pDoc)
{
	m_pCurSignObj = NULL;
	m_pCurHilightSignObj = NULL;

	if (m_pAmdApp->GetCurTool() == this) {
		iAmdEdt_PageContainView* pContainView = NULL;
		int nPages = pDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			iAmdEdt_PageView* pView = pDoc->GetPageView(i);
			if (pView) {
				pContainView = pView->GetContainView();
				break;
			}
		}
		if (pContainView) {
			pContainView->InvalidateView();
			
		}
	}
	
}
int CAmdEdt_PlaceSignTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (m_pSignThumbBmp) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(hDC);
		pWinDC->SetDIBits(m_pSignThumbBmp, m_ptCurMouse.x, m_ptCurMouse.y);
		pWinDC->Release();
	}

	
	if (m_pCurSelSingView == pPageView) {
		
		if (m_pCurSignObj) {
			PDSDK_FloatRect box;
			m_pCurSignObj->GetBBox(&box);
			CRect rcObj;
			pPageView->PDFToView(box, rcObj);
			Gdiplus::Graphics g(hDC);
			g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
			Color clrBg = CSkinMgr::Get()->m_clrEditingBound;
			Gdiplus::SolidBrush br(clrBg);
			CTypedPtrArray<CPtrArray, CRect*> lsRects;
			_GetDragRects(rcObj, lsRects);
			int n = lsRects.GetSize();
			for (int i = 0; i < n; i++) {
				CRect* p = lsRects.GetAt(i);
				g.FillEllipse(&br, p->left, p->top, p->Width(), p->Height());
				delete p;
			}
			
			int w1 = 4;
			int w2 = 12;
			int hw2 = w2 / 2;
			int l = rcObj.left;
			int r = rcObj.right;
			int t = rcObj.top;
			int b = rcObj.bottom;
			CSkinMgr::DrawLine(g, clrBg, 1, l + hw2, b, r - hw2, b);
			CSkinMgr::DrawLine(g, clrBg, 1, r, b - hw2, r, t + hw2);
			CSkinMgr::DrawLine(g, clrBg, 1, l + hw2, t, r - hw2, t);
			CSkinMgr::DrawLine(g, clrBg, 1, l, b - hw2, l, t + hw2);

			if (m_iDragType >= 0) {
				if (!m_rcDraging.IsRectEmpty()) {
					CTypedPtrArray<CPtrArray, CRect*> lsRects;
					_GetDragRects(m_rcDraging, lsRects);
					int n = lsRects.GetSize();
					for (int i = 0; i < n; i++) {
						CRect* p = lsRects.GetAt(i);
						g.FillEllipse(&br, p->left, p->top, p->Width(), p->Height());
						delete p;
					}
					int l = m_rcDraging.left;
					int r = m_rcDraging.right;
					int t = m_rcDraging.top;
					int b = m_rcDraging.bottom;
					CSkinMgr::DrawLine(g, clrBg, 1, l + hw2, b, r - hw2, b);
					CSkinMgr::DrawLine(g, clrBg, 1, r, b - hw2, r, t + hw2);
					CSkinMgr::DrawLine(g, clrBg, 1, l + hw2, t, r - hw2, t);
					CSkinMgr::DrawLine(g, clrBg, 1, l, b - hw2, l, t + hw2);
				}
			}
		}
	}
	return 1;
}
void CAmdEdt_PlaceSignTool::OnDocDeActive(iAmdEdt_Document* pDoc)
{

}
void CAmdEdt_PlaceSignTool::OnDocWillOpen(iAmdEdt_Document* pDoc)
{

}
void CAmdEdt_PlaceSignTool::OnDocDidOpen(iAmdEdt_Document* pDoc)
{

}
void CAmdEdt_PlaceSignTool::OnDocWillClose(iAmdEdt_Document* pDoc)
{

}
void CAmdEdt_PlaceSignTool::OnDocDidClose(iAmdEdt_Document* pDoc)
{
	if (m_pCurSelSingView) {
		int nPages = pDoc->GetPageCount();
		for (int i = 0; i < nPages; i++) {
			iAmdEdt_PageView* pView = pDoc->GetPageView(i);
			if (pView) {
				if (pView && pView == m_pCurSelSingView) {
					m_pCurSignObj = NULL;
					m_pCurHilightSignObj = NULL;
					m_rcDraging.SetRectEmpty();
					m_iDragType = -1;
					m_pCurSelSingView = NULL;
					break;
				}				
			}
		}
	}
	
}
void CAmdEdt_PlaceSignTool::OnDocWillSave(iAmdEdt_Document* pDoc)
{
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (pView && pView->GetModifyFlags()) {
			pView->GetPDPage()->GenerateContent();
		}
	}
}
void CAmdEdt_PlaceSignTool::OnDocDidSave(iAmdEdt_Document* pDoc)
{

}
void CAmdEdt_PlaceSignTool::OnDocWillPrint(iAmdEdt_Document* pDoc)
{

}
void CAmdEdt_PlaceSignTool::OnDocDidPrint(iAmdEdt_Document* pDoc)
{

}
void CAmdEdt_PlaceSignTool::ShowAnnotContextPane(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView, const CPoint& point)
{
	CloseContextPane();
	if (NULL == pObj || NULL == pPageView) {
		return;
	}
	CWnd* pParent = pPageView->GetContainView()->GetWnd();
	if (NULL == pParent) {
		return;
	}
	
	
	m_pSignContextPage = new CAnnotContextPane(pParent);
	m_pSignContextPage->SetSignObject(pObj, pPageView, this);
	m_pSignContextPage->Create(IDD_ANNOT_CONTEXT_PANE, pParent);

	PDSDK_FloatRect rc;
	pObj->GetBBox(&rc);
	CRect rcObj;
	pPageView->PDFToView(rc, rcObj);
	CRect rcPane;
	m_pSignContextPage->GetWindowRect(&rcPane);
	CRect rcClient;
	pParent->GetClientRect(rcClient);
	CRect rcNew = PlacePaneNearSelection(rcObj, point, rcPane.Size(), rcClient, 6);
	pPageView->GetContainView()->View_ClientToScreen(rcNew);
	m_pSignContextPage->MoveWindow(&rcNew);
	m_pSignContextPage->ShowWindow(SW_SHOW);
	m_pSignContextPage->UpdateWindow();
}
void CAmdEdt_PlaceSignTool::CloseContextPane()
{
	if (m_pSignContextPage) {
		m_pSignContextPage->DestroyWindow();
		delete m_pSignContextPage;
		m_pSignContextPage = NULL;
	}
}
