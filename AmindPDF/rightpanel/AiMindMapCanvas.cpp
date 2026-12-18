#include "pch.h"
#include "AiMindMapCanvas.h"
#include "../AmindPDF.h"        
#include "../Amd_Language.h"    
#include "../resource.h"        
#include "aipanel/AiPanelTheme.h"   
#include "../SkinMgr/SkinMgr.h"     
#include <afxdlgs.h>            






namespace {


const float kBezierPenWidth = 1.4f;


const Gdiplus::Color kEdgeColor(115, 0x94, 0xa3, 0xb8);


const Gdiplus::Color kCanvasBg(255, 0x0b, 0x14, 0x24);


const Gdiplus::Color kRootBorder(178, 0x6d, 0x60, 0xff);
const Gdiplus::Color kRootFill(38, 0x6d, 0x60, 0xff);


const Gdiplus::Color kNodeBorder(26, 255, 255, 255);
const Gdiplus::Color kNodeFill(13, 255, 255, 255);

const Gdiplus::Color kRootText(255, 0xff, 0xff, 0xff);
const Gdiplus::Color kNodeText(255, 0xe2, 0xe8, 0xf0);   


const Gdiplus::Color kSpinColor(255, 0x6d, 0x60, 0xff);



const Gdiplus::Color kToolBtnFill(20, 255, 255, 255);
const Gdiplus::Color kToolBtnFillHot(46, 255, 255, 255);
const Gdiplus::Color kToolBtnBorder(38, 255, 255, 255);
const Gdiplus::Color kToolBtnBorderHot(92, 255, 255, 255);
const Gdiplus::Color kToolBtnText(255, 0xe2, 0xe8, 0xf0);   


const int kToolPad   = 8;    
const int kToolH     = 26;   
const int kToolSquare = 32;  
const int kToolGap   = 6;    


CString _MindText(UINT nId)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
}






BOOL GetEncoderClsid(const WCHAR* pwszMime, CLSID* pClsid)
{
	UINT nNum = 0, nSize = 0;
	if (Gdiplus::GetImageEncodersSize(&nNum, &nSize) != Gdiplus::Ok || nSize == 0) {
		return FALSE;
	}
	std::vector<BYTE> buf(nSize);
	Gdiplus::ImageCodecInfo* pInfo = (Gdiplus::ImageCodecInfo*)&buf[0];
	if (Gdiplus::GetImageEncoders(nNum, nSize, pInfo) != Gdiplus::Ok) {
		return FALSE;
	}
	for (UINT i = 0; i < nNum; ++i) {
		if (wcscmp(pInfo[i].MimeType, pwszMime) == 0) {
			*pClsid = pInfo[i].Clsid;
			return TRUE;
		}
	}
	return FALSE;
}




int WalkLayout(int i, int nDepth, int nRowBase,
               std::vector<CAiMindMapCanvas::LayoutNode>& nodes,
               const std::vector<std::vector<int> >& children)
{
	nodes[i].nDepth = nDepth;

	const std::vector<int>& kids = children[i];
	if (kids.empty()) {
		nodes[i].nRow = nRowBase;
		return 1;
	}

	int nUsed = 0;
	for (size_t k = 0; k < kids.size(); ++k) {
		nUsed += WalkLayout(kids[k], nDepth + 1, nRowBase + nUsed, nodes, children);
	}
	nodes[i].nRow = (nodes[kids.front()].nRow + nodes[kids.back()].nRow) / 2;
	return nUsed;
}

} 









static void AddRoundedRect(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& rc, float r);

BEGIN_MESSAGE_MAP(CAiMindMapCanvas, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	ON_WM_CAPTURECHANGED()
	ON_WM_SETCURSOR()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
END_MESSAGE_MAP()

CAiMindMapCanvas::CAiMindMapCanvas()
	: m_nContentW(0)
	, m_nContentH(0)
	, m_nMaxDepth(0)
	, m_nMaxRow(0)
	, m_fZoom(0.9f)          
	, m_nScrollX(0)
	, m_nScrollY(0)
	, m_nSpinPhase(0)
	, m_nHotBtn(0)
	, m_bTracking(FALSE)
	, m_bDragging(FALSE)
{
}

CAiMindMapCanvas::~CAiMindMapCanvas()
{
}

BOOL CAiMindMapCanvas::Create(DWORD dwStyle, const RECT& rect, CWnd* pParent, UINT nID)
{
	
	LPCTSTR pszClass = ::AfxRegisterWndClass(CS_DBLCLKS,
	                                           ::LoadCursor(NULL, IDC_ARROW),
	                                           NULL, NULL);
	return CWnd::Create(pszClass, NULL, dwStyle, rect, pParent, nID);
}

int CAiMindMapCanvas::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}
	return 0;
}

BOOL CAiMindMapCanvas::OnEraseBkgnd(CDC* )
{
	
	return TRUE;
}

void CAiMindMapCanvas::SetTree(const CString& csRoot, const Node* pNodes, int nCount)
{
	m_arrNodes.clear();
	m_csRoot = csRoot;

	
	LayoutNode root;
	root.csId = _T("__mind_root__");
	root.csLabel = csRoot;
	root.csParent.Empty();
	root.nDepth = 0;
	root.nRow = 0;
	m_arrNodes.push_back(root);

	for (int i = 0; i < nCount; ++i) {
		LayoutNode n;
		n.csId = pNodes[i].csId;
		n.csLabel = pNodes[i].csLabel;
		n.csParent = pNodes[i].csParent;
		n.nDepth = 0;
		n.nRow = 0;
		m_arrNodes.push_back(n);
	}

	Layout();
	RecalcContentSize();
	
	ZoomToFit();

	UpdateScrollbars();
	if (GetSafeHwnd()) {
		Invalidate(FALSE);
	}
}

void CAiMindMapCanvas::ClearTree()
{
	m_arrNodes.clear();
	m_csRoot.Empty();
	m_nContentW = m_nContentH = 0;
	if (GetSafeHwnd()) {
		UpdateScrollbars();
		Invalidate(FALSE);
	}
}

void CAiMindMapCanvas::SetPlaceholder(const CString& csText)
{
	if (m_csPlaceholder == csText) {
		return;   
	}
	m_csPlaceholder = csText;
	if (GetSafeHwnd()) {
		Invalidate(FALSE);
	}
}

void CAiMindMapCanvas::SetSpinPhase(int nPhase)
{
	if (m_nSpinPhase == nPhase) {
		return;
	}
	m_nSpinPhase = nPhase;
	
	
	if (GetSafeHwnd()) {
		Invalidate(FALSE);
	}
}

void CAiMindMapCanvas::SetExportBaseName(const CString& csBase)
{
	m_csExportBase = csBase;
}





void CAiMindMapCanvas::LayoutToolbar()
{
	CRect rc;
	GetClientRect(&rc);

	const int y = rc.bottom - kToolPad - kToolH;
	int x = rc.left + kToolPad;

	m_rcBtnZoomIn.SetRect(x, y, x + kToolSquare, y + kToolH);
	x += kToolSquare + kToolGap;

	m_rcBtnZoomOut.SetRect(x, y, x + kToolSquare, y + kToolH);
	x += kToolSquare + kToolGap;

	



	int nW = 64;
	CDC* pDC = GetDC();
	if (pDC != NULL) {
		CFont* pApp = theApp.GetDlgFont();
		CFont* pOld = (pApp != NULL && pApp->GetSafeHandle() != NULL)
		                  ? pDC->SelectObject(pApp) : NULL;
		nW = pDC->GetTextExtent(_MindText(IDS_AI_MINDMAP_EXPORT)).cx + 22;
		if (pOld != NULL) {
			pDC->SelectObject(pOld);
		}
		ReleaseDC(pDC);
	}
	if (nW < 48) {
		nW = 48;
	}
	m_rcBtnExport.SetRect(x, y, x + nW, y + kToolH);
}

int CAiMindMapCanvas::HitToolbar(CPoint pt)
{
	
	if (m_arrNodes.empty()) {
		return 0;
	}
	if (!m_rcBtnZoomIn.IsRectEmpty() && m_rcBtnZoomIn.PtInRect(pt)) return 1;
	if (!m_rcBtnZoomOut.IsRectEmpty() && m_rcBtnZoomOut.PtInRect(pt)) return 2;
	if (!m_rcBtnExport.IsRectEmpty() && m_rcBtnExport.PtInRect(pt)) return 3;
	return 0;
}

void CAiMindMapCanvas::DrawToolbar(Gdiplus::Graphics& g)
{
	
	
	if (m_arrNodes.empty()) {
		return;
	}

	LayoutToolbar();

	







	const aipanel::Theme& th = aipanel::Theme::Get();

	const int ids[3] = { 1, 2, 3 };
	const CRect* rcs[3] = { &m_rcBtnZoomIn, &m_rcBtnZoomOut, &m_rcBtnExport };

	for (int i = 0; i < 3; ++i) {
		const CRect& rc = *rcs[i];
		const bool bHot = (m_nHotBtn == ids[i]);

		
		CSkinMgr::DrawRoundRect(g, rc, 6.0f, 1,
		                        bHot ? kToolBtnBorderHot : kToolBtnBorder, TRUE,
		                        bHot ? kToolBtnFillHot : kToolBtnFill);

		const CString cs = (ids[i] == 1) ? CString(_T("+"))
		                 : (ids[i] == 2) ? CString(_T("−"))   
		                                 : _MindText(IDS_AI_MINDMAP_EXPORT);
		Gdiplus::RectF rf((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
		                  (Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
		CSkinMgr::DrawText(g, cs, rf, TRUE, FALSE, TRUE,
		                   kToolBtnText, th.FontFamily(), th.EmBody(),
		                   Gdiplus::FontStyleRegular);
	}
}

void CAiMindMapCanvas::DoExport()
{
	if (m_arrNodes.empty()) {
		return;   
	}

	
	RecalcContentSize();
	const int nW = m_nContentW;
	const int nH = m_nContentH;
	if (nW <= 0 || nH <= 0) {
		return;
	}

	CString csDefault = m_csExportBase.IsEmpty() ? CString(_T("mindmap")) : m_csExportBase;
	csDefault += _T(".png");

	CFileDialog dlg(FALSE, _T("png"), csDefault,
	                OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY,
	                _T("PNG (*.png)|*.png||"), this);
	if (dlg.DoModal() != IDOK) {
		return;
	}

	



	const int kSuper = 2;
	Gdiplus::Bitmap bmp(nW * kSuper, nH * kSuper, PixelFormat32bppARGB);
	if (bmp.GetLastStatus() != Gdiplus::Ok) {
		return;
	}
	{
		Gdiplus::Graphics g(&bmp);
		g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
		g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
		g.Clear(kCanvasBg);
		g.ScaleTransform((Gdiplus::REAL)kSuper, (Gdiplus::REAL)kSuper);
		RenderTree(g);
	}

	CLSID clsid;
	if (!GetEncoderClsid(L"image/png", &clsid)) {
		AfxMessageBox(_MindText(IDS_ERR_GENERIC), MB_ICONINFORMATION);
		return;
	}
	if (bmp.Save(dlg.GetPathName(), &clsid, NULL) != Gdiplus::Ok) {
		
		AfxMessageBox(_MindText(IDS_ERR_GENERIC), MB_ICONINFORMATION);
	}
}

int CAiMindMapCanvas::FindIndexById(const CString& csId) const
{
	const int n = (int)m_arrNodes.size();
	for (int i = 0; i < n; ++i) {
		if (m_arrNodes[i].csId == csId) {
			return i;
		}
	}
	return -1;
}

void CAiMindMapCanvas::Layout()
{
	m_nMaxDepth = 0;
	m_nMaxRow = 0;

	const int n = (int)m_arrNodes.size();
	if (n == 0) {
		return;
	}

	std::vector<std::vector<int> > children(n);
	for (int i = 1; i < n; ++i) {
		
		
		
		int p = 0;
		if (!m_arrNodes[i].csParent.IsEmpty()) {
			p = FindIndexById(m_arrNodes[i].csParent);
			if (p < 0) {
				p = 0;   
			}
		}
		children[p].push_back(i);
	}

	WalkLayout(0, 0, 0, m_arrNodes, children);

	for (int i = 0; i < n; ++i) {
		if (m_arrNodes[i].nDepth > m_nMaxDepth) m_nMaxDepth = m_arrNodes[i].nDepth;
		if (m_arrNodes[i].nRow   > m_nMaxRow)   m_nMaxRow   = m_arrNodes[i].nRow;
	}
}

void CAiMindMapCanvas::RecalcContentSize()
{
	
	m_nContentW = kPad * 2 + (m_nMaxDepth + 1) * kGX + kRW;
	m_nContentH = kPad * 2 + (m_nMaxRow + 1) * kGY;
}

void CAiMindMapCanvas::SetZoom(float fZoom)
{
	if (fZoom < 0.4f) fZoom = 0.4f;      
	if (fZoom > 3.0f) fZoom = 3.0f;      
	m_fZoom = fZoom;
	UpdateScrollbars();
	if (GetSafeHwnd()) {
		Invalidate(FALSE);
	}
}

void CAiMindMapCanvas::ZoomToFit()
{
	if (!GetSafeHwnd() || m_nContentW <= 0) {
		return;
	}
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 1) {
		return;
	}
	float fFit = (float)(rc.Width() - 2) / (float)m_nContentW;
	if (fFit > 0.9f) {
		fFit = 0.9f;               
	}
	SetZoom(fFit);
}

void CAiMindMapCanvas::UpdateScrollbars()
{
	if (!GetSafeHwnd()) {
		return;
	}
	CRect rc;
	GetClientRect(&rc);

	const int nW = (int)(m_nContentW * m_fZoom);
	const int nH = (int)(m_nContentH * m_fZoom);

	





	int nMaxX = nW - rc.Width();
	int nMaxY = nH - rc.Height();
	if (nMaxX < 0) nMaxX = 0;
	if (nMaxY < 0) nMaxY = 0;
	if (m_nScrollX > nMaxX) m_nScrollX = nMaxX;
	if (m_nScrollY > nMaxY) m_nScrollY = nMaxY;
	if (m_nScrollX < 0) m_nScrollX = 0;
	if (m_nScrollY < 0) m_nScrollY = 0;

	SCROLLINFO si = { sizeof(si) };
	si.fMask  = SIF_ALL;
	si.nMin   = 0;
	si.nMax   = (nW > 0) ? nW - 1 : 0;
	si.nPage  = rc.Width();
	si.nPos   = m_nScrollX;
	SetScrollInfo(SB_HORZ, &si, TRUE);

	si.nMax  = (nH > 0) ? nH - 1 : 0;
	si.nPage = rc.Height();
	si.nPos  = m_nScrollY;
	SetScrollInfo(SB_VERT, &si, TRUE);
}

void CAiMindMapCanvas::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	
	LayoutToolbar();
	UpdateScrollbars();
	







	Invalidate(FALSE);
}

BOOL CAiMindMapCanvas::HandleWheel(UINT nFlags, short zDelta)
{
	if (zDelta == 0) {
		return TRUE;
	}

	
	if (nFlags & MK_CONTROL) {
		const float fStep = (zDelta > 0) ? 0.2f : -0.2f;
		SetZoom(m_fZoom + fStep);
		return TRUE;
	}

	
	const int nLines = 3 * kGY;
	m_nScrollY -= (zDelta / WHEEL_DELTA) * nLines;
	UpdateScrollbars();
	Invalidate(FALSE);
	return TRUE;
}

BOOL CAiMindMapCanvas::OnMouseWheel(UINT nFlags, short zDelta, CPoint )
{
	return HandleWheel(nFlags, zDelta);
}

void CAiMindMapCanvas::OnHScroll(UINT nSBCode, UINT , CScrollBar* )
{
	CRect rc;
	GetClientRect(&rc);
	const int nLine = kGY;
	switch (nSBCode) {
	case SB_LINELEFT:   m_nScrollX -= nLine; break;
	case SB_LINERIGHT:  m_nScrollX += nLine; break;
	case SB_PAGELEFT:   m_nScrollX -= rc.Width(); break;
	case SB_PAGERIGHT:  m_nScrollX += rc.Width(); break;
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION: {
		SCROLLINFO si = { sizeof(si) };
		si.fMask = SIF_TRACKPOS;
		if (GetScrollInfo(SB_HORZ, &si)) {
			m_nScrollX = si.nTrackPos;
		}
		break;
	}
	default:
		return;
	}
	UpdateScrollbars();
	Invalidate(FALSE);
}

void CAiMindMapCanvas::OnVScroll(UINT nSBCode, UINT , CScrollBar* )
{
	CRect rc;
	GetClientRect(&rc);
	const int nLine = kGY;
	switch (nSBCode) {
	case SB_LINEUP:     m_nScrollY -= nLine; break;
	case SB_LINEDOWN:   m_nScrollY += nLine; break;
	case SB_PAGEUP:     m_nScrollY -= rc.Height(); break;
	case SB_PAGEDOWN:   m_nScrollY += rc.Height(); break;
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION: {
		SCROLLINFO si = { sizeof(si) };
		si.fMask = SIF_TRACKPOS;
		if (GetScrollInfo(SB_VERT, &si)) {
			m_nScrollY = si.nTrackPos;
		}
		break;
	}
	default:
		return;
	}
	UpdateScrollbars();
	Invalidate(FALSE);
}

static void AddRoundedRect(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& rc, float r)
{
	const float d = r * 2.0f;
	path.AddArc(rc.X, rc.Y, d, d, 180.0f, 90.0f);
	path.AddArc(rc.GetRight() - d, rc.Y, d, d, 270.0f, 90.0f);
	path.AddArc(rc.GetRight() - d, rc.GetBottom() - d, d, d, 0.0f, 90.0f);
	path.AddArc(rc.X, rc.GetBottom() - d, d, d, 90.0f, 90.0f);
	path.CloseFigure();
}












void CAiMindMapCanvas::RenderTree(Gdiplus::Graphics& g)
{
	const int n = (int)m_arrNodes.size();
	if (n > 0) {
		
		Gdiplus::Font* pFont = NULL;
		LOGFONT lf;
		memset(&lf, 0, sizeof(lf));
		CFont* pAppFont = theApp.GetDlgFont();
		if (pAppFont != NULL && pAppFont->GetSafeHandle() != NULL
			&& pAppFont->GetLogFont(&lf)) {
			Gdiplus::REAL em = (Gdiplus::REAL)(lf.lfHeight < 0 ? -lf.lfHeight : lf.lfHeight);
			if (em < 1.0f) em = 12.0f;
			Gdiplus::FontFamily family(lf.lfFaceName);
			if (family.IsAvailable()) {
				pFont = new Gdiplus::Font(&family, em, Gdiplus::FontStyleRegular,
				                          Gdiplus::UnitPixel);
			}
		}
		if (pFont == NULL) {
			pFont = new Gdiplus::Font(Gdiplus::FontFamily::GenericSansSerif(),
			                          12.0f, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
		}

		
		Gdiplus::Pen penEdge(kEdgeColor, kBezierPenWidth);
		for (int i = 1; i < n; ++i) {
			const LayoutNode& c = m_arrNodes[i];
			if (c.csLabel.IsEmpty()) {
				continue;   
			}
			int p = 0;
			if (!c.csParent.IsEmpty()) {
				p = FindIndexById(c.csParent);
				if (p < 0) {
					continue;   
				}
			}
			const LayoutNode& par = m_arrNodes[p];

			const Gdiplus::REAL x1 = (Gdiplus::REAL)(par.nDepth * kGX + kPad + kRW);
			const Gdiplus::REAL y1 = (Gdiplus::REAL)(par.nRow * kGY + kPad + kRH / 2);
			const Gdiplus::REAL x2 = (Gdiplus::REAL)(c.nDepth * kGX + kPad);
			const Gdiplus::REAL y2 = (Gdiplus::REAL)(c.nRow * kGY + kPad + kRH / 2);
			const Gdiplus::REAL mx = (x1 + x2) / 2.0f;

			Gdiplus::GraphicsPath path;
			path.AddBezier(x1, y1, mx, y1, mx, y2, x2, y2);
			g.DrawPath(&penEdge, &path);
		}

		
		Gdiplus::StringFormat fmt;
		fmt.SetFormatFlags(Gdiplus::StringFormatFlagsLineLimit | Gdiplus::StringFormatFlagsNoWrap);
		fmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
		fmt.SetAlignment(Gdiplus::StringAlignmentNear);
		fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);

		for (int i = 0; i < n; ++i) {
			const LayoutNode& node = m_arrNodes[i];
			if (node.csLabel.IsEmpty()) {
				continue;
			}
			const bool bRoot = (i == 0);

			Gdiplus::RectF rcBox((Gdiplus::REAL)(node.nDepth * kGX + kPad),
			                     (Gdiplus::REAL)(node.nRow * kGY + kPad),
			                     (Gdiplus::REAL)kRW, (Gdiplus::REAL)kRH);

			Gdiplus::GraphicsPath path;
			AddRoundedRect(path, rcBox, (Gdiplus::REAL)kRadius);

			Gdiplus::SolidBrush brushFill(bRoot ? kRootFill : kNodeFill);
			Gdiplus::Pen penBorder(bRoot ? kRootBorder : kNodeBorder, 1.0f);
			g.FillPath(&brushFill, &path);
			g.DrawPath(&penBorder, &path);

			Gdiplus::RectF rcText(rcBox.X + 8.0f, rcBox.Y, rcBox.Width - 16.0f, rcBox.Height);
			Gdiplus::SolidBrush brushText(bRoot ? kRootText : kNodeText);
			g.DrawString(node.csLabel, -1, pFont, rcText, &fmt, &brushText);
		}

		delete pFont;
	}
}





void CAiMindMapCanvas::OnLButtonDown(UINT nFlags, CPoint point)
{
	const int nHit = HitToolbar(point);
	if (nHit == 1) {
		ZoomIn();
		return;
	}
	if (nHit == 2) {
		ZoomOut();
		return;
	}
	if (nHit == 3) {
		DoExport();
		return;
	}
	





	if (!m_arrNodes.empty()) {
		m_bDragging = TRUE;
		m_ptDragLast = point;
		SetCapture();
		return;
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CAiMindMapCanvas::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDragging) {
		m_bDragging = FALSE;
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		return;
	}
	CWnd::OnLButtonUp(nFlags, point);
}

void CAiMindMapCanvas::OnCaptureChanged(CWnd* pWnd)
{
	




	m_bDragging = FALSE;
	CWnd::OnCaptureChanged(pWnd);
}

void CAiMindMapCanvas::OnMouseMove(UINT nFlags, CPoint point)
{
	






	if (m_bDragging) {
		const int dx = point.x - m_ptDragLast.x;
		const int dy = point.y - m_ptDragLast.y;
		m_ptDragLast = point;
		m_nScrollX -= dx;
		m_nScrollY -= dy;
		UpdateScrollbars();
		Invalidate(FALSE);
		return;   
	}

	






	if (!m_bTracking) {
		TRACKMOUSEEVENT tme;
		memset(&tme, 0, sizeof(tme));
		tme.cbSize = sizeof(tme);
		tme.dwFlags = TME_LEAVE;
		tme.hwndTrack = GetSafeHwnd();
		if (::TrackMouseEvent(&tme)) {
			m_bTracking = TRUE;
		}
	}

	const int nHot = HitToolbar(point);
	if (nHot != m_nHotBtn) {
		m_nHotBtn = nHot;
		Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CAiMindMapCanvas::OnMouseLeave()
{
	m_bTracking = FALSE;
	if (m_nHotBtn != 0) {
		m_nHotBtn = 0;
		Invalidate(FALSE);
	}
	CWnd::OnMouseLeave();
}

BOOL CAiMindMapCanvas::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	
	if (nHitTest == HTCLIENT) {
		CPoint pt;
		::GetCursorPos(&pt);
		ScreenToClient(&pt);
		if (HitToolbar(pt) != 0) {
			::SetCursor(::LoadCursor(NULL, IDC_HAND));
			return TRUE;
		}
		
		if (!m_arrNodes.empty()) {
			::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));
			return TRUE;
		}
	}
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

void CAiMindMapCanvas::OnPaint()
{
	CPaintDC dc(this);

	CRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsRectEmpty()) {
		return;
	}

	
	Gdiplus::Bitmap bmp(rcClient.Width(), rcClient.Height(), PixelFormat32bppARGB);
	Gdiplus::Graphics g(&bmp);
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
	g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
	g.Clear(kCanvasBg);

	





	if (m_arrNodes.empty() && !m_csPlaceholder.IsEmpty()) {
		const aipanel::Theme& th = aipanel::Theme::Get();
		



		int nText = 0, nTmpH = 0;
		CSkinMgr::MeasureText(g, m_csPlaceholder, th.FontFamily(), th.EmBody(),
		                      Gdiplus::FontStyleRegular, nText, nTmpH);
		nText += 1;

		const int nR   = 7;                        
		const int nD   = nR * 2;
		const int nGap = 8;
		int nLeft = (rcClient.Width() - (nD + nGap + nText)) / 2;
		if (nLeft < 4) {
			nLeft = 4;                             
		}
		const int nSpinTop = (rcClient.Height() - nD) / 2;

		




		Gdiplus::Pen penSpin(kSpinColor, 1.8f);
		g.DrawArc(&penSpin, (Gdiplus::REAL)nLeft, (Gdiplus::REAL)nSpinTop,
		          (Gdiplus::REAL)nD, (Gdiplus::REAL)nD,
		          (Gdiplus::REAL)m_nSpinPhase, 90.0f);

		








		Gdiplus::RectF rfPh((Gdiplus::REAL)(nLeft + nD + nGap), 0.0f,
		                    (Gdiplus::REAL)(rcClient.Width() - (nLeft + nD + nGap)),
		                    (Gdiplus::REAL)rcClient.Height());
		CSkinMgr::DrawText(g, m_csPlaceholder, rfPh, FALSE, FALSE, TRUE,
		                   kNodeText, th.FontFamily(), th.EmBody(),
		                   Gdiplus::FontStyleRegular);
	}

	
	
	g.ScaleTransform(m_fZoom, m_fZoom);
	g.TranslateTransform((Gdiplus::REAL)-m_nScrollX, (Gdiplus::REAL)-m_nScrollY);

	



	RenderTree(g);

	




	g.ResetTransform();
	DrawToolbar(g);

	Gdiplus::Graphics screen(dc.GetSafeHdc());
	screen.DrawImage(&bmp, 0, 0);
}
