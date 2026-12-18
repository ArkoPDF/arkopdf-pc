#include "pch.h"
#include "pagecrop_preview.h"
#include "pagecrop_dlg.h"
#include "../SkinMgr/SkinMgr.h"


CAmdEdt_CropPrevView::CAmdEdt_CropPrevView()
{
	m_uStatus = 0;
	m_pPage = NULL;
	m_nPages = 0;
	m_pPrevBmp = NULL;
	m_pDisplayMatrix = NULL;
	m_bLBtn = FALSE;
	m_iDragRect = -1;
	m_bSplit = FALSE;
	m_nDragH = -1;
	m_nDragV = -1;
	m_nHoverAdd = 0;

	m_TopMargin = 0.f;
	m_BottomMargin = 0.f;
	m_LeftMargin = 0.f;
	m_RightMargin = 0.f;
}
CAmdEdt_CropPrevView::~CAmdEdt_CropPrevView()
{
	if (m_pDisplayMatrix) {
		m_pDisplayMatrix->Release();
	}
	if (m_pPrevBmp) {
		m_pPrevBmp->Release();
	}
}

BEGIN_MESSAGE_MAP(CAmdEdt_CropPrevView, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_WM_SETCURSOR()
	
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	
END_MESSAGE_MAP()

int CAmdEdt_CropPrevView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;


	return 0;
}
BOOL CAmdEdt_CropPrevView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_CropPrevView::OnDestroy()
{
	CWnd::OnDestroy();
}

void CAmdEdt_CropPrevView::CalcDisplayMatrix()
{
	if (NULL == m_pPage) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(rcClient);
	rcClient.DeflateRect(8, 8);
	int nRotate = m_pPage->GetRotate();
	float fPrevRate = float(rcClient.Height()) / float(rcClient.Width());
	PDSDK_FloatRect rcMedia;
	m_pPage->GetMediaBox(&rcMedia);

	if (NULL == m_pDisplayMatrix) {
		m_pDisplayMatrix = PDSDK_NewMatrix();
	}
	m_pDisplayMatrix->Set(1, 0, 0, 1, 0, 0);

	float scale = 0;
	switch (nRotate)
	{
	case 0:
	{
		float rate = rcMedia.Height() / rcMedia.Width();
		if (fPrevRate > rate) {
			scale = float(rcClient.Width()) / rcMedia.Width();
		}
		else {
			scale = float(rcClient.Height()) / rcMedia.Height();
		}
		m_pDisplayMatrix->Scale(scale, -scale);
		m_pDisplayMatrix->Translate(0, rcMedia.Height() * scale);
		m_pDisplayMatrix->Translate(-rcMedia.left*scale, rcMedia.bottom*scale);
	}
		break;
	case 1:
	{
		float rate = rcMedia.Width() /	rcMedia.Height();
		if (fPrevRate > rate) {
			scale = float(rcClient.Width()) / rcMedia.Height();
		}
		else {
			scale = float(rcClient.Height()) / rcMedia.Width();
		}
		m_pDisplayMatrix->Scale(scale, -scale);
		IPDF_Matrix* pRotateMatrix = PDSDK_NewMatrix(0, 1, -1, 0, 0, 0);
		m_pDisplayMatrix->Translate(0, rcMedia.Height() * scale);
		m_pDisplayMatrix->Concat(pRotateMatrix);
		m_pDisplayMatrix->Translate(rcMedia.Height() * scale, 0);
		m_pDisplayMatrix->Translate(-rcMedia.bottom*scale, -rcMedia.left*scale);
		pRotateMatrix->Release();
	}
		break;
	case 2:
	{
		float rate = rcMedia.Height() / rcMedia.Width();
		if (fPrevRate > rate) {
			scale = float(rcClient.Width()) / rcMedia.Width();
		}
		else {
			scale = float(rcClient.Height()) / rcMedia.Height();
		}
		m_pDisplayMatrix->Scale(scale, -scale);
		m_pDisplayMatrix->Translate(0, rcMedia.Height() * scale);

		IPDF_Matrix* pRotateMatrix = PDSDK_NewMatrix(-1, 0, 0, -1, 0, 0);
		m_pDisplayMatrix->Concat(pRotateMatrix);
		m_pDisplayMatrix->Translate(rcMedia.Width() * scale, rcMedia.Height() * scale);
		m_pDisplayMatrix->Translate(rcMedia.left*scale , -rcMedia.bottom*scale);
		pRotateMatrix->Release();
	}
		break;
	case 3:
	{
		float rate = rcMedia.Width() / rcMedia.Height();
		if (fPrevRate > rate) {
			scale = float(rcClient.Width()) / rcMedia.Height();
		}
		else {
			scale = float(rcClient.Height()) / rcMedia.Width();
		}
		m_pDisplayMatrix->Scale(scale, -scale);
		m_pDisplayMatrix->Translate(0, rcMedia.Height() * scale);

		IPDF_Matrix* pRotateMatrix = PDSDK_NewMatrix(0, -1, 1, 0, 0, 0);
		m_pDisplayMatrix->Concat(pRotateMatrix);
		m_pDisplayMatrix->Translate(0, rcMedia.Width() * scale);
		m_pDisplayMatrix->Translate(rcMedia.bottom*scale, rcMedia.left*scale);
		pRotateMatrix->Release();
	}
		break;
	default:
		break;
	}
}
void CAmdEdt_CropPrevView::CalcPreviewRect()
{
	if (NULL == m_pPage) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(rcClient);	
	rcClient.DeflateRect(m_bSplit ? 24 : 8, m_bSplit ? 24 : 8);
	float fPrevRate = float(rcClient.Height()) / float(rcClient.Width());
	PDSDK_FloatRect rcMedia;
	m_pPage->GetMediaBox(&rcMedia);
	int nRotate = m_pPage->GetRotate();
	switch (nRotate)
	{
	case 1:
	case 3:
	{
		float temp = rcMedia.left;
		rcMedia.left = rcMedia.bottom;
		rcMedia.bottom = temp;
		temp = rcMedia.right;
		rcMedia.right = rcMedia.top;
		rcMedia.top = temp;
	}
		break;
	default:
		break;
	}
	float scale = 0.f;
	int x = 0;
	int y = 0;
	float rate = rcMedia.Height() / rcMedia.Width();
	if (fPrevRate > rate) {
		scale = float(rcClient.Width()) / rcMedia.Width();
		x = rcClient.left;
		y = rcClient.top + (rcClient.Height() - rcMedia.Height()*scale) / 2 + 0.5f;
	}
	else {
		scale = float(rcClient.Height()) / rcMedia.Height();
		x = rcClient.left + (rcClient.Width() - rcMedia.Width()*scale) / 2 + 0.5f;
		y = rcClient.top;
	}
	m_rcPageView.SetRect(x, y, int(x + rcMedia.Width()*scale), int(y + rcMedia.Height()*scale));
}
void CAmdEdt_CropPrevView::GetCropSize(float& w, float& h)
{
	PDSDK_FloatRect rcMedia;
	m_pPage->GetMediaBox(&rcMedia);
	int nRotate = m_pPage->GetRotate();
	switch (nRotate)
	{
	case 1:
	case 3:
	{
		float temp = rcMedia.left;
		rcMedia.left = rcMedia.bottom;
		rcMedia.bottom = temp;
		temp = rcMedia.right;
		rcMedia.right = rcMedia.top;
		rcMedia.top = temp;
	}
	break;
	default:
		break;
	}
	PDSDK_FloatRect rcCrop = rcMedia;
	if (!m_rcCrop.IsRectEmpty()) {
		if (m_pDisplayMatrix) {
			IPDF_Matrix* pRev = PDSDK_NewMatrix();
			pRev->SetReverse(m_pDisplayMatrix);
			
			rcCrop.left = m_rcCrop.left;
			rcCrop.top = m_rcCrop.top;
			rcCrop.bottom = m_rcCrop.bottom;
			rcCrop.right = m_rcCrop.right;
			pRev->TransformRect(&rcCrop);
			rcCrop.Normalize();
			pRev->Release();
		}
	}
	w = rcCrop.Width();
	h = rcCrop.Height();
}
void CAmdEdt_CropPrevView::SetMargin(float top, float bottom, float left, float right)
{
	m_TopMargin = top;
	m_BottomMargin = bottom;
	m_LeftMargin = left;
	m_RightMargin = right;
	PDSDK_FloatRect rcMedia;
	m_pPage->GetMediaBox(&rcMedia);
	int nRotate = m_pPage->GetRotate();
	switch (nRotate)
	{
	case 1:
	case 3:
	{
		float temp = rcMedia.left;
		rcMedia.left = rcMedia.bottom;
		rcMedia.bottom = temp;
		temp = rcMedia.right;
		rcMedia.right = rcMedia.top;
		rcMedia.top = temp;
	}
	break;
	default:
		break;
	}

	PDSDK_FloatRect rcCrop;
	rcCrop.left = rcMedia.left + left;
	rcCrop.bottom = rcMedia.bottom + bottom;
	rcCrop.right = rcMedia.right - right;
	rcCrop.top = rcMedia.top - top;

	if (m_pDisplayMatrix) {
		m_pDisplayMatrix->TransformRect(&rcCrop);
		m_rcCrop.SetRect(rcCrop.left + 0.5f, rcCrop.top + 0.5f, rcCrop.right + 0.5f, rcCrop.bottom + 0.5f);
		m_rcCrop.NormalizeRect();
		m_rcCrop.OffsetRect(m_rcPageView.left, m_rcPageView.top);
		this->Invalidate();
	}
}

static void _GetDragRect(CRect rcCrop, CArray<CRect, CRect>& arrRect) {
	CRect rcLT(rcCrop.left, rcCrop.top, rcCrop.left, rcCrop.top);
	rcLT.InflateRect(4, 4);
	arrRect.Add(rcLT);

	CRect rcTM(rcCrop.left + rcCrop.Width() / 2, rcCrop.top, rcCrop.left + rcCrop.Width() / 2, rcCrop.top);
	rcTM.InflateRect(4, 4);
	arrRect.Add(rcTM);

	CRect rcRT(rcCrop.right, rcCrop.top, rcCrop.right, rcCrop.top);
	rcRT.InflateRect(4, 4);
	arrRect.Add(rcRT);

	CRect rcRM(rcCrop.right, rcCrop.top + rcCrop.Height() / 2, rcCrop.right, rcCrop.top + rcCrop.Height() / 2);
	rcRM.InflateRect(4, 4);
	arrRect.Add(rcRM);

	CRect rcRB(rcCrop.right, rcCrop.bottom, rcCrop.right, rcCrop.bottom);
	rcRB.InflateRect(4, 4);
	arrRect.Add(rcRB);

	CRect rcBM(rcCrop.left + rcCrop.Width() / 2, rcCrop.bottom, rcCrop.left + rcCrop.Width() / 2, rcCrop.bottom);
	rcBM.InflateRect(4, 4);
	arrRect.Add(rcBM);

	CRect rcLB(rcCrop.left, rcCrop.bottom, rcCrop.left, rcCrop.bottom);
	rcLB.InflateRect(4, 4);
	arrRect.Add(rcLB);

	CRect rcLM(rcCrop.left, rcCrop.top + rcCrop.Height() / 2, rcCrop.left, rcCrop.top + rcCrop.Height() / 2);
	rcLM.InflateRect(4, 4);
	arrRect.Add(rcLM);
	
}
void CAmdEdt_CropPrevView::DrawCropBox(CDC* pDC)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CPen pen;
	pen.CreatePen(PS_SOLID, 1, pSkinMgr->m_clrCropBoxBorder.ToCOLORREF());
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(m_rcCrop.left, m_rcCrop.top);
	pDC->LineTo(m_rcCrop.right, m_rcCrop.top);
	pDC->LineTo(m_rcCrop.right, m_rcCrop.bottom);
	pDC->LineTo(m_rcCrop.left, m_rcCrop.bottom);
	pDC->LineTo(m_rcCrop.left, m_rcCrop.top);
	pDC->SelectObject(pOldPen);
	pen.DeleteObject();

	
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 

	CArray<CRect, CRect> arrRects;
	_GetDragRect(m_rcCrop, arrRects);
	int nRects = arrRects.GetSize();
	
	for (int i = 0; i < nRects; i++) {
		CRect rc = arrRects.GetAt(i);
		
		SolidBrush solidBrush(pSkinMgr->m_clrCropBoxDragBtnBg); 
		g.FillEllipse(&solidBrush, rc.left, rc.top, rc.Width(), rc.Height());
		Pen pen(pSkinMgr->m_clrCropBoxDragBtnBorder, 1); 
		g.DrawEllipse(&pen, rc.left, rc.top, rc.Width(), rc.Height());
	}
}
static void _DrawBoundRect(CDC* pDC, CRect& rect, int line_width) {
	CPen pen;
	pen.CreatePen(PS_SOLID, line_width, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
	CPen* pOldPen = (CPen*)pDC->SelectObject(&pen);
	pDC->MoveTo(rect.left, rect.top);
	pDC->LineTo(rect.right - line_width, rect.top);
	pDC->LineTo(rect.right - line_width, rect.bottom - line_width);
	pDC->LineTo(rect.left, rect.bottom - line_width);
	pDC->LineTo(rect.left, rect.top);

	pDC->SelectObject(pOldPen);
	pen.DeleteObject();
}

static void _DrawCropedArea(Gdiplus::Graphics& g, CRect rcMedia, CRect rcCrop) {

	CRect rcTop = rcMedia;
	rcTop.bottom = rcCrop.top;

	CRect rcB = rcMedia;
	rcB.top = rcCrop.bottom;

	CRect rcR = rcMedia;
	rcR.left = rcCrop.right;
	rcR.top = rcCrop.top;
	rcR.bottom = rcCrop.bottom;

	CRect rcL = rcMedia;
	rcL.right = rcCrop.left;
	rcL.top = rcCrop.top;
	rcL.bottom = rcCrop.bottom;
	
	Color clrBg = CSkinMgr::Get()->m_clrCropedAreaBg;
	CSkinMgr::FilleRect(g, rcTop, clrBg, FALSE);
	CSkinMgr::FilleRect(g, rcR, clrBg, FALSE);
	CSkinMgr::FilleRect(g, rcB, clrBg, FALSE);
	CSkinMgr::FilleRect(g, rcL, clrBg, FALSE);
}
void CAmdEdt_CropPrevView::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 


	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CSkinMgr::Get()->m_clrDlgBlockBg.ToCOLORREF());;


	memDC.FillSolidRect(m_rcPageView.left, m_rcPageView.top, m_rcPageView.Width(), m_rcPageView.Height(), RGB(255, 255, 255));
	
	


	if (NULL == m_pPrevBmp && m_pPage != NULL) {
		int width = m_rcPageView.Width();
		int height = m_rcPageView.Height();
		m_pPrevBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
		m_pPrevBmp->Clear(COLOR_ARGB_MAKE(255, 255, 255, 255));
		IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
		pRender->Create(m_pPage, m_pDisplayMatrix);
		RENDER_OPTION opt;
		opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
		opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		pRender->Render(m_pPrevBmp, m_pDisplayMatrix, &opt);
		IPDF_AnnotList* pAnnots = m_pPage->LoadAnnotList();
		if (pAnnots) {
			int nAnnots = pAnnots->Count();
			for (int i = 0; i < nAnnots; i++) {
				IPDF_Annot* pAnnot = pAnnots->GetAnnot(i);
				pAnnot->DrawAnnot(m_pPage, m_pPrevBmp, m_pDisplayMatrix, ANNOT_APPEARANCE_NORMAL);
			}
			pAnnots->Release();
		}
		pRender->Release();
	}
	

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	if (pWinDC) {
		pWinDC->Attach(memDC.GetSafeHdc());
		if (m_pPrevBmp) pWinDC->SetDIBits(m_pPrevBmp, m_rcPageView.left, m_rcPageView.top);

		pWinDC->Release();
	}
	_DrawBoundRect(&memDC, m_rcPageView, 1);
	if (m_bSplit) {
		DrawSplitOverlay(g, &memDC);
	}
	else {
		_DrawCropedArea(g, m_rcPageView, m_rcCrop);
		DrawCropBox(&memDC);
	}


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmdEdt_CropPrevView::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;



	CalcPreviewRect();
	CalcDisplayMatrix();
	if (m_pPrevBmp) {
		m_pPrevBmp->Release();
		m_pPrevBmp = NULL;
	}

}

static void _SetDragCursor(int iRect) {
	if (iRect >= 0) {
		switch (iRect)
		{
		case 0:
			::SetCursor(::LoadCursor(NULL, IDC_SIZENWSE));
			break;
		case 1:
			::SetCursor(::LoadCursor(NULL, IDC_SIZENS));
			break;
		case 2:
			::SetCursor(::LoadCursor(NULL, IDC_SIZENESW));
			break;
		case 3:
			::SetCursor(::LoadCursor(NULL, IDC_SIZEWE));
			break;
		case 4:
			::SetCursor(::LoadCursor(NULL, IDC_SIZENWSE));
			break;
		case 5:
			::SetCursor(::LoadCursor(NULL, IDC_SIZENS));
			break;
		case 6:
			::SetCursor(::LoadCursor(NULL, IDC_SIZENESW));
			break;
		case 7:
			::SetCursor(::LoadCursor(NULL, IDC_SIZEWE));
			break;
		case 8:
			::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
			break;
		default:
			::SetCursor(::LoadCursor(NULL, IDC_ARROW));
			break;
		}
	}
}
void CAmdEdt_CropPrevView::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_bSplit) {
		int nAdd = HitTestAdd(point);
		
		
		if (nAdd == 1) { m_split.AddVSmart(0.5f, 0.06f); NotifySplitChanged(); Invalidate(FALSE); return; }
		if (nAdd == 2) { m_split.AddHSmart(0.5f, 0.06f); NotifySplitChanged(); Invalidate(FALSE); return; }
		BOOL bH = FALSE;
		int iRemove = HitTestRemove(point, bH);
		if (iRemove >= 0) {
			if (bH) m_split.RemoveH(iRemove); else m_split.RemoveV(iRemove);
			NotifySplitChanged(); Invalidate(FALSE); return;
		}
		int iLine = HitTestLine(point, bH);
		if (iLine >= 0) {
			if (bH) m_nDragH = iLine; else m_nDragV = iLine;
			SetCapture(); return;
		}
		return;
	}
	m_bLBtn = TRUE;
	m_ptLBtn = point;
	m_ptMove = point;
	this->SetCapture();
	CArray<CRect, CRect> arrRects;
	_GetDragRect(m_rcCrop, arrRects);
	int nRects = arrRects.GetSize();
	for (int i = 0; i < nRects; i++) {
		CRect rc = arrRects.GetAt(i);
		if (rc.PtInRect(point)) {
			m_iDragRect = i;
			break;
		}
	}
	if (m_iDragRect < 0) {
		if (m_rcCrop.PtInRect(point)) {
			m_iDragRect = nRects;
		}
	}
	if (m_iDragRect >= 0) {
		_SetDragCursor(m_iDragRect);
	}

	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_CropPrevView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bSplit) {
		if (m_nDragH >= 0 || m_nDragV >= 0) {
			::ReleaseCapture();
			m_nDragH = -1;
			m_nDragV = -1;
			m_split.Normalize();
			NotifySplitChanged();
			Invalidate(FALSE);
		}
		return;
	}
	if (m_bLBtn) {
		::ReleaseCapture();
	}
	m_bLBtn = FALSE;
	m_iDragRect = -1;
	m_ptMove.x = 0;
	m_ptMove.y = 0;

	
	if (m_pDisplayMatrix) {
		IPDF_Matrix* pRevMatrix = PDSDK_NewMatrix();
		pRevMatrix->SetReverse(m_pDisplayMatrix);
		PDSDK_FloatRect rcCrop(m_rcCrop.left, m_rcCrop.bottom, m_rcCrop.right, m_rcCrop.top);
		pRevMatrix->TransformRect(&rcCrop);

		PDSDK_FloatRect rcMidea(m_rcPageView.left, m_rcPageView.bottom, m_rcPageView.right, m_rcPageView.top);
		pRevMatrix->TransformRect(&rcMidea);

		pRevMatrix->Release();

		m_TopMargin = rcMidea.top - rcCrop.top;
		m_BottomMargin = rcCrop.bottom - rcMidea.bottom;
		m_LeftMargin = rcCrop.left - rcMidea.left;
		m_RightMargin = rcMidea.right - rcCrop.right;

		CCropPageDlg* pDlg = (CCropPageDlg*)this->GetParent();
		if (pDlg) {
			pDlg->UpdateMargins(m_TopMargin, m_BottomMargin, m_LeftMargin, m_RightMargin);
		}
	}

	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_CropPrevView::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_bSplit) {
		if (m_nDragH >= 0) {
			float t = (float)(point.y - m_rcPageView.top) / (float)m_rcPageView.Height();
			if (t < 0.02f) t = 0.02f;
			if (t > 0.98f) t = 0.98f;
			m_split.fH[m_nDragH] = t;
			m_split.Normalize();
			NotifySplitChanged(); Invalidate(FALSE);
		}
		else if (m_nDragV >= 0) {
			float t = (float)(point.x - m_rcPageView.left) / (float)m_rcPageView.Width();
			if (t < 0.02f) t = 0.02f;
			if (t > 0.98f) t = 0.98f;
			m_split.fV[m_nDragV] = t;
			m_split.Normalize();
			NotifySplitChanged(); Invalidate(FALSE);
		}
		else {
			int nOld = m_nHoverAdd;
			m_nHoverAdd = HitTestAdd(point);
			if (nOld != m_nHoverAdd) Invalidate(FALSE);
		}
		return;
	}
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}

	if (m_bLBtn) {
		if (m_iDragRect >= 0) {
			switch (m_iDragRect)
			{
			case 0:
			{
				m_rcCrop.left = point.x;
				m_rcCrop.top = point.y;
			}
				break;
			case 1:
			{
				m_rcCrop.top = point.y;
			}
				break;
			case 2:
			{
				m_rcCrop.right = point.x;
				m_rcCrop.top = point.y;
			}
				break;
			case 3:
			{
				m_rcCrop.right = point.x;
				
			}
				break;
			case 4:
			{
				m_rcCrop.right = point.x;
				m_rcCrop.bottom = point.y;
			}
				break;
			case 5:
			{
				m_rcCrop.bottom = point.y;
			}
				break;
			case 6:
			{
				m_rcCrop.left = point.x;
				m_rcCrop.bottom = point.y;
			}
				break;
			case 7:
			{
				m_rcCrop.left = point.x;
			}
				break;
			case 8:
			{
				CRect rc = m_rcCrop;
				int dx = point.x - m_ptMove.x;
				int dy = point.y - m_ptMove.y;
				rc.OffsetRect(dx, dy);
				if (rc.left < m_rcPageView.left
					|| rc.right > m_rcPageView.right
					|| rc.top < m_rcPageView.top
					|| rc.bottom > m_rcPageView.bottom) {
					dx = 0;
					dy = 0;
				}
				if (dx != 0 || dy != 0) {
					m_rcCrop.OffsetRect(dx, dy);
				}
				

			}
				break;
			default:
				break;
			}
			if (m_rcCrop.left < m_rcPageView.left) {
				m_rcCrop.left = m_rcPageView.left;
			}
			if (m_rcCrop.right > m_rcPageView.right) {
				m_rcCrop.right = m_rcPageView.right;
			}
			if (m_rcCrop.top < m_rcPageView.top) {
				m_rcCrop.top = m_rcPageView.top;
			}
			if (m_rcCrop.bottom > m_rcPageView.bottom) {
				m_rcCrop.bottom = m_rcPageView.bottom;
			}
			m_rcCrop.NormalizeRect();
			this->Invalidate();
		}
	}
	m_ptMove = point;
	
	if (m_iDragRect >= 0) {
		_SetDragCursor(m_iDragRect);
	}
	else {
		int iRect = -1;

		CArray<CRect, CRect> arrRects;
		_GetDragRect(m_rcCrop, arrRects);
		int nRects = arrRects.GetSize();
		for (int i = 0; i < nRects; i++) {
			CRect rc = arrRects.GetAt(i);
			if (rc.PtInRect(point)) {
				iRect = i;
				break;
			}
		}
		if (iRect >= 0) {
			_SetDragCursor(iRect);
		}
		else {
			if (m_rcCrop.PtInRect(point)) {
				::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
			}
		}
	}
		
	
	
	CWnd::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_CropPrevView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus = 0;
	m_bLBtn = FALSE;
	m_iDragRect = -1;
	m_ptLBtn.x = 0;
	m_ptLBtn.y = 0;
	m_ptMove.x = 0;
	m_ptMove.y = 0;
	return 0;
}




static void _SortArr(float* a, int n)
{
	for (int i = 0; i < n; ++i)
		for (int j = i + 1; j < n; ++j)
			if (a[j] < a[i]) { float s = a[i]; a[i] = a[j]; a[j] = s; }
}

void AmdSplitModel::Reset(int nRows, int nCols)
{
	nH = nV = 0;
	if (nRows > 1 && nRows - 1 <= AMD_SPLIT_MAX_LINES)
		for (int i = 1; i < nRows; ++i) fH[nH++] = (float)i / (float)nRows;
	if (nCols > 1 && nCols - 1 <= AMD_SPLIT_MAX_LINES)
		for (int i = 1; i < nCols; ++i) fV[nV++] = (float)i / (float)nCols;
}

void AmdSplitModel::Normalize()
{
	_SortArr(fH, nH);
	_SortArr(fV, nV);
}

static bool _PlaceSoft(float* a, int& n, float t, float gap)
{
	_SortArr(a, n);
	if (n >= AMD_SPLIT_MAX_LINES) return false;
	bool bRoom = true;
	for (int i = 0; i < n; ++i)
		if (fabsf(a[i] - t) < gap) { bRoom = false; break; }
	if (!bRoom) {
		float fBest = -1.f, fMid = 0.5f, fPrev = 0.f;
		for (int i = 0; i <= n; ++i) {
			float fNext = (i < n) ? a[i] : 1.f;
			if (fNext - fPrev > fBest) { fBest = fNext - fPrev; fMid = (fPrev + fNext) * 0.5f; }
			fPrev = fNext;
		}
		t = fMid;
	}
	a[n++] = t;
	_SortArr(a, n);
	return true;
}

bool AmdSplitModel::AddHSmart(float t, float gap) { return _PlaceSoft(fH, nH, t, gap); }
bool AmdSplitModel::AddVSmart(float t, float gap) { return _PlaceSoft(fV, nV, t, gap); }

void AmdSplitModel::RemoveH(int i)
{
	if (i < 0 || i >= nH) return;
	for (int k = i; k < nH - 1; ++k) fH[k] = fH[k + 1];
	--nH;
}

void AmdSplitModel::RemoveV(int i)
{
	if (i < 0 || i >= nV) return;
	for (int k = i; k < nV - 1; ++k) fV[k] = fV[k + 1];
	--nV;
}


static const int kSplitPad  = 24;
static const int kSplitAddR = 7;
static const int kSplitDelR = 5;
static const int kSplitHit  = 4;

void CAmdEdt_CropPrevView::GetAddRects(CRect& rcTop, CRect& rcLeft) const
{
	const int cx = (m_rcPageView.left + m_rcPageView.right) / 2;
	const int cy = (m_rcPageView.top + m_rcPageView.bottom) / 2;
	rcTop.SetRect(cx - kSplitAddR, m_rcPageView.top - kSplitPad,
		cx + kSplitAddR, m_rcPageView.top - kSplitPad + 2 * kSplitAddR);
	rcLeft.SetRect(m_rcPageView.left - kSplitPad, cy - kSplitAddR,
		m_rcPageView.left - kSplitPad + 2 * kSplitAddR, cy + kSplitAddR);
}

int CAmdEdt_CropPrevView::HitTestAdd(CPoint pt) const
{
	CRect rcTop, rcLeft;
	GetAddRects(rcTop, rcLeft);
	rcTop.InflateRect(3, 3);
	rcLeft.InflateRect(3, 3);
	if (rcTop.PtInRect(pt)) return 1;
	if (rcLeft.PtInRect(pt)) return 2;
	return 0;
}

CRect CAmdEdt_CropPrevView::GetRemoveRect(CPoint pt, BOOL bHorizontal, int i) const
{
	CRect rc;
	if (bHorizontal) {
		int y = m_rcPageView.top + (int)(m_split.fH[i] * m_rcPageView.Height());
		int x = m_rcPageView.right + kSplitPad;
		rc.SetRect(x - kSplitDelR, y - kSplitDelR, x + kSplitDelR, y + kSplitDelR);
	}
	else {
		int x = m_rcPageView.left + (int)(m_split.fV[i] * m_rcPageView.Width());
		int y = m_rcPageView.bottom + kSplitPad;
		rc.SetRect(x - kSplitDelR, y - kSplitDelR, x + kSplitDelR, y + kSplitDelR);
	}
	return rc;
}

int CAmdEdt_CropPrevView::HitTestRemove(CPoint pt, BOOL& bHorizontal) const
{
	for (int i = 0; i < m_split.nH; ++i)
		if (GetRemoveRect(pt, TRUE, i).PtInRect(pt)) { bHorizontal = TRUE; return i; }
	for (int i = 0; i < m_split.nV; ++i)
		if (GetRemoveRect(pt, FALSE, i).PtInRect(pt)) { bHorizontal = FALSE; return i; }
	return -1;
}

int CAmdEdt_CropPrevView::HitTestLine(CPoint pt, BOOL& bHorizontal) const
{
	for (int i = 0; i < m_split.nH; ++i) {
		int y = m_rcPageView.top + (int)(m_split.fH[i] * m_rcPageView.Height());
		if (abs(pt.y - y) <= kSplitHit && pt.x >= m_rcPageView.left && pt.x <= m_rcPageView.right) {
			bHorizontal = TRUE;
			return i;
		}
	}
	for (int i = 0; i < m_split.nV; ++i) {
		int x = m_rcPageView.left + (int)(m_split.fV[i] * m_rcPageView.Width());
		if (abs(pt.x - x) <= kSplitHit && pt.y >= m_rcPageView.top && pt.y <= m_rcPageView.bottom) {
			bHorizontal = FALSE;
			return i;
		}
	}
	return -1;
}

void CAmdEdt_CropPrevView::DrawSplitOverlay(Gdiplus::Graphics& g, CDC* pDC)
{
	const COLORREF clr = CSkinMgr::Get()->m_clrTextMainHilight.ToCOLORREF();

	CPen penLine(PS_DOT, 1, clr);
	CPen* pOldPen = pDC->SelectObject(&penLine);
	for (int i = 0; i < m_split.nH; ++i) {
		int y = m_rcPageView.top + (int)(m_split.fH[i] * m_rcPageView.Height());
		pDC->MoveTo(m_rcPageView.left - 6, y);
		pDC->LineTo(m_rcPageView.right + 6, y);
	}
	for (int i = 0; i < m_split.nV; ++i) {
		int x = m_rcPageView.left + (int)(m_split.fV[i] * m_rcPageView.Width());
		pDC->MoveTo(x, m_rcPageView.top - 6);
		pDC->LineTo(x, m_rcPageView.bottom + 6);
	}
	pDC->SelectObject(pOldPen);

	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Color clrNode;
	clrNode.SetFromCOLORREF(clr);
	auto drawNode = [&](const CRect& rc, LPCWSTR pszText) {
		Gdiplus::GraphicsState st = g.Save();
		g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
		Gdiplus::SolidBrush brFill(Gdiplus::Color(255, 255, 255, 255));
		Gdiplus::Pen pen(clrNode, 1.0f);
		g.FillEllipse(&brFill, (REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
		g.DrawEllipse(&pen, (REAL)rc.left + 0.5f, (REAL)rc.top + 0.5f,
			(REAL)rc.Width() - 1.0f, (REAL)rc.Height() - 1.0f);
		Gdiplus::RectF rf((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
		CSkinMgr::DrawText(g, pszText, rf, TRUE, FALSE, TRUE, clrNode,
			pSkinMgr->m_csFontMain, rc.Height() * 0.8f * 0.75f, FontStyleBold);
		g.Restore(st);
	};

	CRect rcTop, rcLeft;
	GetAddRects(rcTop, rcLeft);
	drawNode(rcTop, L"+");
	drawNode(rcLeft, L"+");
	for (int i = 0; i < m_split.nH; ++i) {
		drawNode(GetRemoveRect(CPoint(), TRUE, i), L"x");
	}
	for (int i = 0; i < m_split.nV; ++i) {
		drawNode(GetRemoveRect(CPoint(), FALSE, i), L"x");
	}
}

BOOL CAmdEdt_CropPrevView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	if (m_bSplit) {
		CPoint pt;
		::GetCursorPos(&pt);
		ScreenToClient(&pt);
		if (HitTestAdd(pt)) { ::SetCursor(::LoadCursor(NULL, IDC_HAND)); return TRUE; }
		BOOL bH = FALSE;
		if (HitTestRemove(pt, bH) >= 0) { ::SetCursor(::LoadCursor(NULL, IDC_HAND)); return TRUE; }
		if (HitTestLine(pt, bH) >= 0) {
			::SetCursor(::LoadCursor(NULL, bH ? IDC_SIZENS : IDC_SIZEWE));
			return TRUE;
		}
	}
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

void CAmdEdt_CropPrevView::NotifySplitChanged()
{
	CCropPageDlg* pDlg = (CCropPageDlg*)this->GetParent();
	if (pDlg) pDlg->OnSplitChanged();
}

void CAmdEdt_CropPrevView::SetSplitMode(BOOL bSplit)
{
	if (m_bSplit == bSplit) return;
	m_bSplit = bSplit;
	m_nDragH = -1;
	m_nDragV = -1;
	m_nHoverAdd = 0;
	CalcPreviewRect();
	CalcDisplayMatrix();
	if (m_pPrevBmp) {
		m_pPrevBmp->Release();
		m_pPrevBmp = NULL;
	}
	Invalidate(FALSE);
}

void CAmdEdt_CropPrevView::ReloadPage(IPDF_Page* pPage)
{
	m_pPage = pPage;
	
	
	if (m_pPage && !m_pPage->IsParsed()) {
		m_pPage->ParseContent();
	}
	if (m_pPrevBmp) {
		m_pPrevBmp->Release();
		m_pPrevBmp = NULL;
	}
	CalcPreviewRect();
	CalcDisplayMatrix();
	Invalidate(FALSE);
}

void CAmdEdt_CropPrevView::ResetSplit(int nRows, int nCols)
{
	m_split.Reset(nRows, nCols);
	Invalidate(FALSE);
}
