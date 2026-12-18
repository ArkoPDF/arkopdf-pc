#include "pch.h"
#include "scrollbar.h"
#include "../SkinMgr/SkinMgr.h"

#define MIN_THUMB_SIZE 16
using namespace Gdiplus;
void CAmdEdt_ScrollBar::SetScrollPos(long long nPos)
{
	m_nPos = nPos;
	float scale = CalcMapScale();
	





	m_nThumbOffset = ((float)m_nPos) * scale;
	if (m_pOwner) {
		m_pOwner->InvalidateRect(m_rect);
	}
}
BOOL CAmdEdt_ScrollBar::OnLBtnDown(CPoint point)
{
	if (!m_rect.PtInRect(point)) {
		return FALSE;
	}
	
	
	
	m_ptMouse = point;
	m_bDragingThumbn = FALSE;
	CRect rcThumb = CalcThumbRect();
	m_bThumbPressed = rcThumb.PtInRect(point);
	if (m_bThumbPressed) {
		if (m_pOwner) {
			m_pOwner->SetCapture();
		}
	}
	m_ptLBtnDown = point;
	
	return TRUE;
}
BOOL CAmdEdt_ScrollBar::OnLBtnUp(CPoint point)
{
	if (m_ptLBtnDown.x <= 0 && m_ptLBtnDown.y <= 0) {
		return FALSE;
	}
	if (m_pOwner && (m_pOwner->GetCapture() == m_pOwner)) {
		ReleaseCapture();
	}
	CRect rcThumbOld = CalcThumbRect();
	if (rcThumbOld.PtInRect(point)) {

	}
	else {
		
		if (!m_bDragingThumbn) {
			int nScrollCode = 0;
			if (m_nBar == SB_VERT) {
				if (point.y < rcThumbOld.top) {
					nScrollCode = SB_PAGEUP;
				}
				else if (point.y > rcThumbOld.bottom) {
					nScrollCode = SB_PAGEDOWN;
				}
				WPARAM wParam = MAKELONG(nScrollCode, 0);
				m_pOwner->SendMessage(WM_VSCROLL, wParam, 0);
			}
			else {
				if (point.x < rcThumbOld.left) {
					nScrollCode = SB_PAGEUP;
				}
				else if (point.x > rcThumbOld.right) {
					nScrollCode = SB_PAGEDOWN;
				}
				WPARAM wParam = MAKELONG(nScrollCode, 0);
				m_pOwner->SendMessage(WM_HSCROLL, wParam, 0);
			}
		}
	}
	
	m_bDragingThumbn = FALSE;
	m_bThumbPressed = FALSE;
	m_ptLBtnDown = CPoint(-1, -1);
	return TRUE;
}
BOOL CAmdEdt_ScrollBar::OnMouseMove(UINT nFlags, CPoint point)
{
	CRect rcThumbOld = CalcThumbRect();
	BOOL bLBtnDownding = (nFlags & MK_LBUTTON);
	if (m_bThumbPressed && bLBtnDownding) {
		int offset = (m_nBar == SB_VERT) ? (point.y - m_ptMouse.y) : (point.x - m_ptMouse.x);
		m_ptMouse = point;
		m_bDragingThumbn = TRUE;
		if (offset == 0) {
			return TRUE;
		}
		m_nThumbOffset += offset;
		
		if (m_nThumbOffset < 0) {
			m_nThumbOffset = 0;
		}
		BOOL bEnd = FALSE;
		if ((m_nBar == SB_VERT)) {
			if ((m_nThumbOffset + m_nThumSize) > m_rect.Height()) {
				m_nThumbOffset = m_rect.Height() - m_nThumSize;
				bEnd = TRUE;
			}
		}
		else {
			if ((m_nThumbOffset + m_nThumSize) > m_rect.Width()) {
				m_nThumbOffset = m_rect.Width() - m_nThumSize;
				bEnd = TRUE;
			}
		}


		float scale = CalcMapScale();
		





		m_nPos = ((float)m_nThumbOffset) / scale;
		if (bEnd) {
			m_nPos = m_nMax - m_nPage;
		}
		if (m_pOwner) {
			WPARAM wParam = MAKELONG(SB_THUMBTRACK, m_nPos);
			m_pOwner->SendMessage((m_nBar == SB_VERT) ? WM_VSCROLL : WM_HSCROLL, wParam, 0);
			CRect rcThumb = CalcThumbRect();
			CRect rcInv;
			rcInv.UnionRect(rcThumb, rcThumbOld);
			
			::SetCursor(::LoadCursor(NULL, IDC_ARROW));

			CRect rc = m_rect;
			rc.InflateRect(2, 2);
			m_pOwner->InvalidateRect(&rc);
		}

		return TRUE;
	}
	else if(m_rect.PtInRect(point)){
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));

		BOOL b = m_bHoveringThumb;
		m_bHoveringThumb = rcThumbOld.PtInRect(point);
		if (b!= m_bHoveringThumb) {
			CRect rcInv = rcThumbOld;
			rcInv.InflateRect(2, rcInv.Height());
			if (m_nBar == SB_VERT) {
				rcInv.InflateRect(2, rcInv.Height());
			}
			else {
				rcInv.InflateRect(rcInv.Width(), 2);
			}
			
			m_pOwner->InvalidateRect(&rcInv);
		}
		return TRUE;
	}
	OnMouseLeave(nFlags, point);
	return FALSE;
}
BOOL CAmdEdt_ScrollBar::OnMouseLeave(UINT nFlags, CPoint point)
{
	if (m_bHoveringThumb) {
		BOOL bPressed = (m_nBar == SB_VERT) ? (m_ptLBtnDown.y > 0) : (m_ptLBtnDown.x > 0);
		BOOL bLBtnDownding = (nFlags & MK_LBUTTON);
		if (bPressed && bLBtnDownding) {
		}
		else {
			m_bHoveringThumb = FALSE;
			if (m_pOwner) {
				m_pOwner->InvalidateRect(m_rect);
			}
		}
	}
	return TRUE;
}
void CAmdEdt_ScrollBar::SetScrollInfo(int nMin, int nMax, int nPage) {
	m_nMin = nMin; m_nMax = nMax; m_nPage = nPage;
	float dbScale = CalcMapScale();
	m_nThumSize = ((float)(m_nBar == SB_VERT ? (m_rect.Height()+1):(m_rect.Width()+1))) * dbScale; 
	if (m_nThumSize < MIN_THUMB_SIZE) {
		m_nThumSize = MIN_THUMB_SIZE;
		m_bUseFixedThumbSize = TRUE;
	}
	else {
		m_bUseFixedThumbSize = FALSE;
	}

}
CRect CAmdEdt_ScrollBar::CalcThumbRect()
{
	CRect rcThumb = m_rect;
	
	if (m_nBar == SB_VERT) {
		rcThumb.DeflateRect(1, 0);
		rcThumb.top += m_nThumbOffset;
		rcThumb.bottom = rcThumb.top + m_nThumSize;
	}
	else {
		rcThumb.DeflateRect(0, 1);
		rcThumb.left += m_nThumbOffset;
		rcThumb.right = rcThumb.left + m_nThumSize;
	}
	
	return rcThumb;
}
float CAmdEdt_ScrollBar::CalcMapScale()
{
	long long nRange = m_nMax - m_nMin + 1;
	float dbScale = ((float)(m_nPage)) / (float)(nRange);
	if (m_bUseFixedThumbSize) {
		dbScale = ((float)(m_nPage - MIN_THUMB_SIZE)) / (float)(nRange);
	}
	return dbScale;
}

void CAmdEdt_ScrollBar::Draw(CDC* pDC)
{


	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias); 
	g.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality);
	CRect rcThumbOld = CalcThumbRect();
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Color clr = m_bHoveringThumb ? pSkinMgr->m_clrScrollBarThumbHover : pSkinMgr->m_clrScrollBarThumb;
	













	CRect rc = rcThumbOld;
	if (m_nBar == SB_VERT) {

		CSkinMgr::DrawRoundRect(g, rcThumbOld, rcThumbOld.Width()/2, 1, clr, TRUE, clr);
	}
	else {
		CSkinMgr::DrawRoundRect(g, rcThumbOld, rcThumbOld.Height() / 2, 1, clr, TRUE, clr);
	}
	
	

}