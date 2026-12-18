#include "pch.h"
#include "AmindPDFView.h"
#include "pdfview.h"
#include "Amd_PageViewImpl.h"

#include "AmindPDFDoc.h"
#include "AmindPDF.h"
#include "./internalSDK/iAmdEdt_Handlers.h"
#include "annots/popup_wnd.h"
#include "annots/media_player_wnd.h"
#include "Amd_Language.h"

CAmdEdt_PageViewImpl::CAmdEdt_PageViewImpl(iAmdEdt_Document* pDoc) {
	m_pDocument = pDoc;
	m_pView = NULL;
	m_pPDPage = NULL;
	m_bVisible = FALSE;
	m_pAnnotList = NULL;
	m_pAnalyser = NULL;
	m_pPageText = NULL;

	m_iSelStart = -1;
	m_iSelEnd = -1;
	m_iLastSelStart = -1;
	m_iLastSelEnd = -1;
	m_pCurMouseOveringObj = NULL;
	m_rcEnsure = PDSDK_FloatRect(0, 0, 0, 0);

	m_dwModifyFlag = PAGE_MODIFY_NONE;
	m_bRemovedTrailMark = FALSE;
	m_bShowBlank = FALSE;
	m_pAnnotPopupWnd = NULL;
	m_pAnnotPopTip = NULL;
}
CAmdEdt_PageViewImpl::~CAmdEdt_PageViewImpl() {

	
	











	Clear();
}
void CAmdEdt_PageViewImpl::Clear()
{
	if (m_pPageText) {
		m_pPageText->Release();
		m_pPageText = NULL;
	}
	if (m_pAnalyser) {
		m_pAnalyser->Release();
		m_pAnalyser = NULL;
	}
	if (m_pPDPage) {
		
		if (m_pView)
			m_pView->NotifyPageClosing(m_pPDPage);
		m_pPDPage->Release();
		m_pPDPage = NULL;
	}
}
void CAmdEdt_PageViewImpl::SetShowView(CAmdEdt_PDFView* pView) {
	m_pView = pView;
}
int CAmdEdt_PageViewImpl::GetPageViewIndex()
{
	if (m_pView) {
		return m_pView->GetPageViewIndex(this);
	}
	return -1;
}
IPDF_Page* CAmdEdt_PageViewImpl::GetPDPage() {
	if (NULL == m_pPDPage && m_pDocument->GetPDDoc()) {
		int iPage = m_pView->GetPageViewIndex(this);
		if (iPage < 0) {
			return NULL;
		}
		m_pPDPage = m_pDocument->GetPDDoc()->GetPage(iPage);
		if (m_pPDPage && m_pView)
			m_pView->NotifyPageLoaded(m_pPDPage);
	}
	return m_pPDPage;
}
void CAmdEdt_PageViewImpl::GetCTM(IPDF_Matrix* pCTM) {
	int iPage = m_pView->GetPageViewIndex(this);
	int nRotate = m_pView->GetRotate();
	m_pView->GetPageCTM(iPage, pCTM, nRotate);
}
iAmdEdt_Document* CAmdEdt_PageViewImpl::GetDocument() {
	return m_pDocument;
}
void CAmdEdt_PageViewImpl::GetSize(float& width, float& height) {
	width = 0;
	height = 0;
	if (m_pPDPage) {
		width = m_pPDPage->GetWidth();
		height = m_pPDPage->GetHeight();
	}
}
void CAmdEdt_PageViewImpl::GetVisibleRect(CRect& rcVisible)
{
	m_pView->GetPageRect(this, rcVisible);
}
void CAmdEdt_PageViewImpl::GetPageRect(CRect& rcPage, BOOL bIncludeMargin)
{
	m_pView->GetPageRect(this, rcPage, bIncludeMargin);
}
void CAmdEdt_PageViewImpl::ViewToPDF(const CPoint& point, PDSDK_FloatPoint& pdf_point)
{
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	this->GetCTM(pCTM);
	IPDF_Matrix* pRevers = PDSDK_NewMatrix();
	pRevers->SetReverse(pCTM);

	pdf_point.x = point.x; pdf_point.y = point.y;
	pRevers->TransformPoint(&pdf_point);

	pCTM->Release();
	pRevers->Release();
}
void CAmdEdt_PageViewImpl::PDFToView(const PDSDK_FloatPoint& pdf_point, CPoint& point) {
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	this->GetCTM(pCTM);
	PDSDK_FloatPoint pt;
	pt.x = pdf_point.x; pt.y = pdf_point.y;
	pCTM->TransformPoint(&pt);
	point.x = pt.x + 0.5f;
	point.y = pt.y + 0.5f;

	pCTM->Release();
}
void CAmdEdt_PageViewImpl::ViewToPDF(const CRect& rect, PDSDK_FloatRect& pdf_rect) {
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	this->GetCTM(pCTM);
	IPDF_Matrix* pRevers = PDSDK_NewMatrix();
	pRevers->SetReverse(pCTM);
	pdf_rect.left = rect.left;
	pdf_rect.bottom = rect.bottom;
	pdf_rect.right = rect.right;
	pdf_rect.top = rect.top;
	pRevers->TransformRect(&pdf_rect);

	pCTM->Release();
	pRevers->Release();
}
void CAmdEdt_PageViewImpl::PDFToView(const PDSDK_FloatRect& pdf_rect, CRect& rect) {
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	this->GetCTM(pCTM);
	
	PDSDK_FloatRect rc;
	rc.left = pdf_rect.left;
	rc.bottom = pdf_rect.bottom;
	rc.right = pdf_rect.right;
	rc.top = pdf_rect.top;
	pCTM->TransformRect(&rc);
	rect.left = rc.left + 0.5f;
	rect.top = rc.top + 0.5f;
	rect.right = rc.right + 0.5f;
	rect.bottom = rc.bottom + 0.5f;
	rect.NormalizeRect();
	pCTM->Release();
}
void CAmdEdt_PageViewImpl::ShowCaret(const PDSDK_FloatPoint &top, const PDSDK_FloatPoint &bottom)
{
	m_pView->ShowCaret(this, top, bottom);
}
void CAmdEdt_PageViewImpl::HideCaret()
{
	m_pView->HideCaret();
}

IPDF_PageText* CAmdEdt_PageViewImpl::GetPageText()
{
	if (NULL == m_pPageText) {
		m_pPageText = m_pPDPage->GetPageText();
		m_pPageText->ParseText();
	}
	return m_pPageText;
}

void CAmdEdt_PageViewImpl::SetSelText(int iStart, int iEnd, BOOL bHilightNow) {
	
	m_iLastSelStart = m_iSelStart;
	m_iLastSelEnd = m_iSelEnd;
	if (-1 == iStart && iEnd == -1) {
		if (-1 == m_iSelStart && -1 == m_iSelEnd) {
			return; 
		}
		
		if (!IsVisible()) {
			m_iLastSelStart = -1;
			m_iLastSelEnd = -1;
		}
		m_iSelStart = m_iSelEnd = -1;
	}
	else {
		
		m_iSelStart = iStart;
		m_iSelEnd = iEnd;
	}
	CRgn oldRgn;
	oldRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
	CRgn curRgn;
	curRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
	GetTextSelRgn(oldRgn, curRgn);
	CRect rcOld;
	oldRgn.GetRgnBox(&rcOld);
	CRect rcCur;
	curRgn.GetRgnBox(&rcCur);

	
	
	{
		iAmdEdt_SurfaceRect sr;
		const iAmdEdt_SurfaceRect* pRect = NULL;
		if (!rcCur.IsRectEmpty()) {
			sr.left = rcCur.left; sr.top = rcCur.top;
			sr.right = rcCur.right; sr.bottom = rcCur.bottom;
			pRect = &sr;
		}
		theApp.NotifySurfaceSelectionChanged(this, pRect, GetPageViewIndex());
	}

	if (rcOld.IsRectEmpty() && rcCur.IsRectEmpty()) {
		return;
	}
	
	if (IsVisible()) {
		if (-1 == m_iSelStart) {
			m_iLastSelStart = -1;
			m_iLastSelEnd = -1;
			m_pView->InvalidateRgn(&oldRgn);
		}
		else {
			CDC* pDC = m_pView->GetDC();
			m_pView->DrawTextSelection(pDC);
			m_pView->ReleaseDC(pDC);

			CRgn cleanRgn;
			cleanRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
			cleanRgn.CombineRgn(&oldRgn, &curRgn, RGN_DIFF);
			if (cleanRgn.m_hObject) {
				m_pView->InvalidateRgn(&cleanRgn);
				cleanRgn.DeleteObject();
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
void CAmdEdt_PageViewImpl::GetSelText(int& iStart, int& iEnd) {
	iStart = m_iSelStart;
	iEnd = m_iSelEnd;
}
void CAmdEdt_PageViewImpl::SetCaretRange(const PDSDK_FloatPoint& top, const PDSDK_FloatPoint& bottom, BOOL visible) {

}
void CAmdEdt_PageViewImpl::OnPageContentChanged() {
	Clear();
}
void CAmdEdt_PageViewImpl::ReLoadPageText()
{
	if (m_pPageText) {
		m_pPageText->Release();	
	}
	m_pPageText = m_pPDPage->GetPageText();
	m_pPageText->ParseText();
}









iAmdEdt_PageContainView* CAmdEdt_PageViewImpl::GetContainView() {
	return m_pView;
	
}

IPDF_AnnotList* CAmdEdt_PageViewImpl::GetAnnotList()
{
	LoadAnnots();
	return m_pAnnotList;
}
void CAmdEdt_PageViewImpl::SetAnnotListEmpty()
{
	if (m_pAnnotList) {
		m_pAnnotList->Release();
		m_pAnnotList = NULL;
	}
}
BOOL CAmdEdt_PageViewImpl::IsAnnotSelected(IPDF_Annot* pAnnot)
{
	return m_pDocument->IsAnnotSelected(pAnnot);
}
void CAmdEdt_PageViewImpl::LoadAnnots()
{
	if (NULL == m_pAnnotList) {
		m_pAnnotList = m_pPDPage->LoadAnnotList();
	}
}

void CAmdEdt_PageViewImpl::DoContentStructAnalys()
{
	if (m_pPDPage->IsParsed()) {
		if (!m_pAnalyser) {
			m_pAnalyser = PDSDK_CreateLogicalStructAnalyser();
			IPDF_Page* pSDKPage = this->GetPDPage();
			m_pAnalyser->DoAnalyse(pSDKPage);
		}
	}
}

IPDF_LogicalStructAnalyser* CAmdEdt_PageViewImpl::GetLogicalStructAnalyser()
{
	if (!m_pAnalyser) {
		DoContentStructAnalys();
	}
	return m_pAnalyser;
}
BOOL CAmdEdt_PageViewImpl::GetTextSelRgn(CRgn& lastSelRgn, CRgn& curSelRgn)
{
	if (NULL == m_pPageText) {
		return FALSE;
	}
	if (-1 == m_iSelStart && -1 == m_iSelEnd && -1 == m_iLastSelStart && -1 == m_iLastSelEnd) {
		return FALSE;
	}
	int nBoxies = m_pPageText->CountSelectedCharBox(m_iSelStart, m_iSelEnd);
	if (nBoxies > 0) {
		for (int i = 0; i < nBoxies; i++) {
			PDSDK_FloatRect rect;
			m_pPageText->GetSelectedCharBox(i, &rect);
			CRect rc;
			this->PDFToView(rect, rc);

			CRgn tempRgn;
			BOOL bRes = tempRgn.CreateRectRgnIndirect(rc);
			if (bRes) {
				curSelRgn.CombineRgn(&curSelRgn, &tempRgn, RGN_OR);

			}
			tempRgn.DeleteObject();
		}
	}
	

	nBoxies = m_pPageText->CountSelectedCharBox(m_iLastSelStart, m_iLastSelEnd);
	if (nBoxies > 0) {
		for (int i = 0; i < nBoxies; i++) {
			PDSDK_FloatRect rect;
			m_pPageText->GetSelectedCharBox(i, &rect);
			CRect rc;
			this->PDFToView(rect, rc);
			CRgn tempRgn;
			BOOL bRes = tempRgn.CreateRectRgnIndirect(rc);
			if (bRes) {
				lastSelRgn.CombineRgn(&lastSelRgn, &tempRgn, RGN_OR);

			}
			tempRgn.DeleteObject();
		}
	}
	
	return TRUE;
}


void CAmdEdt_PageViewImpl::GetSelText(CString& csText) {
	if (NULL == m_pPageText) {
		return ;
	}
	if (-1 == m_iSelStart && -1 == m_iSelEnd) {
		return ;
	}
	const wchar_t* pSelText = m_pPageText->GetSelectedChars(m_iSelStart, m_iSelEnd);
	if (pSelText) {
		csText += pSelText;
	}
#ifdef _DEBUG
	
	const char* utf_text = m_pPageText->GetSelCharUTF8(m_iLastSelStart, m_iSelEnd);
	if (utf_text) {
		int x = 0;
		++x;
	}
#endif 

}
BOOL CAmdEdt_PageViewImpl::IsPageObjSelected(IPDF_PageObject* pPageObj)
{
	return m_pDocument->IsPageObjSelected(pPageObj);
}
void* CAmdEdt_PageViewImpl::GetObjectAtPoint(const CPoint& point, CStringA& csType)
{
	PDSDK_FloatPoint pt;
	this->ViewToPDF(point, pt);

	
	LoadAnnots();
	if (m_pAnnotList) {
		int nAnnots = m_pAnnotList->Count();
		for (int i = nAnnots-1; i >=0; i--) {
			IPDF_Annot* pAnnot = m_pAnnotList->GetAnnot(i);
			if (pAnnot) {
				if (IsAnnotSelected(pAnnot)) {
					iAmdEdt_AnnotHandler* pAnnotHanler = theApp.GetAnnotHandlerByAnnotType(pAnnot->GetType());
					if (pAnnotHanler) {
						if (pAnnotHanler->IsPointInAnnot(this, pAnnot, point)) {
							csType = MPTH_OBJTYPE_ANNOT;
							return pAnnot;
						}
					}
					else {
						PDSDK_FloatRect rcAnnot = pAnnot->GetRect();
						if (rcAnnot.IsPointIn(pt.x, pt.y)) {
							csType = MPTH_OBJTYPE_ANNOT;
							return pAnnot;
						}
					}
					
				}
				if (pAnnot->IsPointInAnnot(pt.x, pt.y)) {
					csType = MPTH_OBJTYPE_ANNOT;
					return pAnnot;
				}
				






				if (pAnnot->GetType() == ANNOT_TYPE_POLYGON) {
					iAmdEdt_AnnotHandler* pAnnotHanler =
						theApp.GetAnnotHandlerByAnnotType(pAnnot->GetType());
					if (pAnnotHanler != NULL &&
						pAnnotHanler->IsPointInAnnot(this, pAnnot, point)) {
						csType = MPTH_OBJTYPE_ANNOT;
						return pAnnot;
					}
				}
			}
		}
	}

	

	

	
	













	




























	return NULL;
}
void CAmdEdt_PageViewImpl::DrawTextSelection(CDC* pDC)
{

}
void CAmdEdt_PageViewImpl::DisplayAnnots(CDC* pDC, int showwidget)
{
	LoadAnnots();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	GetCTM(pCTM);
	
	
	
	
	
	CRect rcPage;
	GetPageRect(rcPage, TRUE);
	int nSavedDC = pDC->SaveDC();
	pDC->IntersectClipRect(rcPage);
	IPDF_Matrix* pFinalMt = PDSDK_NewMatrix();

	IPDF_WindowsDevice* pWinDevice = PDSDK_CreateWindowsDevice();
	pWinDevice->Attach(pDC->GetSafeHdc());
	if (m_pAnnotList) {
		int nAnnots = m_pAnnotList->Count();
		for (int i = 0; i < nAnnots; i++) {
			IPDF_Annot* pSDKAnnot = m_pAnnotList->GetAnnot(i);
			int nType = pSDKAnnot->GetType();
			
			
			
			
			if (nType == ANNOT_TYPE_WIDGET && !showwidget && !pSDKAnnot->IsSignatureWidget())
				continue;
			
			{
				PDSDK_FloatRect r = pSDKAnnot->GetRect();
				PDSDK_FloatPoint pts[4];
				pts[0].x = r.left;  pts[0].y = r.bottom;
				pts[1].x = r.right; pts[1].y = r.bottom;
				pts[2].x = r.right; pts[2].y = r.top;
				pts[3].x = r.left;  pts[3].y = r.top;
				for (int k = 0; k < 4; ++k) pCTM->TransformPoint(&pts[k]);
				float fx1 = min(min(pts[0].x, pts[1].x), min(pts[2].x, pts[3].x));
				float fy1 = min(min(pts[0].y, pts[1].y), min(pts[2].y, pts[3].y));
				float fx2 = max(max(pts[0].x, pts[1].x), max(pts[2].x, pts[3].x));
				float fy2 = max(max(pts[0].y, pts[1].y), max(pts[2].y, pts[3].y));
				CRect rcAnnot((int)fx1, (int)fy1, (int)fx2, (int)fy2);
				if (rcAnnot.right < rcPage.left || rcAnnot.left > rcPage.right ||
					rcAnnot.bottom < rcPage.top || rcAnnot.top > rcPage.bottom)
					continue;
			}
			iAmdEdt_AnnotHandler* pAnnotHandler = theApp.GetAnnotHandlerByAnnotType(nType);
			if (pAnnotHandler) {
				pAnnotHandler->Annot_OnDraw(pSDKAnnot, this, pDC);
			}
			else {
			
				IPDF_Page* pPage = GetPDPage();
				
				
				RENDER_OPTION opt;
				opt.m_BackColor = RGB(255, 255, 255);
				opt.m_ForeColor = RGB(0, 0, 0);
				opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
				opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
				pSDKAnnot->DrawAnnot(pPage, pWinDevice, pCTM, ANNOT_APPEARANCE_NORMAL, &opt);
			}
		}
		
	}
	pDC->RestoreDC(nSavedDC);
	pWinDevice->Release();
	pCTM->Release();
	pFinalMt->Release();
}

void CAmdEdt_PageViewImpl::ShowPopupWnd(IPDF_Annot* pAnnot, CPoint point, BOOL bShow)
{
	if (m_pAnnotPopupWnd) {
		m_pAnnotPopupWnd->DestroyWindow();
		delete m_pAnnotPopupWnd;
	}
	if (!bShow) {
		return;
	}
	IPDF_Annot* pPopup = pAnnot->GetPopup();
	if (pPopup) {
		
		CWnd* pParent = this->GetContainView()->GetWnd();
		m_pAnnotPopupWnd = new CAmdEdt_AnnotPopupWnd(this, pAnnot);
		BOOL b = m_pAnnotPopupWnd->Create(IDD_ANNOTPOPUP, pParent);
		
		if (b) {
			
			
			
			
			CRect rcDlg;
			m_pAnnotPopupWnd->GetWindowRect(&rcDlg);
			
			
			if (point.x > 0 && point.y > 0) {
				CPoint pt = point;
				pParent->ClientToScreen(&pt);
				int dx = pt.x - (rcDlg.left + rcDlg.Width() / 2);
				int dy = pt.y - rcDlg.top - 12;
				rcDlg.OffsetRect(dx, dy);
				m_pAnnotPopupWnd->MoveWindow(rcDlg);
			}
			else {
				m_pAnnotPopupWnd->CenterWindow();
			}
			m_pAnnotPopupWnd->ShowWindow(SW_SHOW);
			GetContainView()->SetFocusedPopup(m_pAnnotPopupWnd);
	

		}
		else {
			delete m_pAnnotPopupWnd;
			m_pAnnotPopupWnd = NULL;
		}
	}
	




































































}

void CAmdEdt_PageViewImpl::ShowPopupRope(IPDF_Annot* pAnnot, BOOL bShow)
{
	















}

void CAmdEdt_PageViewImpl::ClosePopup()
{
	if (m_pAnnotPopupWnd) {
	
		
		m_pAnnotPopupWnd->UpdateContents();
		if (GetContainView()->GetFocusedPopup() == m_pAnnotPopupWnd) {
			GetContainView()->SetFocusedPopup(NULL);
		}
			m_pAnnotPopupWnd->DestroyWindow();
			delete m_pAnnotPopupWnd;
			m_pAnnotPopupWnd = NULL;
			
	
	}
	
	
	




















}
void CAmdEdt_PageViewImpl::ShowContentAsTip(IPDF_Annot* pAnnot, CPoint point)
{
	if (pAnnot) {
		CString cs = pAnnot->GetContents();
		
		if (cs.IsEmpty() && pAnnot->GetMeasureType() == 0) {
			return;
		}
		if (m_pAnnotPopupWnd && m_pAnnotPopupWnd->GetAnnot() == pAnnot) {
			ClosePopupTip(pAnnot);
			return;
		}
		if (m_pAnnotPopTip && m_pAnnotPopTip->GetAnnot() == pAnnot) {
			return;
		}
		ClosePopupTip(pAnnot);
		CPoint pt = point;
		this->GetContainView()->GetWnd()->ClientToScreen(&pt);
		m_pAnnotPopTip = new CAnnotPopTip(this, pAnnot, pt, this->GetContainView()->GetWnd());
		m_pAnnotPopTip->Create(CAnnotPopTip::IDD, this->GetContainView()->GetWnd());
		m_pAnnotPopTip->ShowWindow(SW_SHOW);
		m_pAnnotPopTip->UpdateWindow();
	}
}
void CAmdEdt_PageViewImpl::ClosePopupTip(IPDF_Annot* pAnnot)
{
	if (m_pAnnotPopTip) {
		m_pAnnotPopTip->DestroyWindow();
		delete m_pAnnotPopTip;
		m_pAnnotPopTip = NULL;
	}
}
void CAmdEdt_PageViewImpl::UpdatePopupColor(IPDF_Annot* pAnnot)
{
	







	












}

void CAmdEdt_PageViewImpl::RePositionPopups()
{
	
	AmdMediaPlayerRepositionForView(this);
	if (m_pAnnotPopupWnd) {
		m_pAnnotPopupWnd->ResetPos();
	}
	








}
void CAmdEdt_PageViewImpl::UpdateAnnotPopupContents()
{
	if (m_pAnnotPopupWnd) {
		m_pAnnotPopupWnd->UpdateContents();
	}
	








}
void CAmdEdt_PageViewImpl::AddSelectedContent(iAmdEdt_ContentSelectionNode* pNode)
{
	m_lsSelections.Add(pNode);
}
int CAmdEdt_PageViewImpl::GetSelectedContentCount()
{
	return m_lsSelections.GetSize();
}
iAmdEdt_ContentSelectionNode* CAmdEdt_PageViewImpl::GetSelectedContent(int iCon)
{
	return m_lsSelections[iCon];
}
int CAmdEdt_PageViewImpl::RemoveSelectedContent(int nType, void* data)
{
	int nSels = m_lsSelections.GetSize();
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_ContentSelectionNode* p = m_lsSelections[i];
		if (p && p->GetDataType() == nType && p->GetData() == data) {
			m_lsSelections.RemoveAt(i);
			return TRUE;
		}
	}

	return FALSE;
}
void CAmdEdt_PageViewImpl::ClearSelectedContent()
{
	int nSels = m_lsSelections.GetSize();
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_ContentSelectionNode* p = m_lsSelections[i];
		if (p) {
			p->Release();
		}
	}
	m_lsSelections.RemoveAll();
}
BOOL CAmdEdt_PageViewImpl::IsSelectedContent(int nType, void* data)
{
	int nSels = m_lsSelections.GetSize();
	for (int i = 0; i < nSels; i++) {
		iAmdEdt_ContentSelectionNode* p = m_lsSelections[i];
		if (p && p->GetDataType() == nType && p->GetData() == data) {
			return TRUE;
		}
	}

	return FALSE;
}
int CAmdEdt_PageViewImpl::GenerateObjID()
{
	srand((unsigned)time(NULL));
	return rand();
}
int CAmdEdt_PageViewImpl::AddBookmark(const CString& csTitle, float x, float y, float z)
{
	int iPage = GetPageViewIndex();
	return m_pView->AddBookmark(iPage, csTitle, x, y, z);
}
void CAmdEdt_PageViewImpl::InsertTrailMark()
{
	LANGID id = CAmdEdt_LanguageMgr::GetDefaultLanguage();

	IPDF_Page* pPDPage = GetPDPage();
	if (pPDPage) {
		if (!pPDPage->IsParsed()) {
			pPDPage->ParseContent();
		}
		
		
		IPDF_Font* pPDFont = NULL;
		if (id == LANGUAGE_NAME_CHINESE_SIMPLIFIED){
			CString csFont = L"ËÎÌå";
			LOGFONTW lf;
			memset(&lf, 0, sizeof(LOGFONTW));
			lf.lfCharSet = 134;
			memcpy(lf.lfFaceName, (LPCWSTR)csFont, csFont.GetLength() * sizeof(WCHAR));
			
			lf.lfPitchAndFamily = 0;
			lf.lfWeight = FW_NORMAL;
			pPDFont = this->GetDocument()->GetPDDoc()->AddWinFont(&lf, 0, TRUE);
		}
		
		if (NULL == pPDFont) {
			float xScale, yScale;
			theApp.GetCurDPIScale(xScale, yScale);
			float scale = min(xScale, yScale);
			LOGFONT lfFont;
			memset(&lfFont, 0, sizeof(lfFont));
			VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
			int iFont = theApp.GetFontMapper()->FindFont(lfFont.lfFaceName);
			if (iFont > 0) {
				pPDFont = theApp.GetFontMapper()->AddFontToPDF(this->GetDocument()->GetPDDoc(), iFont);
			}
			else {
				pPDFont = this->GetDocument()->GetPDDoc()->AddWinFont(&lfFont, 0, TRUE);
			}
		}
		
		CString csTip = L"Modified by ArkoPDF\rClick to Remove it now";
		
		
		const CString strWmUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/pricing"));
		CStringA csUrl = CStringA((LPCWSTR)strWmUrl);
		

		
		if (id == LANGUAGE_NAME_CHINESE_SIMPLIFIED) {
			csTip = L"ArkoPDF\rµã»÷ÒÆ³ýË®Ó¡";
			
			
			const CString strWmAcct = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/account"));
			csUrl = CStringA((LPCWSTR)strWmAcct);
		}
		
		pPDPage->AddTrailmark(csTip, pPDFont, 16, csUrl, 120.f, 60.f);

	}
}
BOOL CAmdEdt_PageViewImpl::RemoveTrailMark()
{
	if (m_bRemovedTrailMark) {
		return FALSE;
	}
	IPDF_Page* pPDPage = GetPDPage();
	if (pPDPage) {
		int n = 0;
		if (pPDPage->ExistTrailmark()) {
			if (!pPDPage->IsParsed()) {
				pPDPage->ParseContent();
			}
			 n = pPDPage->RemoveTrailmark();
			 m_bRemovedTrailMark = TRUE;
		}
		return n;
	}
	return FALSE;
}
