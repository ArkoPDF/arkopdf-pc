#include "pch.h"
#include "editctrl.h"
#include "../SkinMgr/SkinMgr.h"

#define TIMER_SHOW_CARET	1

CAmdEdt_EditEx::CAmdEdt_EditEx(BOOL bDownUpBtns)
{
	m_uStatus = 0;
	m_bMouseEnter = FALSE;
	m_uCtlID = 0;
	m_iBtnHov = -1;
	m_iBtnPressed = -1;
    m_clrBorderN = Color(255, 255, 255, 255);
    m_clrBorderHov = Color(255, 255, 255, 255);
    m_clrBorderSel = Color(255, 255, 255, 255);
    m_clrBorderCold = Color(255, 255, 255, 255);
    m_clrBg = Color(255, 255, 255, 255);
    m_clrBgCold = Color(255, 255, 255, 255);
    m_clrBgSelection = Color(255, 255, 255, 255);
    m_clrText = Color(255, 0, 0, 0);
    m_clrTextCold = Color(255, 128, 128, 128);
	m_clrParentBg = Color(255, 255, 255, 255);
	m_fFontSize = 12.f*0.75f;
	m_csFont = L"Tahoma";
	m_eAlign = AlignLeft;
	m_iCurCaret = -1;
	m_iSelEnd = -1;

	m_bShowCaret = FALSE;
	m_bFocuse = FALSE;
	m_bEnable = TRUE;
	m_bDownUpBtns = bDownUpBtns;
	
	m_bNumber = FALSE;
	m_bPassworder = FALSE;

	m_nMin = -1000;
	m_nMax = 1000;
}
CAmdEdt_EditEx::~CAmdEdt_EditEx()
{

}

BEGIN_MESSAGE_MAP(CAmdEdt_EditEx, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_KILLFOCUS()
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	

END_MESSAGE_MAP()
void CAmdEdt_EditEx::SendTextChangNotifyMsg()
{
	HWND hEdit = GetSafeHwnd();
	if (hEdit == NULL){
		return;
	}

	
	UINT nCtrlID = m_uCtlID; 
	WPARAM wParam = MAKELPARAM(nCtrlID, EN_CHANGE); 
	LPARAM lParam = (LPARAM)hEdit;

	
	GetParent()->SendMessage(WM_COMMAND, wParam, lParam);
}
BOOL CAmdEdt_EditEx::GetBtn(CPoint point, CRect& rc)
{
	if (m_rcUpBtn.PtInRect(point)) {
		rc = m_rcUpBtn;
		return 1;
	}else if (m_rcDownBtn.PtInRect(point)) {
		rc = m_rcDownBtn;
		return 2;
	}
	return 0;
}
void CAmdEdt_EditEx::SetEnable(BOOL bEnable)
{
	if (m_bEnable != bEnable) {
		m_bEnable = bEnable;
		Invalidate();

		if (!m_bEnable) {
			_EndDrawEditCaret();
			m_iCurCaret = m_iSelEnd = -1;
		}
	}
}
int CAmdEdt_EditEx::GetInt()
{
	if (m_csText.IsEmpty()) {
		return 0;
	}
	CString cs = m_csText;
	if (!m_csSuffix.IsEmpty()) {
		cs.Trim();
		cs.Trim(m_csSuffix);
	}
	

	return _wtoi(cs);
}
float CAmdEdt_EditEx::GetFloat()
{
	if (m_csText.IsEmpty()) {
		return 0;
	}
	CString cs = m_csText;
	if (!m_csSuffix.IsEmpty()) {
		cs.Trim();
		cs.Trim(m_csSuffix);
	}


	return _wtof(cs);
}
void CAmdEdt_EditEx::SetFloat(float f)
{
	if (f<m_nMin || f>m_nMax) {
		return;
	}
	CString csOld = m_csText;
	BOOL bInt = FALSE;
	int n = f;
	if (n == f) {
		bInt = TRUE;
	}
	m_csText.Format(bInt ? L"%.0f" : L"%.1f", f);
	if (!m_csSuffix.IsEmpty()) {
		m_csText += m_csSuffix;
	}
	if (0 == m_csText.Compare(csOld)) {
		return;
	}
	Invalidate();
	SendTextChangNotifyMsg();
}
void CAmdEdt_EditEx::SetInt(int n)
{
	if (n<m_nMin || n>m_nMax) {
		return;
	}
	CString csOld = m_csText;
	m_csText.Format(L"%d", n);
	if (!m_csSuffix.IsEmpty()) {
		m_csText += m_csSuffix;
	}
	if (0 == m_csText.Compare(csOld)) {
		return;
	}
	Invalidate();
	SendTextChangNotifyMsg();
}
CString CAmdEdt_EditEx::GetText(){ 
	CString cs = m_csText;
	if (!m_csSuffix.IsEmpty()) {
		cs.Trim();
		cs.Trim(m_csSuffix);
	}
	return cs;
}
void CAmdEdt_EditEx::SetText(const CString& cs)
{
	CString csOld = m_csText;
	m_csText = cs + m_csSuffix;
	if (0 == m_csText.Compare(csOld)) {
		return;
	}

	Invalidate();
	SendTextChangNotifyMsg();
}
void CAmdEdt_EditEx::LoadColorsFromSkinMgr()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	m_clrBorderN = pSkinMgr->m_clrDlgEditBorderN;
	m_clrBorderHov = pSkinMgr->m_clrDlgEditBorderHov;
	m_clrBorderSel = pSkinMgr->m_clrDlgEditBorderSel;
	m_clrBorderCold = pSkinMgr->m_clrDlgEditBorderCold;
	m_clrBg = pSkinMgr->m_clrDlgEditBg;
	m_clrBgCold = pSkinMgr->m_clrDlgEditBgCold;
	m_clrBgSelection = pSkinMgr->m_clrDlgEditBgSelection;
	m_clrText = pSkinMgr->m_clrDlgEditText;
	m_clrTextCold = pSkinMgr->m_clrDlgEditTextCold;
	m_fFontSize = pSkinMgr->m_fDlgEditFontSize;
}
int CAmdEdt_EditEx::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;


	return 0;
}
void CAmdEdt_EditEx::OnDestroy()
{
	CWnd::OnDestroy();
}
void CAmdEdt_EditEx::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);


	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	_DrawEdit(g);
	if (m_bDownUpBtns) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		_DrawBtns(g, pWinDC);
		pWinDC->Release();
	}
	_DrawEditCaret(g);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_EditEx::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN && GetFocus() == this){
		OnKeyDown(pMsg->wParam, 1, 0);
		return TRUE; 
	}
	return CWnd::PreTranslateMessage(pMsg);
}
static BOOL _IsNumber(UINT nChar) {
	return (nChar >= 0x30 && nChar <= 0x39);
}
static BOOL _IsChar(UINT nChar) {
	return (nChar >= 0x20 && nChar <= 0x7E);
}
void CAmdEdt_EditEx::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (m_iCurCaret >= 0) {
		switch (nChar)
		{
		case VK_LEFT:
			m_iCurCaret = _GetPreviousCaret();
			break;
		case VK_RIGHT:
			m_iCurCaret = _GetNextCaret();
			break;
		case VK_BACK:
			_BackSpaceEditText();
			break;
		case VK_DELETE:
			_DeleteEditText();
			break;
		default:
		{
			if (_IsChar(nChar)) {
				if (m_bNumber) {
					if (_IsNumber(nChar)) {
						if (m_iCurCaret >= 0 && m_iSelEnd >= 0 && m_iCurCaret != m_iSelEnd) {
							_ReplaceEditText(nChar);
						}
						else if (m_iCurCaret >= 0) {
							_InsertEditText(nChar);
						}
					}
				}
				else {
					if (m_iCurCaret >= 0 && m_iSelEnd >= 0 && m_iCurCaret != m_iSelEnd) {
						_ReplaceEditText(nChar);
					}
					else if (m_iCurCaret >= 0) {
						_InsertEditText(nChar);
					}
				}
			}
			
			
		}
		break;
		}
	}
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CAmdEdt_EditEx::OnKillFocus(CWnd* pNewWnd)
{
	CWnd::OnKillFocus(pNewWnd);
	_EndDrawEditCaret();
}
void CAmdEdt_EditEx::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_bEnable) {
		return;
	}
	this->SetFocus();
	m_ptLBtnDown = point;

	if (m_iCurCaret >= 0 && m_iCurCaret >= 0 && m_iCurCaret != m_iCurCaret) {
		
		CRect rcSel = _GetCurSelRect();
		m_iCurCaret = m_iSelEnd = -1;
		if (!rcSel.IsRectEmpty()) {
			rcSel.InflateRect(2, 2);
			InvalidateRect(rcSel);
		}
	}
	int iOldCaret = m_iCurCaret;
	m_iCurCaret = m_iSelEnd = -1;
	if (m_csText.IsEmpty()) {
		m_iCurCaret = 0;
	}
	else {
		m_iCurCaret = _GetCarets(point);
	}

	if (m_iCurCaret != iOldCaret) {
		if (m_iCurCaret >= 0) {
			_StartDrawEditCaret();
		}
		else {
			if (iOldCaret >= 0) {
				_EndDrawEditCaret();
			}
		}
		
			Invalidate();
		
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_EditEx::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (!m_bEnable) {
		return;
	}
	if (m_csText.IsEmpty()) {
		return;
	}
	CRect rcEdit = _GetEditBox(); 
	if (rcEdit.PtInRect(point)) {
		int iCaret = _GetCarets(point);
		if (iCaret >= 0 && m_iCurCaret >= 0 && (m_iCurCaret != iCaret)) {
			m_iSelEnd = iCaret;
			Invalidate();
		}
	}
	else {
		CRect rc;
		int iBtn = GetBtn(point, rc);
		if (iBtn) {
			int i = GetBtn(m_ptLBtnDown, rc);
			if (i == iBtn) {
				
				if (1 == iBtn) {
					
					if (m_bFloat) {
						float f = GetFloat();
						f += 0.1f;
						if (f > m_nMax) {
							f = m_nMax;
						}
						SetFloat(f);
					}
					else {
						int n = GetInt();
						++n;
						if (n > m_nMax) {
							n = m_nMax;
						}
						SetInt(n);
					}
					
				}
				else if (2 == iBtn) {
					if (m_bFloat) {
						float f = GetFloat();
						f -= 0.1f;
						if (f < m_nMin) {
							f = m_nMin;
						}
						SetFloat(f);
					}
					else {
						int n = GetInt();
						--n;
						if (n <= m_nMin) {
							n = m_nMin;
						}
						SetInt(n);
					}
				}
			}
		}
	}
	
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_EditEx::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnRButtonDown(nFlags, point);
}
void CAmdEdt_EditEx::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bEnable) {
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
	if (!m_bMouseEnter) {
		m_bMouseEnter = TRUE;
		Invalidate();
	}
	
	CRect rcBtn;
	int iOldHov = m_iBtnHov;
	int iHov = GetBtn(point, rcBtn);
	if (iOldHov != iHov) {
		if (iHov) {
			m_iBtnHov = iHov;
		}
		if (iHov == 0) {
			m_iBtnHov = -1;
		}
		CRect rc;
		rc.UnionRect(m_rcUpBtn, m_rcDownBtn);
		rc.InflateRect(2, 2);
		InvalidateRect(rc);
	}
	if (iHov > 0) {
		return;
	}

	BOOL bLBtnDown = (GetKeyState(VK_LBUTTON) & 0x8000) != 0;
	if (bLBtnDown && !m_csText.IsEmpty()) {
		if (m_iCurCaret < 0) {
			m_iCurCaret = 0;
		}
		int iCur = _GetCarets(point);
		if (iCur >= 0) {
			m_iSelEnd = iCur;
		
		}
		if (m_iCurCaret >= 0 && m_iSelEnd >= 0 && m_iCurCaret != m_iSelEnd) {
			Invalidate();
		}
		return;
	}

	CWnd::OnMouseMove(nFlags, point);
}
CRect CAmdEdt_EditEx::_GetEditBox()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	rcClient.DeflateRect(4, 4);
	if (m_bDownUpBtns) {
		int w = rcClient.Height() / 2;
		rcClient.right -= w;
		rcClient.right -= 4;
	}
	
	return rcClient;
}
void CAmdEdt_EditEx::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0) {
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	rcClient.DeflateRect(4, 4);
	CRect rcEdit = _GetEditBox();
	m_rcUpBtn = rcEdit;
	m_rcUpBtn.left = rcEdit.right + 1;
	m_rcUpBtn.right = rcClient.right-4;
	m_rcUpBtn.bottom = m_rcUpBtn.top + rcEdit.Height() / 2;
	m_rcUpBtn.top += 2;

	m_rcDownBtn = m_rcUpBtn;
	m_rcDownBtn.top = m_rcUpBtn.bottom + 1;
	m_rcDownBtn.bottom = rcEdit.bottom;
	m_rcDownBtn.bottom -= 2;

}
LRESULT CAmdEdt_EditEx::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	m_bMouseEnter = FALSE;
	InvalidateRect(NULL, FALSE);
	return 0;
}
LRESULT CAmdEdt_EditEx::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	Invalidate();
	return 0;
}
BOOL CAmdEdt_EditEx::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_EditEx::OnTimer(UINT_PTR nIDEvent)
{
	if (TIMER_SHOW_CARET == nIDEvent) {
		CPoint pt1, pt2;
		_GetCaretPos(m_iCurCaret, pt1, pt2);
		CRect rcCaret(pt1.x, pt1.y, pt2.x, pt2.y);
		rcCaret.InflateRect(2, 2);
		InvalidateRect(rcCaret);
		return;
	}
}

void CAmdEdt_EditEx::_BuildCarets()
{
	_FreeCarets();
	if (m_csText.IsEmpty()) {
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC* pDC = GetDC();
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(247, 247, 247));
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CString csNum = GetRenderText();
	int nCharCount = csNum.GetLength();
	

	
	Gdiplus::StringFormat strFormat;
	strFormat.SetFormatFlags(StringFormatFlagsNoClip); 

	CRect rcNum = _GetEditBox();
	
	const WCHAR* pwszText = csNum.GetString();
	Gdiplus::Font font(pSkinMgr->m_csFontMain, m_fFontSize,
		FontStyleRegular, Gdiplus::UnitPoint); 
	
	for (int i = 0; i < nCharCount; i++)
	{
		








		
		
		Gdiplus::CharacterRange charRange = { i, 1 };
		strFormat.SetMeasurableCharacterRanges(1, &charRange);

		
		Gdiplus::Region charRegion;
		
		Gdiplus::Status status = g.MeasureCharacterRanges(
			pwszText,                        
			nCharCount,                      
			&font,                           
			Gdiplus::RectF(0, 0, 2000, 2000), 
			&strFormat,                      
			1,                               
			&charRegion);                    

		if (status != Gdiplus::Ok)
			continue; 

		
		Gdiplus::RectF charRect;
		charRegion.GetBounds(&charRect, &g);
		int w, h = 0;
		CSkinMgr::MeasureText(g, csNum, pSkinMgr->m_csFontMain, m_fFontSize,
			FontStyleRegular, w, h);
		int left = rcNum.left + (int)ceil(charRect.X);
		if (m_eAlign == AlignCenter) {
			left = rcNum.left + (rcNum.Width() - w) / 2;
		}
		else if (m_eAlign == AlignRight) {
			left = rcNum.right - w;
		}
		int top = rcNum.top + (int)ceil(charRect.Y);
		CRect* rc = new CRect(left, top, left + (int)ceil(charRect.Width), top + (int)ceil(charRect.Height));
		m_lsCharPos.Add(rc);
		
	}

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
	ReleaseDC(pDC);

	return;
}
void CAmdEdt_EditEx::_FreeCarets()
{
	int n = m_lsCharPos.GetSize();
	for (int i = 0; i < n; i++) {
		CRect* p = m_lsCharPos[i];
		if (p) {
			delete p;
		}
	}
	m_lsCharPos.RemoveAll();
}
int CAmdEdt_EditEx::_GetCarets(CPoint point)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.PtInRect(point)) {
		if (m_csText.IsEmpty()) {
			_FreeCarets();
			return 0;
		}

		_BuildCarets();

		int n = m_lsCharPos.GetSize();
		for (int i = 0; i < n; i++) {
			if (!m_csSuffix.IsEmpty()) {
				if (i == n - 1) {
					break;
				}
			}
			CRect* p = m_lsCharPos[i];
			if (p) {
				if (p->PtInRect(point)) {
					CRect rc = *p;
					if ((rc.left + rc.Width() / 2) <= point.x) {
						return i + 1;
					}
					else {
						return i;
					}
				}
			}
		}
		if (n) {
			CRect rc0 = m_lsCharPos[0];
			if (rc0.left > point.x) {
				return 0;
			}
			CRect rcN = m_lsCharPos[n-1];
			if (rcN.right < point.x) {
				if (!m_csSuffix.IsEmpty()) {
					return n - 1;
				}
				return n;
			}
		}
		

	}
	return -1;
}
BOOL CAmdEdt_EditEx::_GetCaretPos(int iCaret, CPoint& pt1, CPoint& pt2)
{
	if (iCaret < 0) {
		return FALSE;
	}
	if (0 == iCaret && m_csText.IsEmpty()) {
		CRect rc = _GetEditBox();
		if (m_eAlign == AlignLeft) {
			pt1.x = rc.left;
			pt2.x = rc.left;
			
		}
		else if (m_eAlign == AlignCenter) {
			pt1.x = rc.left + rc.Width() / 2;
			pt2.x = rc.left + rc.Width() / 2;
		}
		else if (m_eAlign == AlignRight) {
			pt1.x = rc.right;
			pt2.x = rc.right;
		}
		pt1.y = rc.top;
		pt2.y = rc.bottom - 4;
		return TRUE;
	}
	int n = m_lsCharPos.GetSize();
	if (iCaret >= n) {
		int i = n - 1;
		if (n > 1 && !m_csSuffix.IsEmpty()) {
			i = n - 2;
		}
		CRect* p = m_lsCharPos[i];
		pt1 = CPoint(p->right, p->top);
		pt2 = CPoint(p->right, p->bottom);
		return TRUE;
	}
	CRect* p = m_lsCharPos[iCaret];
	pt1 = p->TopLeft();
	pt2 = CPoint(p->left, p->bottom);
	return TRUE;
}
int CAmdEdt_EditEx::_GetPreviousCaret()
{
	int iCur = m_iCurCaret;
	if (--iCur < 0) {
		iCur = 0;
	}
	return iCur;

}
int CAmdEdt_EditEx::_GetNextCaret()
{
	int n = m_lsCharPos.GetSize();
	int iCur = m_iCurCaret;
	if (++iCur > n) {
		iCur = n;
	}
	return iCur;
}
CRect CAmdEdt_EditEx::_GetCurSelRect()
{
	if (m_iCurCaret >= 0 && m_iSelEnd >= 0) {
		int start = m_iCurCaret;
		int end = m_iSelEnd;
		if (start > end) {
			int t = start;
			start = end;
			end = t;
		}

		CPoint ptStart1, ptStart2;
		_GetCaretPos(start, ptStart1, ptStart2);
		CPoint ptEnd1, ptEnd2;
		_GetCaretPos(end, ptEnd1, ptEnd2);
		return CRect(ptStart1.x, ptStart1.y, ptEnd2.x, ptEnd2.y);
	}
	return CRect(0, 0, 0, 0);
}
CString CAmdEdt_EditEx::GetRenderText()
{
	CString csText = m_csText;
	if (m_bPassworder) {
		UINT ch = 0x2022;
		int n = csText.GetLength();
		for (int i = 0; i < n; i++) {
			csText.SetAt(i, ch);
		}
	}
	return csText;
}
void CAmdEdt_EditEx::_DrawEdit(Gdiplus::Graphics& g)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	BOOL bHov = ((m_uStatus & CBS_OVER) == CBS_OVER);
	Color clr_bg = m_bEnable ? m_clrBg : m_clrBgCold;
	Color clr_border = m_bEnable ? (bHov ? m_clrBorderHov : (m_bFocuse ? m_clrBorderSel: m_clrBorderN)) : m_clrBorderCold;

	CSkinMgr::FilleRect(g, rcClient, m_clrParentBg);

	CRect rcBorder = rcClient;
	rcBorder.right -= 1;
	rcBorder.bottom -= 1;
	CSkinMgr::DrawRoundRect(g, rcBorder, 6, 1,
		clr_border, TRUE, clr_bg);

	CString csText = GetRenderText();
	if (!csText.IsEmpty()) {
		
		if (m_iCurCaret >= 0 && m_iSelEnd >= 0 && m_iCurCaret != m_iSelEnd) {
			CRect rcSel = _GetCurSelRect();
			if (!rcSel.IsRectEmpty()) {
				CSkinMgr::FilleRect(g, rcSel, m_clrBgSelection);
			}
		}
		CRect rcText = _GetEditBox();
		
		RectF rcF;
		rcF.X = rcText.left;
		rcF.Y = rcText.top;
		rcF.Width = rcText.Width();
		rcF.Height = rcText.Height();
		Color clrText = m_bEnable ? m_clrText : m_clrTextCold;
		
		CSkinMgr::DrawText(g, csText, rcF, m_eAlign == AlignCenter, FALSE, TRUE,
			clrText,
			m_csFont,
			m_fFontSize,
			FontStyleRegular, m_eAlign == AlignRight);
	}

}
void CAmdEdt_EditEx::_StartDrawEditCaret()
{
	if (m_iCurCaret >= 0) {
		m_bShowCaret = TRUE;
		CPoint pt1, pt2;
		_GetCaretPos(m_iCurCaret, pt1, pt2);
		CRect rcCaret(pt1.x, pt1.y, pt2.x, pt2.y);
		rcCaret.InflateRect(2, 0);
		InvalidateRect(rcCaret);
		SetTimer(TIMER_SHOW_CARET, 500, NULL);
	}
}
void CAmdEdt_EditEx::_DrawBtns(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC)
{
	if (!m_bDownUpBtns) {
		return;
	}
	CRect rcBg;
	if (m_iBtnHov == 1) {
		rcBg = m_rcUpBtn;

	}
	else if (m_iBtnHov == 2) {
		rcBg = m_rcDownBtn;
	}
	if (!rcBg.IsRectEmpty()) {
		rcBg.InflateRect(0, 2);
		CSkinMgr::DrawRoundRect(g, rcBg, 2, 1, m_clrBorderN, TRUE, m_clrBorderN);
	}
	else {
		rcBg.UnionRect(m_rcDownBtn, m_rcUpBtn);
		CSkinMgr::FilleRect(g, rcBg, m_clrBg);
	}
	IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetDlgEditUpArrowIcon();
	if (pBmp) {
		int left = m_rcUpBtn.left + (m_rcUpBtn.Width() - pBmp->GetWidth()) / 2;
		int top = m_rcUpBtn.top;
		pWinDC->SetDIBits(pBmp, left, top);
	}
	pBmp = CSkinMgr::Get()->GetDlgEditDownArrowIcon();
	if (pBmp) {
		int left = m_rcDownBtn.left + (m_rcDownBtn.Width() - pBmp->GetWidth()) / 2;
		int top = m_rcDownBtn.bottom - pBmp->GetHeight();
		pWinDC->SetDIBits(pBmp, left, top);
	}
}
void CAmdEdt_EditEx::_DrawEditCaret(Gdiplus::Graphics& g)
{
	if (m_iCurCaret >= 0) {
		if (m_bShowCaret) {
			CSkinMgr* pSkinMgr = CSkinMgr::Get();
			Color clr = pSkinMgr->m_clrText89;
			CPoint pt1, pt2;
			_GetCaretPos(m_iCurCaret, pt1, pt2);
			CRect rcCaret(pt1.x+1, pt1.y, pt2.x + 1, pt2.y);

			
			CSkinMgr::DrawLine(g, clr, 1, rcCaret.left, rcCaret.top, rcCaret.right, rcCaret.bottom);
		}

		m_bShowCaret = !m_bShowCaret;
	}
}
void CAmdEdt_EditEx::_EndDrawEditCaret()
{
	m_bShowCaret = FALSE;
	if (m_iCurCaret >= 0) {
		CPoint pt1, pt2;
		_GetCaretPos(m_iCurCaret, pt1, pt2);
		CRect rcCaret(pt1.x, pt1.y, pt2.x, pt2.y);
		rcCaret.InflateRect(2, 0);
		InvalidateRect(rcCaret);
	}
	m_iCurCaret = -1;
	KillTimer(TIMER_SHOW_CARET);
}
void CAmdEdt_EditEx::_ReplaceEditText(UINT nChar)
{

	if (m_csText.IsEmpty() || m_iCurCaret < 0 || m_iSelEnd < 0) {
		return;
	}
	int start = m_iCurCaret;
	int end = m_iSelEnd;
	if (start > end) {
		int temp = start;
		start = end;
		end = temp;
	}
	CString csNew;
	CString csNum = m_csText;
	int nLen = csNum.GetLength();
	CString cs;
	cs += (wchar_t)nChar;
	if (start > 0 && end < nLen) {
		csNew = csNum.Left(start) + cs + csNum.Right(nLen - end);
	}
	else if (start == 0 && end < nLen) {
		csNew = cs + csNum.Right(nLen - end);
	}
	else if (start > 0 && end == nLen) {
		csNew = csNum.Left(start) + cs;
	}
	else if (start == 0 && end == nLen) {
		csNew += (wchar_t)nChar;
	}
	if (m_bNumber) {
		csNew.Trim();
		if (!m_csSuffix.IsEmpty()) {
			csNew.Trim(m_csSuffix);
		}
		int n = _wtoi(csNew);
		if (n < m_nMin || n>m_nMax) {
			return;
		}
	}

	m_csText = csNew;
	m_csText.Trim();
	if (!m_csSuffix.IsEmpty()) {
		m_csText.Trim(m_csSuffix);
		m_csText += m_csSuffix;
	}
	
	_BuildCarets();
	m_iCurCaret = m_iSelEnd = -1;
	Invalidate();
	SendTextChangNotifyMsg();
}
void CAmdEdt_EditEx::_InsertEditText(UINT nChar)
{
	if (m_iCurCaret < 0) {
		return;
	}

	CString csNew = m_csText;
	if (csNew.IsEmpty()) {
		csNew += (wchar_t)nChar;
	}
	else {
		
		int nLen = csNew.GetLength();

		if (m_iCurCaret == 0) {
			CString cs;
			cs += (wchar_t)nChar;
			csNew = cs + csNew;
		}
		else if (m_iCurCaret == nLen) {
			csNew += (wchar_t)nChar;
		}
		else {
			CString cs;
			cs += (wchar_t)nChar;
			csNew.Insert(m_iCurCaret, cs);
		}
	}
	if (m_bNumber) {
		csNew.Trim();
		if (!m_csSuffix.IsEmpty()) {
			csNew.Trim(m_csSuffix);
		}
		int n = _wtoi(csNew);
		if (n < m_nMin || n>m_nMax) {
			return;
		}
	}
	m_csText = csNew;
	m_csText.Trim();
	if (!m_csSuffix.IsEmpty()) {
		m_csText.Trim(m_csSuffix);
		m_csText += m_csSuffix;
	}
	

	m_iSelEnd = -1;
	m_iCurCaret++;
	_BuildCarets();
	Invalidate();
	SendTextChangNotifyMsg();
}
void CAmdEdt_EditEx::_BackSpaceEditText()
{
	if (m_iCurCaret <= 0 || m_csText.IsEmpty()) {
		return;
	}
	if (m_iCurCaret >= 0
		&& m_iSelEnd > 0
		&& m_iSelEnd != m_iCurCaret) {
		_DeleteEditText();
		return;
	}
	int iPrev = m_iCurCaret - 1;
	m_csText.Delete(iPrev);
	m_iSelEnd = -1;
	m_iCurCaret--;
	if (m_csText.IsEmpty()) {
		m_iCurCaret = 0;
	}
	_BuildCarets();
	Invalidate();
	SendTextChangNotifyMsg();
}
void CAmdEdt_EditEx::_DeleteEditText()
{
	if (m_csText.IsEmpty() || m_iCurCaret < 0 || m_iCurCaret < 0 || m_iSelEnd < 0) {
		return;
	}
	
	int nLen = m_csText.GetLength();
	if (m_iCurCaret >= 0
		&& m_iSelEnd > 0
		&& m_iSelEnd != m_iCurCaret) {

		int start = m_iCurCaret;
		int end = m_iSelEnd;
		if (start > end) {
			int temp = start;
			start = end;
			end = temp;
		}
		if (start > 0 && end < nLen) {
			m_csText.Delete(start, end - start);
			m_iCurCaret = start;
		}
		else if (start == 0 && end < nLen) {
			m_csText = m_csText.Right(nLen - end);
			m_iCurCaret = 0;
		}
		else if (start > 0 && end == nLen) {
			m_csText = m_csText.Left(start);
			m_iCurCaret = start;
		}
		else if (start == 0 && end == nLen) {
			m_csText = L"";
			m_iCurCaret = 0;
		}

		if (m_csText.IsEmpty()) {
			m_iCurCaret = 0;
		}
		
		_BuildCarets();
		m_iSelEnd = -1;
		Invalidate();
		SendTextChangNotifyMsg();
		return;
	}

	
	if (nLen == m_iCurCaret) {
		return;
	}
	m_csText.Delete(m_iCurCaret);
	if (m_csText.IsEmpty()) {
		m_iCurCaret = 0;
	}
	_BuildCarets();
	Invalidate();
	SendTextChangNotifyMsg();
}


