#include "pch.h"
#include "CMyComboBox.h"
#include <vector>
#include <map>
#include <GdiPlus.h>
using namespace Gdiplus;
#include "../SkinMgr/SkinMgr.h"
#include <uxtheme.h>
#pragma comment(lib, "uxtheme.lib")
IMPLEMENT_DYNAMIC(CMyComboBox, CComboBox)

BEGIN_MESSAGE_MAP(CMyComboBox, CComboBox)
	
	ON_CONTROL_REFLECT(CBN_DROPDOWN, &CMyComboBox::OnCbnDropdown)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, &CMyComboBox::OnCbnSelchange)
	ON_CONTROL_REFLECT(CBN_KILLFOCUS, &CMyComboBox::OnCbnKillfocus)
    ON_WM_MOUSEMOVE()
    ON_MESSAGE(UMSG_LISTBOX_MOUSE_POSITION, &CMyComboBox::OnUmsgListboxMousePosition)
    ON_WM_PAINT()
    ON_WM_TIMER()
    ON_MESSAGE(UMSG_EDITBOX_MOUSE_ACTION, &CMyComboBox::OnUmsgEditboxMouseAction)
	ON_WM_MEASUREITEM_REFLECT()
END_MESSAGE_MAP()

WNDPROC CMyComboBox::s_oldListWndProc = NULL;
WNDPROC CMyComboBox::s_oldEditWndProc = NULL;
HWND CMyComboBox::s_hwndComboBox;
CMap<HWND, HWND, HWND, HWND> CMyComboBox::s_mapComboWnd;
static std::map<HWND, CMyComboBox*> s_mapListToCombo;

void CMyComboBox::LoadColorsFromSkinMgr()
{
	CSkinMgr* p = CSkinMgr::Get();
	m_clrBk        = p->m_clrDlgCmbBg.ToCOLORREF();
	m_clrFrame     = p->m_clrDlgCmbBorder.ToCOLORREF();
	m_clrFrameHov  = p->m_clrDlgCmbBorderHov.ToCOLORREF();
	m_clrText      = p->m_clrDlgCmbText.ToCOLORREF();
	m_clrTextHov   = p->m_clrDlgCmbText.ToCOLORREF();
	m_clrArrow     = p->m_clrText129.ToCOLORREF();
	m_clrItemBk    = p->m_clrDlgCmbItemN.ToCOLORREF();
	m_clrItemBkSel = p->m_clrDlgCmbItemSel.ToCOLORREF();
	m_clrItemText  = p->m_clrDlgCmbItemTextN.ToCOLORREF();
	m_clrItemTextSel = p->m_clrDlgCmbItemTextSel.ToCOLORREF();
	m_clrDisBk     = p->m_clrDlgCmbBgCold.ToCOLORREF();
	m_clrDisText   = p->m_clrDlgEditTextCold.ToCOLORREF();
	m_clrDisFrame  = p->m_clrDlgEditBorderCold.ToCOLORREF();
	m_clrDisEditOuter = p->m_clrDlgBg.ToCOLORREF();
	m_clrScrollBarThumb = p->m_clrScrollBarThumb.ToCOLORREF();
	m_bSkinColors = TRUE;
	EnsureListScrollBarHidden();
	Invalidate();
}

void CMyComboBox::EnsureListScrollBarHidden()
{
	if (!m_bSkinColors || !m_hwndList || !::IsWindow(m_hwndList)) return;
	
	
	::SetWindowTheme(m_hwndList, L"", L"");
	LONG st = ::GetWindowLong(m_hwndList, GWL_STYLE);
	LONG ex = ::GetWindowLong(m_hwndList, GWL_EXSTYLE);
	LONG stNew = st & ~(WS_VSCROLL | WS_BORDER);
	LONG exNew = ex & ~(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_DLGMODALFRAME);
	if (stNew != st) ::SetWindowLong(m_hwndList, GWL_STYLE, stNew);
	if (exNew != ex) ::SetWindowLong(m_hwndList, GWL_EXSTYLE, exNew);
	::SetWindowPos(m_hwndList, NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
	::ShowScrollBar(m_hwndList, SB_VERT, FALSE);
}

BOOL CMyComboBox::IsListScrollable(HWND hList, int* pTop, int* pVis, int* pTotal) const
{
	if (!hList) return FALSE;
	int nTotal = (int)::SendMessage(hList, LB_GETCOUNT, 0, 0);
	if (nTotal <= 0) return FALSE;
	int itemH = (int)::SendMessage(hList, LB_GETITEMHEIGHT, 0, 0);
	if (itemH <= 0) itemH = m_nBoxHeight;
	RECT rc;
	::GetClientRect(hList, &rc);
	int nVis = itemH > 0 ? rc.bottom / itemH : 1;
	if (nVis < 1) nVis = 1;
	if (nTotal <= nVis) return FALSE;
	if (pTop) *pTop = (int)::SendMessage(hList, LB_GETTOPINDEX, 0, 0);
	if (pVis) *pVis = nVis;
	if (pTotal) *pTotal = nTotal;
	return TRUE;
}

static void _DrawListScrollBar(CDC& dc, HWND hList, const CRect& rcBar, int nTop, int nVis, int nTotal,
                               COLORREF clrTrack, COLORREF clrThumb)
{
	dc.FillSolidRect(&rcBar, clrTrack);
	int barH = rcBar.Height();
	int thumbH = max(24, barH * nVis / nTotal);
	if (thumbH > barH) thumbH = barH;
	int span = nTotal - nVis;
	if (span < 1) span = 1;
	int thumbTop = rcBar.top + (barH - thumbH) * nTop / span;
	CRect rcThumb(rcBar.left + 2, thumbTop + 1, rcBar.right - 2, thumbTop + thumbH - 1);
	if (rcThumb.Height() > 2 && rcThumb.Width() > 2) {
		int r = min(rcThumb.Width(), rcThumb.Height());
		CBrush br(clrThumb);
		CPen pen(PS_SOLID, 1, clrThumb);
		CBrush* pOldBr = dc.SelectObject(&br);
		CPen* pOldPen = dc.SelectObject(&pen);
		dc.RoundRect(&rcThumb, CPoint(r, r));
		dc.SelectObject(pOldBr);
		dc.SelectObject(pOldPen);
	}
}

void CMyComboBox::PaintListScrollBar(HWND hList)
{
	if (!m_bSkinColors || !hList || !::IsWindow(hList)) return;
	RECT rc;
	::GetClientRect(hList, &rc);
	if (rc.right <= 0 || rc.bottom <= 0) return;
	HDC hdc = ::GetDC(hList);
	if (!hdc) return;
	CDC dc;
	dc.Attach(hdc);

	int nTop = 0, nVis = 0, nTotal = 0;
	if (IsListScrollable(hList, &nTop, &nVis, &nTotal)) {
		const int barW = 12;
		CRect rcBar(rc.right - barW, rc.top, rc.right, rc.bottom);
		_DrawListScrollBar(dc, hList, rcBar, nTop, nVis, nTotal, m_clrBk, m_clrScrollBarThumb);
	}

	
	CRect rcBorder(rc.left, rc.top, rc.right, rc.bottom);
	rcBorder.right -= 1;
	rcBorder.bottom -= 1;
	dc.Draw3dRect(&rcBorder, m_clrFrame, m_clrFrame);

	dc.Detach();
	::ReleaseDC(hList, hdc);
}

BOOL CMyComboBox::HandleListMouseWheel(HWND hList, WPARAM wParam)
{
	if (!m_bSkinColors) return FALSE;
	int nTop = 0, nVis = 0, nTotal = 0;
	if (!IsListScrollable(hList, &nTop, &nVis, &nTotal)) return FALSE;
	int zDelta = (short)HIWORD(wParam);
	int nLines = zDelta > 0 ? -3 : 3;
	int span = nTotal - nVis;
	if (span < 1) span = 1;
	int newTop = max(0, min(span, nTop + nLines));
	::SendMessage(hList, LB_SETTOPINDEX, newTop, 0);
	PaintListScrollBar(hList);
	return TRUE;
}

BOOL CMyComboBox::HandleListScrollMouse(HWND hList, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (!m_bSkinColors) return FALSE;
	int nTop = 0, nVis = 0, nTotal = 0;
	if (!IsListScrollable(hList, &nTop, &nVis, &nTotal)) return FALSE;
	RECT rc;
	::GetClientRect(hList, &rc);
	const int barW = 12;
	CRect rcBar(rc.right - barW, rc.top, rc.right, rc.bottom);
	CPoint pt((short)LOWORD(lParam), (short)HIWORD(lParam));
	int barH = rcBar.Height();
	int thumbH = max(24, barH * nVis / nTotal);
	if (thumbH > barH) thumbH = barH;
	int span = nTotal - nVis;
	if (span < 1) span = 1;
	int thumbTop = rcBar.top + (barH - thumbH) * nTop / span;
	CRect rcThumb(rcBar.left, thumbTop, rcBar.right, thumbTop + thumbH);

	if (message == WM_LBUTTONDOWN && rcBar.PtInRect(pt)) {
		if (rcThumb.PtInRect(pt)) {
			
			m_bScrollDrag = TRUE;
			m_nScrollDragStartY = pt.y;
			m_nScrollDragStartTop = nTop;
		}
		else {
			int newTop = (pt.y < rcThumb.top) ? nTop - nVis : nTop + nVis;
			newTop = max(0, min(span, newTop));
			::SendMessage(hList, LB_SETTOPINDEX, newTop, 0);
			PaintListScrollBar(hList);
		}
		return TRUE;
	}
	if (message == WM_MOUSEMOVE && !(wParam & MK_LBUTTON)) {
		m_bScrollDrag = FALSE;
	}
	if (message == WM_MOUSEMOVE && m_bScrollDrag && (wParam & MK_LBUTTON)) {
		int dy = pt.y - m_nScrollDragStartY;
		int newTop = m_nScrollDragStartTop + (dy * span) / max(1, barH - thumbH);
		newTop = max(0, min(span, newTop));
		::SendMessage(hList, LB_SETTOPINDEX, newTop, 0);
		PaintListScrollBar(hList);
		return TRUE;
	}
	if (message == WM_LBUTTONUP && m_bScrollDrag) {
		m_bScrollDrag = FALSE;
		PaintListScrollBar(hList);
		return TRUE;
	}
	return FALSE;
}

BOOL CMyComboBox::EraseListBackground(HWND hList, HDC hdc)
{
	if (!m_bSkinColors || !hList) return FALSE;
	CDC* pDC = CDC::FromHandle(hdc);
	if (!pDC) return FALSE;
	CRect rc;
	::GetClientRect(hList, &rc);
	pDC->FillSolidRect(&rc, m_clrItemBk);
	return TRUE;
}

void CMyComboBox::OnCbnDropdown()
{
	EnsureListScrollBarHidden();
	
	if (m_hwndList) ::SetTimer(m_hwndList, 0x5C01, 60, NULL);
	CClientDC dc(this);
	int nWitdh = 10;
	int nSaveDC = dc.SaveDC();

	
	dc.SelectObject(GetFont());

	
	for (int i = 0; i < GetCount(); i++)
	{
		CString strLable = _T("");
		GetLBText(i, strLable);

		nWitdh = max(nWitdh, dc.GetTextExtent(strLable).cx);
	}

	
	nWitdh += DEL_RECT_WIDTH + 5;

	
	SetDroppedWidth(nWitdh);
	
	dc.RestoreDC(nSaveDC);
}
int CMyComboBox::SetCurSel(int nSelect)
{
	int nRet = CComboBox::SetCurSel(nSelect);


    Invalidate();
	return nRet;
}

void CMyComboBox::OnCbnSelchange()
{
	
	int nSel = GetCurSel();
	if (nSel == -1) {
		m_strLastSelected = TEXT("");
	}
	else {
		GetLBText(nSel, m_strLastSelected);
	}

	::PostMessage(GetParent()->GetSafeHwnd(), UMSG_COMBO_SEL_CHANGE, (WPARAM)GetDlgCtrlID(), 0);
}


void CMyComboBox::OnCbnKillfocus()
{
	
	GetWindowText(m_strLastSelected);

	if (!m_strLastSelected.IsEmpty())
	{
		if (FindString(-1, m_strLastSelected) == CB_ERR)
		{
			AddString(m_strLastSelected);
		}
	}
}
LRESULT CALLBACK HookListboxWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    HWND relWnd = NULL;
    CMyComboBox::s_mapComboWnd.Lookup(hWnd, relWnd);
    CMyComboBox* pCombo = NULL;
    std::map<HWND, CMyComboBox*>::iterator it = s_mapListToCombo.find(hWnd);
    if (it != s_mapListToCombo.end()) pCombo = it->second;

    
    if (pCombo) {
        if (message == WM_MOUSEWHEEL) {
            if (pCombo->HandleListMouseWheel(hWnd, wParam)) return 0;
        }
        if ((message == WM_LBUTTONDOWN || message == WM_LBUTTONUP || message == WM_MOUSEMOVE)
            && pCombo->HandleListScrollMouse(hWnd, message, wParam, lParam)) {
            return 0;
        }
        if (message == WM_ERASEBKGND && pCombo->EraseListBackground(hWnd, (HDC)wParam)) {
            return 1;
        }
    }

    if (message == WM_MOUSEMOVE) {
        WORD xPos = LOWORD(lParam);
        WORD yPos = HIWORD(lParam);
        if (relWnd) ::SendMessage(relWnd, UMSG_LISTBOX_MOUSE_POSITION, xPos, yPos);
    }
    else if (message == WM_LBUTTONDOWN) {
        if (relWnd) {
            ::SendMessage(relWnd, WM_PAINT, 0, 0);
            LRESULT result = ::SendMessage(relWnd, UMSG_LISTBOX_MOUSE_POSITION, (WPARAM)-1, lParam);
            if (result == 1) return 0;
        }
    }

    LRESULT lr = ::CallWindowProc(CMyComboBox::s_oldListWndProc, hWnd, message, wParam, lParam);
    if (message == WM_SHOWWINDOW && wParam) {
        ::SetTimer(hWnd, 0x5C01, 50, NULL);
    }
    if (message == WM_SIZE) {
        ::SetTimer(hWnd, 0x5C01, 20, NULL);
    }
    if (message == WM_TIMER && wParam == 0x5C01) {
        ::KillTimer(hWnd, 0x5C01);
    }
    if (message == WM_PAINT || message == WM_VSCROLL || message == WM_HSCROLL ||
        message == WM_SIZE || message == WM_SHOWWINDOW ||
        (message == WM_TIMER && wParam == 0x5C01)) {
        if (pCombo) pCombo->PaintListScrollBar(hWnd);
    }
    return lr;
}
LRESULT CALLBACK HookEditBoxWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    
    switch (message)
    {
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
    case WM_MOUSEMOVE:
        HWND relWnd;
        CMyComboBox::s_mapComboWnd.Lookup(hWnd, relWnd);
        ::PostMessage(relWnd, UMSG_EDITBOX_MOUSE_ACTION, (WPARAM)message, lParam);
        break;
    default:
        break;

    }

    return ::CallWindowProc(CMyComboBox::s_oldEditWndProc, hWnd, message, wParam, lParam);
}

void CMyComboBox::SetHooks()
{
	COMBOBOXINFO cbi;
	cbi.cbSize = sizeof(COMBOBOXINFO);
	BOOL bRet = ::GetComboBoxInfo(this->GetSafeHwnd(), &cbi);  
	
	
	if (cbi.hwndList) {
		m_hwndList = cbi.hwndList;
		s_mapListToCombo[cbi.hwndList] = this;
		EnsureListScrollBarHidden();
	}
	m_rcArrow = cbi.rcButton;
	m_rcItem = cbi.rcItem;
	
	LONG_PTR style = GetWindowLongPtr(cbi.hwndCombo, GWL_STYLE);
	int nDropType = (style & CBS_DROPDOWNLIST);
	m_bIsDropList = FALSE;
	if (nDropType == CBS_SIMPLE)
	{
		
	}
	else
	{

		s_oldListWndProc = (WNDPROC)::SetWindowLongPtr(cbi.hwndList, GWLP_WNDPROC, reinterpret_cast<LONG_PTR> (HookListboxWndProc));
		if (nDropType == CBS_DROPDOWNLIST)
		{
			m_bIsDropList = TRUE;
		}
		else 
		{
			CEdit* pEdit = (CEdit*)GetWindow(GW_CHILD);
			if (pEdit)
			{
				s_oldEditWndProc = (WNDPROC)::SetWindowLongPtr(pEdit->GetSafeHwnd(), GWLP_WNDPROC, reinterpret_cast<LONG_PTR> (HookEditBoxWndProc));

				s_mapComboWnd.SetAt(pEdit->GetSafeHwnd(), this->m_hWnd);
				s_mapComboWnd.SetAt(this->m_hWnd, pEdit->GetSafeHwnd());
			}
		}

	}

	
	
	
	s_mapComboWnd.SetAt(cbi.hwndList, this->m_hWnd);
	s_mapComboWnd.SetAt(this->m_hWnd, cbi.hwndList);

	SendMessage(CB_SETITEMHEIGHT, (WPARAM)-1, (LPARAM)m_nBoxHeight);   

}
void CMyComboBox::PreSubclassWindow()
{
    
    CComboBox::PreSubclassWindow();


  


	NONCLIENTMETRICS ncm;
	memset(&ncm, 0, sizeof(NONCLIENTMETRICS));
#if(WINVER >= 0x0600)
	ncm.cbSize = sizeof(NONCLIENTMETRICS) - sizeof(ncm.iPaddedBorderWidth);
#else
	ncm.cbSize = sizeof(NONCLIENTMETRICS);
#endif
	VERIFY(SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICS), &ncm, 0));
	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	lfFont.lfHeight = ncm.lfCaptionFont.lfHeight;
	




	lfFont.lfWeight |= FW_NORMAL;
	lstrcpy(lfFont.lfFaceName, ncm.lfCaptionFont.lfFaceName);
	
	BOOL bFont = m_fontText.CreateFontIndirectW(&lfFont);
	if (bFont) {
		SetFont(&m_fontText);
	}

}



void CMyComboBox::SetMouseOver(BOOL bOn)
{
    static ULONGLONG timeOn = GetTickCount64();
    static ULONGLONG timLeave = GetTickCount64();
    static const UINT TIME_FILTER_MS = 300;

    if (m_bMouseOverBox == bOn)
    {
        return;
    }

    if (bOn)
    {
        
        ULONGLONG span;
        timeOn = GetTickCount64();
        span = timeOn - timLeave;
        TRACE("ON: TimeSpan(%d)\n", span);
        if (span > TIME_FILTER_MS)
        {
            m_bMouseOverBox = TRUE;
        }
    }
    else
    {
        timLeave = GetTickCount64();
        m_bMouseOverBox = FALSE;
    }
}

void CMyComboBox::OnMouseMove(UINT nFlags, CPoint point)
{

    if (!m_bMouseOverBox)
    {
        SetTimer(TIMER_REFRESH_BOX, 50, 0);
    }

    CComboBox::OnMouseMove(nFlags, point);
}

void CMyComboBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{

    CDC dc;
    dc.Attach(lpDrawItemStruct->hDC);
    CRect itemRect(lpDrawItemStruct->rcItem);
    if (m_bSkinColors && IsListScrollable(m_hwndList))
        itemRect.right -= 12;   
    int nState = lpDrawItemStruct->itemState;
    int nIndex = lpDrawItemStruct->itemID;
    int nAction = lpDrawItemStruct->itemAction;

    if (nIndex != -1)
    {
		int n = this->GetItemData(nIndex);
        if (nState & ODS_SELECTED)
        {
            CPen pen;
            
            m_rcDelButton.left = itemRect.right - DEL_RECT_WIDTH;
            m_rcDelButton.top = itemRect.top;
            m_rcDelButton.right = itemRect.right;
            m_rcDelButton.bottom = itemRect.bottom;
			
			
            dc.FillSolidRect(&itemRect, n < 0 ? m_clrBk : m_clrItemBkSel);
            if (m_bMouseHoverOnDelBtn) 
            {
                
                dc.FillSolidRect(&m_rcDelButton, DEL_BUTTON_MOUSE_ON_COLOR);
                pen.CreatePen(1, 2, ITEM_SELECT_TEXT_COLOR);
                itemRect.right -= DEL_RECT_WIDTH;
                
                CRect temDelRect = m_rcDelButton;
                temDelRect.top += 5;
                temDelRect.right -= 5;
                temDelRect.bottom -= 5;
                temDelRect.left += 5;
                
                dc.SelectObject(&pen);

                
                dc.MoveTo(temDelRect.left, temDelRect.top);
                dc.LineTo(temDelRect.right, temDelRect.bottom);
                dc.MoveTo(temDelRect.right, temDelRect.top);
                dc.LineTo(temDelRect.left, temDelRect.bottom);
            }
               
            dc.SetTextColor(n == 1 ? m_clrItemText : m_clrItemTextSel);

			
			this->GetParent()->PostMessage(UMSG_LISTBOX_ITEM_HOVERING, (WPARAM)GetDlgCtrlID(), nIndex);
        }
        else
        {
			
            dc.SetTextColor(m_clrItemText);
            dc.FillSolidRect(itemRect, n < 0 ? RGB(255, 0, 0) : m_clrItemBk);
        }
        dc.SetBkMode(TRANSPARENT);
        if (nState == (ES_WANTRETURN | EN_CHANGE)) 
        {
        }
        CString str;
        GetLBText(nIndex, str);
        itemRect.DeflateRect(2, 0, 0, 0);
		CFont* pOldFont = (CFont*)dc.SelectObject(&m_fontText);
        dc.DrawText(str, itemRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		dc.SelectObject(pOldFont);
    }
    
    dc.Detach();
}


void  CMyComboBox::RectResetCoord(RECT & rect, int offsetX, int offsetY)
{
    rect.right = RECT_WIDTH(rect) + offsetX;
    rect.bottom = RECT_HEIGHT(rect) + offsetY;
    rect.top = offsetY;
    rect.left = offsetX;
}
static void _DrawRoundRect(Gdiplus::Graphics&  g, const CRect& rc, Color clrBorder)
{
	Rect rect(rc.left, rc.top, rc.Width(), rc.Height());
	int cRadius = 5;  

	
	GraphicsPath myPath;
	myPath.StartFigure();

	myPath.AddArc(Rect(Point(rect.X, rect.Y), Size(2 * cRadius, 2 * cRadius)), 180, 90);
	myPath.AddLine(Point(rect.X + cRadius, rect.Y), Point(rect.X + rect.Width - cRadius, rect.Y));
	myPath.AddArc(Rect(Point(rect.X + rect.Width - 2 * cRadius, rect.Y), Size(2 * cRadius, 2 * cRadius)), 270, 90);
	myPath.AddLine(Point(rect.X + rect.Width, rect.Y + cRadius), Point(rect.X + rect.Width, rect.Y + rect.Height - cRadius));
	myPath.AddArc(Rect(Point(rect.X + rect.Width - 2 * cRadius, rect.Y + rect.Height - 2 * cRadius), Size(2 * cRadius, 2 * cRadius)), 0, 90);
	myPath.AddLine(Point(rect.X + rect.Width - cRadius, rect.Y + rect.Height), Point(rect.X + cRadius, rect.Y + rect.Height));
	myPath.AddArc(Rect(Point(rect.X, rect.Y + rect.Height - 2 * cRadius), Size(2 * cRadius, 2 * cRadius)), 90, 90);
	myPath.AddLine(Point(rect.X, rect.Y + rect.Height - cRadius), Point(rect.X, rect.Y + cRadius));
	myPath.CloseFigure();
	Pen pen(clrBorder, 1);
	g.DrawPath(&pen, &myPath);
}

#define USE_COMPATIBLE_DC   0
void CMyComboBox::OnPaint()
{

    CPaintDC dc(this);

    static BOOL bFirstTime = TRUE;
    COLORREF clrBkground(m_clrBk);
    COLORREF clrText(m_clrText);
    COLORREF clrFrame(m_clrFrame);
    POINT ptArrowBeg, ptArrowMid, ptArrowEnd;
    CRect rect, comboRect;
    COMBOBOXINFO cbi;
    cbi.cbSize = sizeof(COMBOBOXINFO);

    GetClientRect(&comboRect);
    GetComboBoxInfo(&cbi);  

    
    rect = comboRect;
    RectResetCoord(rect);

    m_rcArrow = cbi.rcButton;


    int nArrowPaddingX = (m_rcArrow.Width() - ARROW_TRIANGLE_WIDTH) / 2 - 1;
    int nArrowPaddingY = (m_rcArrow.Height() - ARROW_TRIANGLE_HEIGHT) / 2 - 1;

    
    ptArrowBeg.x = m_rcArrow.left + nArrowPaddingX;
    ptArrowBeg.y = m_rcArrow.top + nArrowPaddingY;
    ptArrowMid.x = m_rcArrow.left + m_rcArrow.Width() / 2;
    ptArrowMid.y = ptArrowBeg.y + ARROW_TRIANGLE_HEIGHT;
    ptArrowEnd.x = m_rcArrow.right - nArrowPaddingX;
    ptArrowEnd.y = ptArrowBeg.y;
   
    BOOL bDrawArrowRect = FALSE;
    BOOL bListDropped = GetDroppedState();
    BOOL bCurseInCtrl = FALSE;

    TRACE("OnPaint: Cursor: %d, ListDropped: %d, BtnState: %d, Enable: %d, Over: %d, ArrowOver: %d, DropList: %d\n", IsCaretInWindow(), bListDropped, cbi.stateButton, IsWindowEnabled(), m_bMouseOverBox, m_bMouseOverArrow, m_bIsDropList);

    if (!IsWindowEnabled())
    {
        clrBkground = m_clrDisBk;
        clrText = m_clrDisText;
        clrFrame = m_clrDisFrame;
    }
    else 
    {

        if (m_bMouseOverBox || bListDropped)
        {
            clrFrame = m_clrFrameHov;
            clrText = m_clrTextHov;
           
			clrBkground = m_clrBk;
            if (m_bMouseOverArrow && !m_bIsDropList)
            {
                bDrawArrowRect = TRUE;
            }
        }
        else
        {
            clrText = m_clrText;
            clrFrame = m_clrFrame;
            
			clrBkground = m_clrBk;
        }
    }


    CFont *pOldFont;
    CPen *pOldPen;
    CPen penArrow;
    CBrush brushBkground;
    CBrush brushArrow;
    CString str;

	dc.SetBkMode(TRANSPARENT);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	
	
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), m_clrBk);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	CRect rcBorder = rect;
	
	
    rect.DeflateRect(1, 1, 1, 1);

   
    if (m_bIsDropList)
    {
		memDC.FillSolidRect(rect, clrBkground);
    }
    else
    {
        CRgn rgnBox, rgnEdit;
        rgnBox.CreateRectRgnIndirect(rect);
        rgnEdit.CreateRectRgnIndirect(&cbi.rcItem);
        
        if (rgnBox.CombineRgn(&rgnBox, &rgnEdit, RGN_XOR) == ERROR)
        {
            ASSERT(FALSE);
        }
        if (IsWindowEnabled())
        {
            brushBkground.CreateSolidBrush(clrBkground);
        }
        else {
            brushBkground.CreateSolidBrush(m_clrDisEditOuter);
        }
		memDC.FillRgn(&rgnBox, &brushBkground);
    }

    if (bDrawArrowRect && IsWindowEnabled())
    {
        cbi.rcButton.right = rect.right + 1;
        cbi.rcButton.top = 0;
        cbi.rcButton.bottom = RECT_HEIGHT(rect) + 2;
		memDC.Draw3dRect(&cbi.rcButton, m_clrFrameHov, m_clrFrameHov);
    }

    
    {
		if (m_csTitle.IsEmpty()) {
			GetWindowText(m_csTitle);
		}
        pOldFont = memDC.SelectObject(&m_fontText);
		memDC.SetTextColor(clrText);

        if (!m_bIsDropList && IsWindowEnabled())
        {
            
        }
        else
        {
            cbi.rcItem.left += 1;
			memDC.DrawText(m_csTitle, &cbi.rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
        
    }

    
    {
        penArrow.CreatePen(PS_DASH, 1, m_clrArrow);
        pOldPen = memDC.SelectObject(&penArrow);

        int x = ptArrowBeg.x+1;
        int y = ptArrowBeg.y+1;
        for (; x <= (ptArrowMid.x-1); x++, y++)
        {
			memDC.SetPixel(x, y, m_clrArrow);
        }

        for (; x <= (ptArrowEnd.x-1); x++, y--)
        {
			memDC.SetPixel(x, y, m_clrArrow);
        }

        
    }
	rcBorder.DeflateRect(1, 1);
	Color clrBoder;
	clrBoder.SetFromCOLORREF(clrFrame);
	_DrawRoundRect(g, rcBorder, clrBoder);

	memDC.SelectObject(pOldPen);
	memDC.SelectObject(pOldFont);

	CWnd* pParent = this->GetParent();
	if (m_nBlendAplah > 10 && pParent) {
		BLENDFUNCTION bf;
		bf.BlendOp = AC_SRC_OVER;
		bf.BlendFlags = 0;
		bf.AlphaFormat = 0;
		bf.SourceConstantAlpha = m_nBlendAplah;
		if (m_pBackGround) {
			CDC bkDC;
			bkDC.CreateCompatibleDC(&dc);
			bkDC.SelectObject(m_pBackGround);
			bkDC.SetBkMode(TRANSPARENT);
			CRect rc;
			this->GetWindowRect(&rc);
			pParent->ScreenToClient(&rc);
			dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &bkDC, rc.left, rc.top, SRCCOPY);
			bkDC.DeleteDC();
		}

		dc.AlphaBlend(0, 0, rcClient.Width(), rcClient.Height(),
			&memDC, 0, 0, rcClient.Width(), rcClient.Height(), bf);
	}
	else {
		dc.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), m_clrBk);
		dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	}

	memBmp.DeleteObject();
	memDC.DeleteDC();

}



int CMyComboBox::CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct)
{

    
    
    
    

    LPCWSTR pStr1 = (LPCWSTR)lpCompareItemStruct->itemData1;
    LPCWSTR pStr2 = (LPCWSTR)lpCompareItemStruct->itemData2;

    int nResult = StrCmpW(pStr1, pStr2);

    if (nResult < 0) {
        nResult = -1;
    }
    else if (nResult > 0) {
        nResult = 1;
    }

    return nResult;
}


BOOL CMyComboBox::IsCaretInWindow() const
{
    CRect rect;
    GetWindowRect(&rect);

    CPoint  pt;
    GetCursorPos(&pt);

    TRACE("Window: (%d,%d,%d,%d)\n", RECT_PARAM(rect));
    TRACE("Cursor: (%d,%d)\n", POINT_PARAM(pt));

    return (rect.PtInRect(pt));
}

afx_msg LRESULT CMyComboBox::OnUmsgListboxMousePosition(WPARAM wParam, LPARAM lParam)
{
    if (m_bMouseHoverOnDelBtn && (wParam == -1))
    {
      
      
        return 1;
	}
	else if ((wParam == -1)) {
		int iSel = this->GetCurSel();
		int n = GetItemData(iSel);
		if (n < 0) {
			return 1;
		}

		
		












		
	}
	else {
		
	}
    
    
    
    return 0;
}


void CMyComboBox::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	lpMeasureItemStruct->itemHeight = m_nBoxHeight;
    
}



void CMyComboBox::OnTimer(UINT_PTR nIDEvent)
{
    

    CRect rect;
    GetWindowRect(&rect);

    CPoint  pt;
    GetCursorPos(&pt);

    if (rect.PtInRect(pt))
    {
        ScreenToClient(&pt);
        if (!m_bMouseOverArrow && m_rcArrow.PtInRect(pt))
        {
            m_bMouseOverArrow = TRUE;
            InvalidateRect(&m_rcArrow);
        }

        if (!m_bMouseOverBox)
        {
            m_bMouseOverBox = TRUE;
            
            Invalidate();
        }
    }
    else
    {

        if (!GetDroppedState())
        {
            m_bMouseOverArrow = FALSE;
            m_bMouseOverBox = FALSE;
            Invalidate();
        }
        if (!m_bMouseOverBox)
        {
            KillTimer(TIMER_REFRESH_BOX);
        }
    }
    TRACE("Timer: OverBox: %d, OverArrow: %d\n", m_bMouseOverBox, m_bMouseOverArrow);
   
    CComboBox::OnTimer(nIDEvent);
}


afx_msg LRESULT CMyComboBox::OnUmsgEditboxMouseAction(WPARAM wParam, LPARAM lParam)
{
    UINT msg = (UINT)wParam;

    if (WM_SETFOCUS == msg)
    {
        m_bIsEditFocused = TRUE;
    }
    else if (WM_KILLFOCUS == msg)
    {
        m_bIsEditFocused = FALSE;
    }
    else if (WM_MOUSEMOVE == msg)
    {
        if (!m_bMouseOverBox)
        {
            SetTimer(TIMER_REFRESH_BOX, 50, 0);
        }
    }
    
    return 0;
}
