#include "pch.h"
#include "resource.h"
#include "MultipleDlgList.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"
#include "Amd_Language.h"
#include <uxtheme.h>
#include "widgets/scrollbar.h"

CMultiDlgListItem::CMultiDlgListItem(CWnd* pParent)
{
	m_pParent = pParent;
	
	m_nState = LIST_ITEM_STATE_NORMAL;
	m_nProcessState = LIST_ITEM_PROCESS_NONE;
	m_nProg = 0;

	m_iHoveringBtn = -1;

	int n = LIST_ITEM_BTN_DEL + 1;
	for (int i = 0; i < n; i++) {
		m_lsBtnRects[i] = NULL;
	}
	

}
CMultiDlgListItem::~CMultiDlgListItem()
{
	int n = LIST_ITEM_BTN_DEL + 1;
	for (int i = 0; i < n; i++) {
		delete m_lsBtnRects[i];
		m_lsBtnRects[i] = NULL;
	}
}
void CMultiDlgListItem::SetRect(LPCRECT lpRect)
{
	m_rect = *lpRect;

	int w = 24;
	int nSpace = 8;
	int margin = 12;
	int left = m_rect.right - margin - (3 * nSpace) - (4 * w);
	int top = m_rect.top + (m_rect.Height() - w) / 2;
	int n = LIST_ITEM_BTN_DEL;
	for (int i = 0; i <= n; i++) {
		m_lsBtnRects[i] = new CRect(left, top, left + w, top + w);
		left += nSpace + w;
	}

}
int CMultiDlgListItem::HitBtn(CPoint point)
{
	int n = LIST_ITEM_BTN_DEL + 1;
	for (int i = 0; i < n; i++) {
		if (m_lsBtnRects[i]->PtInRect(point)) {
			return i;
		}
	}
	return -1;
}
static void _DrawTitleCheckBtn(CRect rcBtn, CDC* pDC, BOOL bChecked) {
	if (!bChecked) {
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, RGB(203, 203, 203));
		CPen* pOldPen = pDC->SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(RGB(250, 250, 250));
		CBrush* pBr = pDC->SelectObject(&br);
		pDC->Rectangle(rcBtn);
		br.DeleteObject();
		pDC->SelectObject(pBr);
		pen.DeleteObject();
		pDC->SelectObject(pOldPen);
	}
	else {
		pDC->FillSolidRect(rcBtn, RGB(192, 143, 255));
		CPen pen;
		pen.CreatePen(PS_SOLID, 2, RGB(250, 250, 250));
		CPen* pOldPen = pDC->SelectObject(&pen);
		int left = rcBtn.left + 4;
		int right = rcBtn.right - 4;
		int mid = rcBtn.left + rcBtn.Width() / 2 - 2;
		int top_left = rcBtn.top + rcBtn.Height() / 2;
		int bottom = rcBtn.top + rcBtn.Height() / 2 + 4;
		int top_right = rcBtn.top + rcBtn.Width() / 2 - 4;
		pDC->MoveTo(left, top_left);
		pDC->LineTo(mid, bottom);
		pDC->LineTo(right, top_right);
		pen.DeleteObject();
		pDC->SelectObject(pOldPen);
	}
}
void CMultiDlgListItem::DrawStatic(int index, int nMarginX, int nMarginY, CDC* pDC)
{
	CRect rcOld = m_rect;
	int dy = -rcOld.top;
	rcOld.OffsetRect(nMarginX, nMarginY + dy);
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	{
		Color clr_bg = pSkinMgr->m_clrMultiDlgItemBg ;
		Color clr_border =  pSkinMgr->m_clrMultiDlgItemBorder;

		CSkinMgr::DrawRoundRect(g, rcOld, 8, 1, clr_border, TRUE, clr_bg);
	}

	int nMarginH = 6;
	int left = rcOld.left;
	int top = rcOld.top;
	int bottom = rcOld.bottom;
	{
		int nIconW = 40;

		int nSpace = 6;
		CRect rcIcon = rcOld;
		rcIcon.left += nMarginH;
		rcIcon.right = rcIcon.left + nIconW;
		rcIcon.top = rcIcon.top + (rcOld.Height() - nIconW) / 2;
		rcIcon.bottom = rcIcon.top + nIconW;
		CSkinMgr::DrawRoundRect(g, rcIcon, 8, 1, pSkinMgr->m_clrMultiDlgItemIconBg,
			TRUE, pSkinMgr->m_clrMultiDlgItemIconBg);
		

		if (m_lsIcons.GetSize() == ICON_MULTIDLG_ITEM_FAIL + 1) {
			IPDF_DIBitmap* pBmp = m_lsIcons[ICON_MULTIDLG_ITEM_FILEICON];
			if (pBmp) {
				int l = rcIcon.left + (rcIcon.Width() - pBmp->GetWidth()) / 2;
				int t = rcIcon.top + (rcIcon.Height() - pBmp->GetHeight()) / 2;
				pWinDC->SetDIBits(pBmp, l, t, DIB_BLEND_NORMAL);
			}
		}
		
		top = rcIcon.top;
		bottom = top + nIconW;
		left = rcIcon.right + nSpace;
	}

	{
		CString csTitle = m_csFile;
		CString csPath;
		int nPos = m_csFile.ReverseFind(L'\\');
		if (nPos > 0) {
			csTitle = m_csFile.Right(m_csFile.GetLength() - nPos - 1);
			csPath = m_csFile.Left(nPos);
		}
		int wT = 0; int hT = 0;
		CSkinMgr::MeasureText(g, csTitle, pSkinMgr->m_csFontMain,
			12 * 0.75f, FontStyleRegular, wT, hT);
		CSkinMgr::DrawText(g, csTitle, left, top, pSkinMgr->m_clrMultiDlgItemTitle,
			pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

		RectF rf;
		rf.X = left; rf.Width = left + m_rect.Width() / 2;
		rf.Y = bottom - 16; rf.Height = 16;
		CSkinMgr::DrawText(g, csPath, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrMultiDlgItemFilePath,
			pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular);

		{
			CString csSize = m_csFileSize;
			int mW = 0; int mH = 0;
			CSkinMgr::MeasureText(g, csSize, pSkinMgr->m_csFontMain,
				10 * 0.75f, FontStyleRegular, mW, mH);
			RectF rf2;
			
			rf2.Width = mW; rf2.X = m_rect.right - nMarginH - mW;
			rf2.Y = top; rf2.Height = hT;

			CSkinMgr::DrawText(g, csSize, rf2, FALSE, TRUE, TRUE, pSkinMgr->m_clrMultiDlgItemFilePath,
				pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular, TRUE);
		}

	}

	pWinDC->Release();

}
void CMultiDlgListItem::Draw(int index, int nItems, BOOL bHovering, CDC* pDC)
{
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	{
		BOOL bHilight = bHovering || m_nProcessState == LIST_ITEM_PROCESS_PROCESSING
			|| IsChecked() ;
		Color clr_bg = (!bHilight) ?
			pSkinMgr->m_clrMultiDlgItemBg : pSkinMgr->m_clrMultiDlgItemBgHov;
		Color clr_border = (!bHilight) ?
			pSkinMgr->m_clrMultiDlgItemBorder : pSkinMgr->m_clrMultiDlgItemBorderHov;
		
		CSkinMgr::DrawRoundRect(g, m_rect, 8, 1, clr_border, TRUE, clr_bg);
	}

	int nMarginH = 6;
	int left = m_rect.left;
	int top = m_rect.top;
	int bottom = m_rect.bottom;
	{
		int nIconW = 40;

		int nSpace = 6;
		CRect rcIcon = m_rect;
		rcIcon.left += nMarginH;
		rcIcon.right = rcIcon.left + nIconW;
		rcIcon.top = rcIcon.top + (m_rect.Height() - nIconW) / 2;
		rcIcon.bottom = rcIcon.top + nIconW;
		CSkinMgr::DrawRoundRect(g, rcIcon, 8, 1, pSkinMgr->m_clrMultiDlgItemIconBg,
			TRUE, pSkinMgr->m_clrMultiDlgItemIconBg);
		
		
		if (m_lsIcons.GetSize() == ICON_MULTIDLG_ITEM_FAIL + 1) {
			IPDF_DIBitmap* pBmp = m_lsIcons[ICON_MULTIDLG_ITEM_FILEICON];
			if (pBmp) {
				int l = rcIcon.left + (rcIcon.Width() - pBmp->GetWidth()) / 2;
				int t = rcIcon.top + (rcIcon.Height() - pBmp->GetHeight()) / 2;
				pWinDC->SetDIBits(pBmp, l, t, DIB_BLEND_NORMAL);
			}
		}
		
		top = rcIcon.top;
		bottom = top + nIconW;
		left = rcIcon.right + nSpace;
	}

	int mW = 0; int mH = 0;
	{
		CString csTitle = m_csFile;
		CString csPath;
		int nPos = m_csFile.ReverseFind(L'\\');
		if (nPos > 0) {
			csTitle = m_csFile.Right(m_csFile.GetLength() - nPos - 1);
			csPath = m_csFile.Left(nPos);
		}
		int wT = 0; int hT = 0;
		CSkinMgr::MeasureText(g, csTitle, pSkinMgr->m_csFontMain,
			12 * 0.75f, FontStyleRegular, wT, hT);
		CSkinMgr::DrawText(g, csTitle, left, top, pSkinMgr->m_clrMultiDlgItemTitle,
			pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

		RectF rf;
		rf.X = left; rf.Width = left + m_rect.Width() / 2;
		rf.Y = bottom - 16; rf.Height = 16;
		CSkinMgr::DrawText(g, csPath, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrMultiDlgItemFilePath, 
			pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular);

		if ((!bHovering)
			&& (m_nProcessState == LIST_ITEM_PROCESS_NONE
			|| m_nProcessState == LIST_ITEM_PROCESS_PROCESSING)) {
			CString csSize = m_csFileSize;
			
			CSkinMgr::MeasureText(g, csSize, pSkinMgr->m_csFontMain,
				10 * 0.75f, FontStyleRegular, mW, mH);
			RectF rf2;
			
			rf2.Width = mW; rf2.X = m_rect.right - nMarginH - mW;
			rf2.Y = top; rf2.Height = hT;

			CSkinMgr::DrawText(g, csSize, rf2, FALSE, TRUE, TRUE, pSkinMgr->m_clrMultiDlgItemFilePath,
				pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular, TRUE);
		}
		
	}

	
	IPDF_DIBitmap* pProBmp = NULL;
	if (m_nProcessState == LIST_ITEM_PROCESS_SUCCESS) {
		pProBmp = m_lsIcons[ICON_MULTIDLG_ITEM_SUCCESS];
	}else if (m_nProcessState == LIST_ITEM_PROCESS_FAIL) {
		pProBmp = m_lsIcons[ICON_MULTIDLG_ITEM_FAIL];
	}
	else if(m_nProcessState == LIST_ITEM_PROCESS_PROCESSING){
		if (m_nProg > 0) {
			CRect rc = m_rect;
			rc.DeflateRect(2, 0);
			int r = rc.left + rc.Width() / 100.f * m_nProg + 0.5f;
			CSkinMgr::DrawLine(g, pSkinMgr->m_clrMultiDlgItemProgLine, 1,
				rc.left, rc.bottom, r, rc.bottom);

			int w, h = 0;
			CString csProg;
			csProg.Format(L"%d%%", m_nProg);
			CSkinMgr::MeasureText(g, csProg, pSkinMgr->m_csFontMain,
				10 * 0.75f, FontStyleRegular, w, h);
			RectF rf2;
			
			rf2.Width = w; rf2.X = m_rect.right - nMarginH - w;
			rf2.Y = bottom - 16; rf2.Height = h;
			CSkinMgr::DrawText(g, csProg, rf2, FALSE, TRUE, TRUE, 
				pSkinMgr->m_clrMultiDlgItemProgText,
				pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular, TRUE);
		}
	}
	if (pProBmp) {
		int left = m_rect.right - pProBmp->GetWidth() - 20;
		int top = m_rect.top + (m_rect.Height() - pProBmp->GetHeight()) / 2;
		pWinDC->SetDIBits(pProBmp, left, top);
	}

	
	
	if (bHovering 
		&& m_nProcessState == LIST_ITEM_PROCESS_NONE) {
		int icons[6] = { ICON_MULTIDLG_ITEM_UP,ICON_MULTIDLG_ITEM_UP_COLD,
		ICON_MULTIDLG_ITEM_DOWN , ICON_MULTIDLG_ITEM_DOWN_COLD,
		ICON_MULTIDLG_ITEM_OPEN, ICON_MULTIDLG_ITEM_DELETE };
		int nBtns = LIST_ITEM_BTN_DEL + 1;
		for (int i = 0; i < nBtns; i++) {
			BOOL bEnable = TRUE;
			if (i == 0) {
				bEnable = index > 1;
			}
			else if (i == 1) {
				bEnable = index < nItems;
			}
			Color clrBorder = (m_iHoveringBtn == i) ? pSkinMgr->m_clrMultiDlgItemBtnBorderHov : pSkinMgr->m_clrMultiDlgItemBtnBorder;
			Color clrBg = (m_iHoveringBtn == i) ? pSkinMgr->m_clrMultiDlgItemBtnBgHov : pSkinMgr->m_clrMultiDlgItemBtnBg;
			if (!bEnable) {
				clrBg = pSkinMgr->m_clrMultiDlgItemBtnBg;
				clrBorder = pSkinMgr->m_clrMultiDlgItemBtnBg;
			}
			CRect rcBtn = m_lsBtnRects[i];
			rcBtn.InflateRect(2, 2);
			CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1, clrBorder, TRUE, clrBg);
			
			int iIcon = -1;
			IPDF_DIBitmap* pBmp = NULL;
			switch (i)
			{
			case LIST_ITEM_BTN_UP:
			{
				iIcon = ICON_MULTIDLG_ITEM_UP;
				if (index - 1 == 0) {
					iIcon = ICON_MULTIDLG_ITEM_UP_COLD;
				}
				break;
			}
			case LIST_ITEM_BTN_DOWN:
			{
				iIcon = ICON_MULTIDLG_ITEM_DOWN;
				if (index == nItems) {
					iIcon = ICON_MULTIDLG_ITEM_DOWN_COLD;
				}
				break;
			}
			case LIST_ITEM_BTN_OPEN:
			{
				iIcon = ICON_MULTIDLG_ITEM_OPEN;
				
				break;
			}
			case LIST_ITEM_BTN_DEL:
			{
				iIcon = ICON_MULTIDLG_ITEM_DELETE;
				break;
			}
			default:
				break;
			}
			if (iIcon >= 0) {
				pBmp = m_lsIcons[iIcon];
				if (pBmp) {
					int l = rcBtn.left + (rcBtn.Width() - pBmp->GetWidth()) / 2;
					int t = rcBtn.top + (rcBtn.Height() - pBmp->GetHeight()) / 2;
					pWinDC->SetDIBits(pBmp, l, t, DIB_BLEND_NORMAL);
				}
			}
		}

	}
	pWinDC->Release();
	
}
static CString _FormatMultiDlgFileSize(const CString& csFile)
{
	WIN32_FILE_ATTRIBUTE_DATA fad;
	if (!::GetFileAttributesEx(csFile, GetFileExInfoStandard, &fad)) {
		return L"";
	}
	ULONGLONG nSize = ((ULONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
	CString cs;
	if (nSize >= 1024ULL * 1024ULL * 1024ULL) {
		cs.Format(L"%.2f GB", (double)nSize / (1024.0 * 1024.0 * 1024.0));
	}
	else if (nSize >= 1024ULL * 1024ULL) {
		cs.Format(L"%.2f MB", (double)nSize / (1024.0 * 1024.0));
	}
	else if (nSize >= 1024ULL) {
		cs.Format(L"%.2f KB", (double)nSize / 1024.0);
	}
	else {
		cs.Format(L"%I64u B", nSize);
	}
	return cs;
}
BOOL CMultiDlgListItem::Create(const CString& csFile,  CWnd* pParent)
{
	m_csFile = csFile;
	m_csFileSize = _FormatMultiDlgFileSize(m_csFile);
	
	return TRUE;
}


void CMultiDlgListItem::SetChecked(BOOL bChecked)
{
	m_nState = bChecked ? LIST_ITEM_STATE_SELECTED : LIST_ITEM_STATE_NORMAL;
}
BOOL CMultiDlgListItem::IsChecked()
{
	return m_nState == LIST_ITEM_STATE_SELECTED;
}
void CMultiDlgListItem::SetProcessState(int nState)
{
	if (m_nProcessState == nState) {
		return;
	}
	m_nProcessState = nState;

	CRect rc = m_rect;
	rc.InflateRect(4, 4);
	m_pParent->InvalidateRect(rc);
}
void CMultiDlgListItem::SetProcess(int nProg) 
{ 
	m_nProg = nProg; 
	CRect rc = m_rect;
	rc.InflateRect(4, 4);
	m_pParent->InvalidateRect(rc);
}

int CMultiDlgListItem::OnClickedAt(const CPoint& point)
{
	return HitBtn(point);
}
void CMultiDlgListItem::SetHoveringBtn(int iBtn)
{
	m_iHoveringBtn = iBtn;


}

void CMultiDlgListItem::SetImgList(const CTypedPtrArray<CPtrArray, IPDF_DIBitmap*>& ls) {
	m_lsIcons.RemoveAll();
	m_lsIcons.Append(ls);
}



CMutiDlg_FileListWnd::CMutiDlg_FileListWnd()
{
	m_uStatus = 0;
	m_pCurMouseOverItem = NULL;
	m_pLBtnDownItem = NULL;
	m_nOffsetY = 0;
	m_nItemHeight = 56;
	m_nItemSpace = 4;
	m_bLbtnDown = FALSE;

	m_pDragBmp = NULL;
	m_pInsertAfterItem = NULL;

	m_nInnerMarginH = 4;
	m_nInnerMarginV = 4;
	m_bDraging = FALSE;
	m_pNoFileIcon = NULL;
	m_pVScrollBar = NULL;
}
CMutiDlg_FileListWnd::~CMutiDlg_FileListWnd()
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p) {
			delete p;
		}
	}
	m_arrItems.RemoveAll();
	
	if (m_pDragBmp) {
		m_pDragBmp->DeleteObject();
		delete m_pDragBmp;
	}
	if (m_pVScrollBar) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}
}
BEGIN_MESSAGE_MAP(CMutiDlg_FileListWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	

	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()


static const int s_nMultiDlgScrollBarW = 10;
static const int s_nMultiDlgScrollBarSpace = 2;

int CMutiDlg_FileListWnd::GetViewHeight()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	return rcClient.Height() - 2 * m_nInnerMarginV;
}

int CMutiDlg_FileListWnd::GetContentHeight()
{
	int n = m_arrItems.GetSize();
	return (n > 0) ? (n * m_nItemHeight + (n - 1) * m_nItemSpace) : 0;
}

int CMutiDlg_FileListWnd::GetMaxScrollPos()
{
	return max(0, GetContentHeight() - GetViewHeight());
}

void CMutiDlg_FileListWnd::EnableScrollV()
{
	
	
	int n = m_arrItems.GetSize();
	int nContentH = GetContentHeight();
	int nViewH = GetViewHeight();

	CRect rcClient;
	GetClientRect(&rcClient);

	if (n == 0 || nContentH <= nViewH) {
		if (m_pVScrollBar) {
			delete m_pVScrollBar;
			m_pVScrollBar = NULL;
			Invalidate();
		}
		return;
	}

	if (!m_pVScrollBar) {
		m_pVScrollBar = new CAmdEdt_ScrollBar(this, SB_VERT);
	}
	CRect rcBar = rcClient;
	rcBar.DeflateRect(0, m_nInnerMarginV);
	rcBar.left = rcBar.right - s_nMultiDlgScrollBarW;
	m_pVScrollBar->SetRect(rcBar);
	
	m_pVScrollBar->SetScrollInfo(0, nContentH, nViewH);

	
	int nMax = max(0, nContentH - nViewH);
	if (-m_nOffsetY > nMax) {
		int nOld = m_nOffsetY;
		m_nOffsetY = -nMax;
		OffsetItemsV(m_nOffsetY - nOld);
	}
	m_pVScrollBar->SetScrollPos(-m_nOffsetY);
	Invalidate();
}

void CMutiDlg_FileListWnd::ScrollTo(int nPos)
{
	if (nPos == -m_nOffsetY) {
		if (m_pVScrollBar) {
			m_pVScrollBar->SetScrollPos(-m_nOffsetY);
		}
		return;
	}
	int nOldY = m_nOffsetY;
	m_nOffsetY = -nPos;
	OffsetItemsV(m_nOffsetY - nOldY);
	if (m_pVScrollBar) {
		m_pVScrollBar->SetScrollPos(-m_nOffsetY);
	}
	Invalidate();
}
int CMutiDlg_FileListWnd::CountSel()
{
	int nItems = m_arrItems.GetSize();
	int n = 0;
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p && p->IsChecked()) {
			++n;
		}
	}
	return n;
}
void CMutiDlg_FileListWnd::SelectAll(BOOL bSel)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p) {
			p->SetChecked(bSel);
		}
	}

	Invalidate();
}




static int _MultiDlgNaturalCmp(const CString& csA, const CString& csB)
{
	LPCTSTR p1 = (LPCTSTR)csA;
	LPCTSTR p2 = (LPCTSTR)csB;
	while (*p1 && *p2) {
		if (_istdigit(*p1) && _istdigit(*p2)) {
			while (*p1 == L'0' && _istdigit(p1[1])) {
				p1++;
			}
			while (*p2 == L'0' && _istdigit(p2[1])) {
				p2++;
			}
			LPCTSTR e1 = p1;
			LPCTSTR e2 = p2;
			while (_istdigit(*e1)) {
				e1++;
			}
			while (_istdigit(*e2)) {
				e2++;
			}
			int n1 = (int)(e1 - p1);
			int n2 = (int)(e2 - p2);
			if (n1 != n2) {
				return n1 - n2;
			}
			int c = _tcsncmp(p1, p2, n1);
			if (c != 0) {
				return c;
			}
			p1 = e1;
			p2 = e2;
			continue;
		}
		TCHAR c1 = (TCHAR)_totupper(*p1);
		TCHAR c2 = (TCHAR)_totupper(*p2);
		if (c1 != c2) {
			return (int)c1 - (int)c2;
		}
		p1++;
		p2++;
	}
	return (int)(*p1 - *p2);
}

static int __cdecl _MultiDlgSortItemCmp(const void* pA, const void* pB)
{
	CMultiDlgListItem* p1 = *(CMultiDlgListItem**)pA;
	CMultiDlgListItem* p2 = *(CMultiDlgListItem**)pB;
	if (!p1 || !p2) {
		return 0;
	}
	return _MultiDlgNaturalCmp(p1->GetFile(), p2->GetFile());
}

void CMutiDlg_FileListWnd::SortItemsByName()
{
	int n = m_arrItems.GetSize();
	if (n < 2) {
		return;
	}
	qsort(m_arrItems.GetData(), n, sizeof(CMultiDlgListItem*), _MultiDlgSortItemCmp);
	LayoutItems();
	if (m_nOffsetY != 0) {
		OffsetItemsV(m_nOffsetY);
	}
	EnableScrollV();
	Invalidate();
}

void CMutiDlg_FileListWnd::AddFile(const CString& csFile)
{
	
	int nItems = m_arrItems.GetSize();
	int nExistItems = nItems;
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p) {
			CString cs = p->GetFile();
			if (0 == cs.Compare(csFile)) {
				return;
			}
		}
	}
	if (m_lsIcons.GetSize() == 0) {
		CSkinMgr::Get()->LoadMultiDlgItemIcons(m_lsIcons);
	}
	
	
	CMultiDlgListItem* pNew = new CMultiDlgListItem(this);
	pNew->Create(csFile, this);
	pNew->SetImgList(m_lsIcons);
	m_arrItems.Add(pNew);
	LayoutItems();
	if (m_nOffsetY != 0) {
		OffsetItemsV(m_nOffsetY);
	}
	
	
	













	Invalidate();

	EnableScrollV();
}

void CMutiDlg_FileListWnd::RemoveItems()
{
	
	int nItems = m_arrItems.GetSize();
	for (int i = nItems - 1; i >= 0; i--) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p && p->IsChecked()) {
			m_arrItems.RemoveAt(i);
		}
	}
	m_arrItems.RemoveAll();
	m_nOffsetY = 0;
	m_pLBtnDownItem = NULL;
	m_pCurMouseOverItem = NULL;
	m_pInsertAfterItem = NULL;
	EnableScrollV();
	Invalidate();
}
void CMutiDlg_FileListWnd::RemoveItem(CMultiDlgListItem* pItem)
{
	
	int iRemoveAt = -1;
	int nItems = m_arrItems.GetSize();
	for (int i = nItems - 1; i >= 0; i--) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p && p == pItem) {
			m_arrItems.RemoveAt(i);
			iRemoveAt = i;
			break;
		}
	}
	if (m_pCurMouseOverItem == pItem) {
		m_pCurMouseOverItem = NULL;
	}
	if (m_pLBtnDownItem == pItem) {
		m_pLBtnDownItem = NULL;
	}
	nItems = m_arrItems.GetSize();
	if (nItems == 0) {
		m_nOffsetY = 0;
		EnableScrollV();
		Invalidate();
		return;
	}
	if (iRemoveAt >= 0) {
		int h = m_nItemHeight + m_nItemSpace;
		
		for (int i = iRemoveAt; i < nItems; i++) {
			CRect rc = m_arrItems[i]->GetRect();
			rc.OffsetRect(0, -h);
			m_arrItems[i]->SetRect(rc);
		}
		
		if (m_nOffsetY != 0) {
			CRect rcLast = m_arrItems[nItems - 1]->GetRect();
			if (rcLast.bottom < m_rcItems.bottom) {
				int dy = rcLast.bottom - m_rcItems.bottom;
				int nOldY = m_nOffsetY;
				nOldY -= dy;
				if (nOldY >= 0) {
					OffsetItemsV(-m_nOffsetY);
					m_nOffsetY = 0;
				}else if (nOldY < 0) {
					OffsetItemsV(-dy);
					m_nOffsetY = nOldY;
				}
			}
		}
		EnableScrollV();
		Invalidate();
	}
	
}
void CMutiDlg_FileListWnd::RemoveItem(const CString& csFile)
{
	int nItems = m_arrItems.GetSize();
	for (int i = nItems - 1; i >= 0; i--) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p) {
			if (0 == p->GetFile().Compare(csFile)) {
				RemoveItem(p);
				return;
			}
		}
	}

}
int CMutiDlg_FileListWnd::GetItemIndex(CMultiDlgListItem* pItem)
{
	int nItems = m_arrItems.GetSize();
	for (int i = nItems - 1; i >= 0; i--) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p && p == pItem) {
			return i;
		}
	}
	return - 1;
}
void CMutiDlg_FileListWnd::LayoutItems()
{
	CRect rcClient;
	this->GetClientRect(rcClient);
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		CRect rcItem;
		if (i == 0) {
			m_rcItems = rcClient;
			m_rcItems.DeflateRect(m_nInnerMarginH, m_nInnerMarginV);
			
			if (nItems * m_nItemHeight + (nItems - 1) * m_nItemSpace >
				rcClient.Height() - 2 * m_nInnerMarginV) {
				m_rcItems.right -= (s_nMultiDlgScrollBarW + s_nMultiDlgScrollBarSpace);
			}
			rcItem = m_rcItems;
			rcItem.bottom = rcItem.top + m_nItemHeight;
		}
		else {
			CRect rcLastItem = m_arrItems[i - 1]->GetRect();
			rcItem = rcLastItem;
			rcItem.top = rcLastItem.bottom + m_nItemSpace;
			rcItem.bottom = rcItem.top + m_nItemHeight;

		}
	
		p->SetRect(rcItem);
	}
}
CMultiDlgListItem* CMutiDlg_FileListWnd::HitTestBtns(const CPoint& point, int& iItem)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		CRect rc = p->GetRect();
		if (rc.PtInRect(point)) {
			iItem = i;
			return p;
		}
	}
	return NULL;
}

void CMutiDlg_FileListWnd::RefreshTheme()
{
	if (!GetSafeHwnd()) {
		return;
	}
	BOOL bDark = CSkinMgr::Get()->IsDarkMode();
	::SetWindowTheme(m_hWnd, bDark ? L"DarkMode_Explorer" : L"", bDark ? NULL : L"");
	Invalidate();
}

int CMutiDlg_FileListWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	float xScale = 1.f; float yScale = 1.f;
	

	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	
	CString csFamily = FONT_MAIN_USED;
	memset(lfFont.lfFaceName, 0, sizeof(lfFont.lfFaceName));
	memcpy(lfFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));

	long height = lfFont.lfHeight;
	lfFont.lfWeight = FW_NORMAL;
	lfFont.lfHeight = 24.f*xScale;
	m_fontItem.CreateFontIndirect(&lfFont);


	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	
	RefreshTheme();





	
	return 0;
}
BOOL CMutiDlg_FileListWnd::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CMutiDlg_FileListWnd::OnDestroy()
{
	if (m_fontItem.GetSafeHandle()) {
		m_fontItem.DeleteObject();
	}
	int n = m_lsIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsIcons[i];
		if (p) {
			p->Release();
		}
	}
	
	
}
void CMutiDlg_FileListWnd::DrawDragingState(CDC* pDC)
{
	if (!m_bDraging) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	

	int nLineW = 4;
	BOOL bInsertAtTop = m_pInsertAfterItem == NULL;
	if (bInsertAtTop) {
		int y = m_rcItems.top - nLineW/2;
		
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrMultiDlgItemMovingBg, nLineW,
			m_rcItems.left, y, m_rcItems.right, y);
	}
	else {
		CRect rcTo = m_pInsertAfterItem->GetRect();
		CRect rcMid(rcTo.left, rcTo.bottom,
			rcTo.right, (rcTo.bottom + m_nItemSpace));

		int y = rcMid.top + rcMid.Height() / 2 - nLineW/2;
		
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrMultiDlgItemMovingBg, nLineW,
			rcMid.left, y, rcMid.right, y);
	}
	

	
	if (m_pLBtnDownItem) {
		CRect rcItem = m_pLBtnDownItem->GetRect();
		if (m_pDragBmp) {
			int dx = m_ptCurMoving.x - m_ptLbtnDown.x;
			int dy = m_ptCurMoving.y - m_ptLbtnDown.y;
			int nMargin = 20;
			rcItem.InflateRect(nMargin, nMargin);
			rcItem.OffsetRect(dx, dy);

			CDC memDC;
			memDC.CreateCompatibleDC(pDC);
			
			CBitmap* pOldBmp = memDC.SelectObject(m_pDragBmp);
			memDC.SetBkMode(TRANSPARENT);
			BLENDFUNCTION bf;
			bf.BlendOp = AC_SRC_OVER;
			bf.BlendFlags = 0;
			bf.SourceConstantAlpha = 200; 
			bf.AlphaFormat = 0;

			pDC->AlphaBlend(rcItem.left, rcItem.top, rcItem.Width(), rcItem.Height(),
				&memDC, 0, 0, rcItem.Width(), rcItem.Height(), bf);
			
			if (pOldBmp) {
				memDC.SelectObject(pOldBmp);
			}
			memDC.DeleteDC();
		}
	}
}
void CMutiDlg_FileListWnd::OnPaint()
{
	float xScale = 1.f; float yScale = 1.f;
	

	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);



	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrMultiDlgListBg, TRUE);
	
	

	
	

	CFont* pOldFont = memDC.SelectObject(&m_fontItem);
	COLORREF clrText = memDC.SetTextColor(RGB(54, 54, 54));
	int nItems = m_arrItems.GetSize();
	if(nItems > 0)
	{
		for (int i = 0; i < nItems; i++) {
			CMultiDlgListItem* p = m_arrItems[i];
			if (p) {
				p->Draw(i + 1, nItems, p == m_pCurMouseOverItem, &memDC);
			}
		}
		DrawDragingState(&memDC);
	}
	else {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_EMPTYTIP);
		CRect rcList = rcClient;
		int margin = 6;
		int max = rcList.Width() - 2 * margin;
		int w = 0; int h = 0;
		CSkinMgr::MeasureText2(g, csTip,
			pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular,
			max, w, h);

		int nSpace = 12;

		int bmph = 0;
		IPDF_DIBitmap* pBmp = m_pNoFileIcon;
		if (pBmp) {
			bmph = pBmp->GetHeight();
		}
		int total = bmph + nSpace + h;
		int top = rcList.top + (rcList.Height() - total) / 2;

		if (pBmp) {
			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(memDC.GetSafeHdc());
			int l = rcList.left + (rcList.Width() - pBmp->GetWidth()) / 2;
			pWinDC->SetDIBits(pBmp, l, top, DIB_BLEND_NORMAL);
			pWinDC->Release();

			top = top + pBmp->GetHeight() + nSpace;
		}
		int left = rcList.left + (rcList.Width() - w) / 2;

		RectF rf; rf.X = left; rf.Width = w; rf.Y = top; rf.Height = h;
		CSkinMgr::DrawText(g, csTip, rf, TRUE, FALSE, FALSE, pSkinMgr->m_clrMultiDlgNoFileTipText,
			pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular);
	}

	memDC.SelectObject(pOldFont);
	memDC.SetTextColor(clrText);
	if (m_pVScrollBar) {
		m_pVScrollBar->Draw(&memDC);
	}
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();

}
void CMutiDlg_FileListWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	LayoutItems();
	if (m_nOffsetY != 0) {
		OffsetItemsV(m_nOffsetY);
	}
	EnableScrollV();
}
void CMutiDlg_FileListWnd::BuildDragingBmp()
{
	if (!m_pLBtnDownItem) {
		return;
	}
	int nMoves = m_arrDragingItems.GetSize();
	if (nMoves == 0) {
		return;
	}
	CMultiDlgListItem* pFirstSelItem = NULL;
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p) {
			for (int j = 0; j < nMoves; j++) {
				CMultiDlgListItem* pMove = m_arrDragingItems[j];
				if (pMove && pMove == p) {
					pFirstSelItem = pMove;
					break;
				}
			}
			if (pFirstSelItem) {
				break;
			}
		}
	}
	if (NULL == pFirstSelItem) {
		return;
	}
	CMultiDlgListItem* pToDrawItem = pFirstSelItem;
	CRect rcItem = pToDrawItem->GetRect();
	
	int nMargin = 20;
	rcItem.InflateRect(nMargin, nMargin);
	CDC* pDC = GetDC();
	CRect rcClient;
	this->GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	
	if (m_pDragBmp) {
		m_pDragBmp->DeleteObject();
		delete m_pDragBmp;
	}
	m_pDragBmp = new CBitmap();
	m_pDragBmp->CreateCompatibleBitmap(pDC, rcItem.Width(), rcItem.Height());
	CBitmap* pOldBmp = memDC.SelectObject(m_pDragBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(0, 0, rcItem.Width(), rcItem.Height(),
		CSkinMgr::Get()->m_clrMultiDlgItemMovingBg.ToCOLORREF());
	

















	CFont* pOldFont = memDC.SelectObject(&m_fontItem);
	COLORREF clrText = memDC.SetTextColor(CSkinMgr::Get()->m_clrMultiDlgItemMovingText.ToCOLORREF());

	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p && p == pToDrawItem) {
			pToDrawItem->DrawStatic(i + 1, nMargin, nMargin, &memDC);
		}
	}
	if (nMoves > 1) {
		CRect rcTotal(0, 0, rcItem.Width(), rcItem.Height());
		rcTotal.OffsetRect(nMargin+8, nMargin);
		CString csTotal;
		csTotal.Format(L"%d", nMoves);
		CRect rcCalc;
		CFont* pOldFont = memDC.SelectObject(&m_fontItem);
		memDC.DrawText(csTotal, &rcCalc, DT_CALCRECT | DT_SINGLELINE);
		rcCalc.InflateRect(8, 8);
		int nMax = max(rcCalc.Width(), rcCalc.Height());
		rcTotal.left += 4;
		rcTotal.top += 4;
		rcTotal.right = rcTotal.left + nMax;
		rcTotal.bottom = rcTotal.top + nMax;

		COLORREF clr = CSkinMgr::Get()->m_clrMultiDlgItemMovingBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clr);
		CPen* pOldPen = memDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clr);
		CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
		memDC.RoundRect(rcTotal, CPoint(6, 6));
		memDC.DrawText(csTotal, rcTotal, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		memDC.SelectObject(pOldBr);
		memDC.SelectObject(pOldPen);
		br.DeleteObject();
		pen.DeleteObject();
		memDC.SelectObject(pOldFont);
	}


	memDC.SelectObject(pOldFont);
	memDC.SetTextColor(clrText);

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	
	memDC.DeleteDC();
	ReleaseDC(pDC);
}
void CMutiDlg_FileListWnd::GetInsertAfterPage(const CPoint& point)
{
	int nItems = m_arrItems.GetSize();

	int iItem = -1;
	CMultiDlgListItem* pItem = HitTestBtns(point, iItem);
	if (pItem) {
		if (IsItemInDragingList(pItem)) {
			for (int i = 0; i < nItems; i++) {
				
				CMultiDlgListItem* p = m_arrItems[i];
				if (p == pItem) {
					break;
				}
				if (p && !IsItemInDragingList(p)) {
					m_pInsertAfterItem = p;
				}
			}
			return;
		}
		
		m_pInsertAfterItem = pItem;
		CRect rcItem = pItem->GetRect();
		int mid = rcItem.top + rcItem.Height() / 2;
		int dx = mid - point.y;
		if (dx > 0) {
		
			if (iItem > 0) {
				m_pInsertAfterItem = m_arrItems[iItem - 1];
			}
			else {
				m_pInsertAfterItem = NULL;
			}
		}
	}
	else {
		
		if (nItems > 0) {
			CMultiDlgListItem* pTail = m_arrItems[nItems - 1];
			CRect rc = pTail->GetRect();
			if (point.y >= rc.bottom) {
				m_pInsertAfterItem = pTail;
			}
		}
		else {
			for (int i = 0; i < nItems; i++) {
				CMultiDlgListItem* p = m_arrItems[i];
				CRect rc = p->GetRect();
				if (rc.top < point.y) {
					m_pInsertAfterItem = NULL;
				}
			}
		}
		
	}

}

static void _FAPIAOWND_SetClipBoardText(const CString& csText)
{
	if (csText.IsEmpty()) {
		return;
	}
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

BOOL CMutiDlg_FileListWnd::IsItemInDragingList(CMultiDlgListItem* pItem)
{
	BOOL bDragItem = FALSE;
	int nDrags = m_arrDragingItems.GetSize();
	for (int i = 0; i < nDrags; i++) {
		if (pItem == m_arrDragingItems[i]) {
			bDragItem = TRUE;
			break;
		}
	}
	return bDragItem;
}
BOOL CMutiDlg_FileListWnd::EndDraging()
{
	if (this == GetCapture()) {
		ReleaseCapture();
	}
	if (!m_bDraging) {
		return FALSE;
	}
	m_bDraging = FALSE;

	int nDragings = m_arrDragingItems.GetSize();
	if (nDragings == 0) {
		return FALSE;
	}
	
	if (m_pLBtnDownItem == m_pInsertAfterItem && nDragings == 1) {
		m_arrDragingItems.RemoveAll();
		return FALSE;
	}
	
	int nItems = m_arrItems.GetSize();
	
	
	for (int i = nItems - 1; i >= 0; i--) {
		CMultiDlgListItem* p = m_arrItems[i];
		BOOL bSel = IsItemInDragingList(p);
		if (bSel) {
			m_arrItems.RemoveAt(i);
		}
	}
	
	BOOL bMoved = FALSE;
	if (m_pInsertAfterItem == NULL) {
		for (int i = nDragings - 1; i >= 0; i--) {
			CMultiDlgListItem* p = m_arrDragingItems[i];
			m_arrItems.InsertAt(0, p);
		}
		bMoved = TRUE;
	}
	else {
		int iInsertAt = GetItemIndex(m_pInsertAfterItem)+1;
		if (iInsertAt >= m_arrItems.GetSize()) {
			for (int i = 0; i < nDragings; i++) {
				CMultiDlgListItem* p = m_arrDragingItems[i];
				m_arrItems.Add(p);
			}
		}
		else {
			for (int i = nDragings-1; i >=0 ; i--) {
				CMultiDlgListItem* p = m_arrDragingItems[i];
				m_arrItems.InsertAt(iInsertAt, p);
			}
		}
		bMoved = TRUE;
	}
	
	if (m_pDragBmp) {
		m_pDragBmp->DeleteObject();
		delete m_pDragBmp;
	}

	m_pDragBmp = NULL;

	m_pInsertAfterItem = NULL;
	m_arrDragingItems.RemoveAll();
	return bMoved;
	
}
void CMutiDlg_FileListWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnUp(point)) {
		m_bLbtnDown = FALSE;
		return;
	}
	if (EndDraging()) {
		int nOldY = m_nOffsetY;
		m_nOffsetY = 0;
		LayoutItems();
		m_nOffsetY = nOldY;
		OffsetItemsV(m_nOffsetY);
		Invalidate();

		
	
		return;
	}

	m_bLbtnDown = FALSE;
	int iHit = -1;
	CMultiDlgListItem* pItem = HitTestBtns(point, iHit);

	BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;
	BOOL bShift = GetKeyState(VK_SHIFT) < 0;
	












	
	
	if (pItem && pItem == m_pLBtnDownItem) {
		int iBtn = pItem->OnClickedAt(point);
		
		if (iBtn < 0)
		{
			if (pItem->IsChecked() && !bCtrl && !bShift) {
				int nItems = m_arrItems.GetSize();
				for (int i = 0; i < nItems; i++) {
					CMultiDlgListItem* p = m_arrItems[i];
					if (p && p != m_pLBtnDownItem && p->IsChecked()) {
						p->SetChecked(FALSE);
					}
				}
				Invalidate();
			}
		}
		
		{

		   
			if (iBtn == LIST_ITEM_BTN_UP) {
				if (iHit > 0) {
					CRect rcInv;
					int iPrev = iHit - 1;
					CMultiDlgListItem* pPrevItem = m_arrItems[iPrev];
					if (pPrevItem) {
						CRect rcPrev = pPrevItem->GetRect();
					
						rcInv.UnionRect(rcPrev, pItem->GetRect());
						rcInv.InflateRect(2, 2);

						pPrevItem->SetRect(pItem->GetRect());
						pItem->SetRect(rcPrev);
						
					}
					m_arrItems[iPrev] = pItem;
					m_arrItems[iHit] = pPrevItem;
					InvalidateRect(rcInv);
				}
			}
			else if (iBtn == LIST_ITEM_BTN_DOWN) {
				if (iHit < m_arrItems.GetSize() - 1) {
					CRect rcInv;
					int iNext = iHit + 1;
					CMultiDlgListItem* pNextItem = m_arrItems[iNext];
					if (pNextItem) {
						CRect rcNext = pNextItem->GetRect();
						rcInv.UnionRect(rcNext, pItem->GetRect());
						rcInv.InflateRect(2, 2);

						pNextItem->SetRect(pItem->GetRect());
						pItem->SetRect(rcNext);
						
					}
					m_arrItems[iNext] = pItem;
					m_arrItems[iHit] = pNextItem;
					InvalidateRect(rcInv);
				}
			}
			else if (iBtn == LIST_ITEM_BTN_OPEN) {
				CString csFile = pItem->GetFile();
				int nPos = csFile.ReverseFind(L'\\');
				if (nPos > 0) {
					CString csFolder = csFile.Left(nPos);
					ShellExecute(0, L"open", L"Explorer.exe", csFolder, 0, SW_SHOW);
				}

				
			}
			else if (iBtn == LIST_ITEM_BTN_DEL) {
				this->RemoveItem(pItem);
				Invalidate();
			}
			
		}


	}
	m_pLBtnDownItem = NULL;

}
void CMutiDlg_FileListWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnDown(point)) {
		return;
	}
	m_bLbtnDown = TRUE;
	m_ptLbtnDown = point;
	CMultiDlgListItem* pLastCheckItem = m_pLBtnDownItem;
	int iItem = -1;
	m_pLBtnDownItem = HitTestBtns(point, iItem);
	if (NULL == m_pLBtnDownItem) {
		int nItems = m_arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CMultiDlgListItem* p = m_arrItems[i];
			if (p && p->IsChecked()) {
				p->SetChecked(FALSE);
			}
		}
		Invalidate();
		return;
	}
	
	BOOL bCtrl = GetKeyState(VK_CONTROL) < 0;
	BOOL bShift = GetKeyState(VK_SHIFT) < 0;
	if (bCtrl) {
		BOOL bToCheck = !m_pLBtnDownItem->IsChecked();
		m_pLBtnDownItem->SetChecked(bToCheck);
	
	}
	else if (bShift) {
		if (!pLastCheckItem) {
			m_pLBtnDownItem->SetChecked(TRUE);
		}
		else {
			int iLast = GetItemIndex(pLastCheckItem);
			int iCur = GetItemIndex(m_pLBtnDownItem);
			int temp = iLast;
			iLast = iCur;
			iCur = temp;
			for (int i = iLast; i <= iCur; i++) {
				CMultiDlgListItem* p = m_arrItems[i];
				if (p) {
					p->SetChecked(TRUE);
				}
			}
		}
	}
	else {
		if (!m_pLBtnDownItem->IsChecked()) {
			int nItems = m_arrItems.GetSize();
			for (int i = 0; i < nItems; i++) {
				CMultiDlgListItem* p = m_arrItems[i];
				if (p && p->IsChecked()) {
					p->SetChecked(FALSE);
				}
			}
			m_pLBtnDownItem->SetChecked(TRUE);
		}
		
	}
	Invalidate();

}
void CMutiDlg_FileListWnd::EnsureItemVisible(int iItem)
{
	if (iItem == 0) {
		
		CRect rcItem = GetItemRect(iItem);
		if (rcItem.top < m_rcItems.top) {
			int nOffsetY = rcItem.top - m_rcItems.top;
			OffsetItemsV(-nOffsetY);
			m_nOffsetY = 0;
			
			Invalidate();
		}
		
		return;
	}
	else if (iItem == m_arrItems.GetSize()) {
		CRect rcItem = GetItemRect(iItem-1);
		if (rcItem.bottom > m_rcItems.bottom) {
			int nOffsetY = rcItem.bottom - m_rcItems.bottom;
			OffsetItemsV(-nOffsetY);
			m_nOffsetY += nOffsetY;

			Invalidate();
		}
		return;
	}
	else {
		CRect rcItem = GetItemRect(iItem);
		CRect rcVis;
		rcVis.IntersectRect(m_rcItems, rcItem);
		if (rcVis.EqualRect(rcItem)) {

		}
		else {
			if (rcVis.top < m_rcItems.top) {
				int nOffsetY = rcItem.top - m_rcItems.top;
				OffsetItemsV(-nOffsetY);
				m_nOffsetY -= nOffsetY;
			}
			else if (rcVis.bottom > m_rcItems.bottom) {
				int nOffsetY = rcItem.bottom - m_rcItems.bottom;
				OffsetItemsV(-nOffsetY);
				m_nOffsetY += nOffsetY;
			}
			Invalidate();
		}
	}
}
void CMutiDlg_FileListWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurMoving = point;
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
	if (m_pVScrollBar && m_pVScrollBar->OnMouseMove(nFlags, point)) {
		if (m_pCurMouseOverItem) {
			if (!m_pCurMouseOverItem->IsChecked()) {
				m_pCurMouseOverItem->SetStates(LIST_ITEM_STATE_NORMAL);
			}
			m_pCurMouseOverItem->SetHoveringBtn(-1);
			m_pCurMouseOverItem = NULL;
			Invalidate();
		}
		return;
	}
	
	if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
		if (m_arrItems.GetSize() > 1) {
			int yOffset = m_nOffsetY;
			int dx = abs(point.x - m_ptLbtnDown.x);
			int dy = abs(point.y - m_ptLbtnDown.y);
			if (dx >= 8 || dy >= 8) {
				
				
				
				if (0 == m_arrDragingItems.GetSize()) {
					int nItems = m_arrItems.GetSize();
					for (int i = 0; i < nItems; i++) {
						CMultiDlgListItem* p = m_arrItems[i];
						if (p && p->IsChecked()) {
							m_arrDragingItems.Add(p);
						}
					}
					








				}
				if (m_arrDragingItems.GetSize()) {
					m_bDraging = TRUE;
					
					GetInsertAfterPage(point);
					
					
					
					

					
					BuildDragingBmp();
					SetCapture();
				}
				Invalidate();

			}
			
		}
		return;
	}
	int iItem = -1;
	CMultiDlgListItem* pHoverItem = HitTestBtns(point, iItem);
	if (pHoverItem != m_pCurMouseOverItem) {
		if (m_pCurMouseOverItem) {
			if (!m_pCurMouseOverItem->IsChecked()) {
				m_pCurMouseOverItem->SetStates(LIST_ITEM_STATE_NORMAL);
			}
			m_pCurMouseOverItem->SetHoveringBtn(-1);
			m_pCurMouseOverItem = NULL;
		}
		if (pHoverItem) {
			m_pCurMouseOverItem = pHoverItem;
			if (!pHoverItem->IsChecked()) {
				pHoverItem->SetStates(LIST_ITEM_STATE_HOVERING);
			}


		}
		Invalidate();
	}
	if (m_pCurMouseOverItem) {
		int iLast = m_pCurMouseOverItem->GetHoveringBtn();
		int iBtn = m_pCurMouseOverItem->OnClickedAt(point);
		if (iLast != iBtn) {
			m_pCurMouseOverItem->SetHoveringBtn(iBtn);
			CRect rcItem = m_pCurMouseOverItem->GetRect();
			InvalidateRect(rcItem);
		}

	}

}
void CMutiDlg_FileListWnd::OnRButtonDown(UINT nFlags, CPoint point) {}
void CMutiDlg_FileListWnd::OnRButtonUp(UINT nFlags, CPoint point) {}
LRESULT CMutiDlg_FileListWnd::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	if (m_pVScrollBar) {
		m_pVScrollBar->OnMouseLeave(0, CPoint(-1, -1));
	}
	if (m_pCurMouseOverItem) {
		if (!m_pCurMouseOverItem->IsChecked()) {
			CRect rc = m_pCurMouseOverItem->GetRect();
			rc.InflateRect(4, 4);

			m_pCurMouseOverItem->SetStates(LIST_ITEM_STATE_NORMAL);
			m_pCurMouseOverItem = NULL;
			InvalidateRect(rc);
		}

	}
	return 0;
}
void CMutiDlg_FileListWnd::OffsetItemsV(int nOffsetV)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p) {
			CRect rc = p->GetRect();
			rc.OffsetRect(0, nOffsetV);
			p->SetRect(rc);
			
		}
	}
}
BOOL CMutiDlg_FileListWnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) {
	int nItems = m_arrItems.GetSize();
	if (nItems == 0 || zDelta == 0) {
		return TRUE;
	}
	int nMax = GetMaxScrollPos();
	if (nMax <= 0) {
		return TRUE;
	}

	
	
	
	int nLines = zDelta / WHEEL_DELTA;
	if (nLines == 0) {
		nLines = (zDelta > 0) ? 1 : -1;
	}
	
	
	int nStep = (m_nItemHeight + m_nItemSpace) / 2;
	if (nStep < 12) {
		nStep = 12;
	}
	int nPos = -m_nOffsetY - nLines * nStep;
	if (nPos < 0) {
		nPos = 0;
	}
	if (nPos > nMax) {
		nPos = nMax;
	}
	ScrollTo(nPos);
	return TRUE;
}
void CMutiDlg_FileListWnd::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) {}
void CMutiDlg_FileListWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	
	
	
	int nItems = m_arrItems.GetSize();
	if (nItems == 0 || !m_pVScrollBar) {
		return;
	}
	int nViewH = GetViewHeight();
	int nMax = GetMaxScrollPos();

	int nOldPos = -m_nOffsetY;
	int nNewPos = nOldPos;
	switch (nSBCode)
	{
	case SB_LINEUP:
		nNewPos -= m_nItemHeight;
		break;
	case SB_LINEDOWN:
		nNewPos += m_nItemHeight;
		break;
	case SB_PAGEUP:
		nNewPos -= nViewH;
		break;
	case SB_PAGEDOWN:
		nNewPos += nViewH;
		break;
	case SB_TOP:
		nNewPos = 0;
		break;
	case SB_BOTTOM:
		nNewPos = nMax;
		break;
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION:
		
		
		
		
		nNewPos = (int)m_pVScrollBar->GetScrollPos();
		break;
	default:
		return;
	}
	if (nNewPos < 0) {
		nNewPos = 0;
	}
	if (nNewPos > nMax) {
		nNewPos = nMax;
	}
	if (nNewPos == nOldPos) {
		m_pVScrollBar->SetScrollPos(nNewPos);
		return;
	}
	ScrollTo(nNewPos);
}

CRect CMutiDlg_FileListWnd::GetItemRect(int iItem)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* p = m_arrItems[i];
		if (p) {
			return p->GetRect();
		}
	}
	return CRect();
}
void CMutiDlg_FileListWnd::MoveItemTo(int iItem, int iMoveTo)
{
	if (iItem == iMoveTo) {
		return;
	}
	int nItems = m_arrItems.GetSize();
	CMultiDlgListItem* pItem = m_arrItems[iItem];
	m_arrItems.RemoveAt(iItem);
	if (iMoveTo == 0) {
		m_arrItems.InsertAt(0, pItem);
	}
	else if (iMoveTo == nItems - 1) {
		m_arrItems.Add(pItem);
	}
	else {
		if (iMoveTo < iItem) {
			m_arrItems.InsertAt(iMoveTo, pItem);
		}
		else {
			m_arrItems.InsertAt(iMoveTo - 1, pItem);
		}
	}
}


