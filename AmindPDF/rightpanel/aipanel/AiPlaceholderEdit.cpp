#include "pch.h"
#include "AiPlaceholderEdit.h"

namespace aipanel
{

BEGIN_MESSAGE_MAP(PlaceholderEdit, CEdit)
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, &PlaceholderEdit::OnMouseLeave)
END_MESSAGE_MAP()

PlaceholderEdit::PlaceholderEdit()
	: m_bShowing(FALSE), m_bHover(FALSE), m_bTracking(FALSE)
	, m_pHintFont(NULL), m_pNormalFont(NULL)
{
}

PlaceholderEdit::~PlaceholderEdit()
{
	
}

void PlaceholderEdit::SetPlaceholder(LPCTSTR pszText, CFont* pHintFont, CFont* pNormalFont)
{
	m_csPlaceholder = (pszText != NULL) ? pszText : _T("");
	m_pHintFont = pHintFont;
	m_pNormalFont = pNormalFont;

	



	if (GetSafeHwnd() == NULL || ::GetFocus() == GetSafeHwnd()) {
		return;
	}
	if (GetWindowTextLength() == 0) {
		ShowPlaceholder();
	}
}

void PlaceholderEdit::ShowPlaceholder()
{
	if (m_bShowing || m_csPlaceholder.IsEmpty() || GetSafeHwnd() == NULL) {
		return;
	}
	m_bShowing = TRUE;
	if (m_pHintFont != NULL) {
		SetFont(m_pHintFont);   
	}
	SetWindowText(m_csPlaceholder);
	



	SetSel(0, 0);
	Invalidate(FALSE);
}

void PlaceholderEdit::HidePlaceholder()
{
	if (!m_bShowing) {
		return;
	}
	m_bShowing = FALSE;
	if (m_pNormalFont != NULL) {
		SetFont(m_pNormalFont);   
	}
	SetWindowText(_T(""));
}

CString PlaceholderEdit::GetRealText() const
{
	if (m_bShowing) {
		return CString();   
	}
	CString cs;
	if (GetSafeHwnd() != NULL) {
		GetWindowText(cs);
	}
	cs.Trim();
	return cs;
}

void PlaceholderEdit::Clear()
{
	HidePlaceholder();   
	if (GetSafeHwnd() == NULL) {
		return;
	}
	SetWindowText(_T(""));
	
	if (::GetFocus() != GetSafeHwnd()) {
		ShowPlaceholder();
	}
}

void PlaceholderEdit::OnSetFocus(CWnd* pOldWnd)
{
	CEdit::OnSetFocus(pOldWnd);
	



	HidePlaceholder();
	NotifyParentFrame();   
}

void PlaceholderEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);
	
	if (GetWindowTextLength() == 0) {
		ShowPlaceholder();
	}
	NotifyParentFrame();   
}

BOOL PlaceholderEdit::HasFocusNow() const
{
	return (GetSafeHwnd() != NULL && ::GetFocus() == GetSafeHwnd()) ? TRUE : FALSE;
}

void PlaceholderEdit::NotifyParentFrame()
{
	





	CWnd* pParent = GetParent();
	if (pParent == NULL || GetSafeHwnd() == NULL) {
		return;
	}
	CRect rc;
	GetWindowRect(&rc);
	pParent->ScreenToClient(&rc);
	rc.InflateRect(4, 4);   
	pParent->InvalidateRect(rc, FALSE);
}

void PlaceholderEdit::OnMouseMove(UINT nFlags, CPoint point)
{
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
	if (!m_bHover) {
		m_bHover = TRUE;
		NotifyParentFrame();   
	}
	CEdit::OnMouseMove(nFlags, point);
}

LRESULT PlaceholderEdit::OnMouseLeave(WPARAM, LPARAM)
{
	m_bTracking = FALSE;
	if (m_bHover) {
		m_bHover = FALSE;
		NotifyParentFrame();
	}
	return 0;
}

} 
