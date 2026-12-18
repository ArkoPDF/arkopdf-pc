#include "pch.h"
#include "../AmindPDF.h"
#include "../MainFrm.h"
#include "mainfrm_titlebtns.h"
#include <gdiplusenums.h>
#include "../Amd_Language.h"

#include "../rightpanel/thumbbar_widgets.h"
#include "../FileMgr/FileDateMgr.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"
#include "../Plugin/plugin_ui.h"   


#define TITLBTN_INNER_MARGIN	4
#define TITLBTN_SPACE_H	16

CAmdEdt_CmdUI::CAmdEdt_CmdUI(CAmdEdt_TitleBtn* pBtn) {
	m_pBtn = pBtn;
	
}
CAmdEdt_CmdUI::~CAmdEdt_CmdUI() {

}

void CAmdEdt_CmdUI::Enable(BOOL bOn)
{
	if (m_pBtn) {
		m_pBtn->EnableButton(bOn);
	}
}
void CAmdEdt_CmdUI::SetCheck(int nCheck)
{
	if (m_pBtn) {
		m_pBtn->SetCheck(nCheck != 0);
	}
}
void CAmdEdt_CmdUI::SetRadio(BOOL bOn)
{

}
void CAmdEdt_CmdUI::SetText(LPCTSTR lpszText)
{
	
}


CAmdEdt_TitleBtn::CAmdEdt_TitleBtn() : m_cmdUI(this)
{
	m_bCheck = FALSE;
	m_bHovering = FALSE;
	m_bPressed = FALSE;
	m_bDisabled = FALSE;
	m_nCmdID = -1;
	m_pCmdTargetWnd = NULL;
	m_pParent = NULL;
	
	m_csText = L"";
	m_MenuID = -1;

	m_pBmp = NULL;
	m_pHilightBmp = NULL;
	m_pSelBmp = NULL;
	m_pColdBmp = NULL;
	m_bThemeTint = FALSE;
	m_pTintSrcN = NULL;
	m_pTintSrcS = NULL;
	m_pTintOwnN = NULL;
	m_pTintOwnS = NULL;
	m_uTintClrN = 0;
	m_uTintClrS = 0;

	m_bSep = FALSE;
	m_nBmpWidth = 32;
	m_nBmpHeight = 32;
	m_clrText = (ARGB)Color::Black;
	m_clrHoverText = (ARGB)Color::Black;
	m_clrSelText = (ARGB)Color::Black;
	m_clrBg = RGB(255, 255, 255);
	m_clrHoveringBg = (DWORD)(-1);
	m_clrSelBg = (DWORD)(-1);
	m_pFont = NULL;
	m_bVisible = TRUE;
	m_nMarginH = TITLBTN_INNER_MARGIN;
	m_nMarginV = TITLBTN_INNER_MARGIN;
	m_bTransparent = FALSE;
	m_nIconTextSpace = 2;
	m_nDropAreaWidth = 0;
	m_bIgnorCheck = FALSE;
	

	m_bShowTitle = TRUE;
	m_bShowMenuInMainFrame = TRUE;
	m_bShowDropArrow = FALSE;
	m_bSplitBtn = FALSE;
	m_bDropPressed = FALSE;
	m_bHoverDrop = FALSE;
	m_bSkipBaseBg = FALSE;
	m_bPopOnly = FALSE;
	m_bShowMenuInTitleBar = FALSE;
	m_pWndPopBar = NULL;
	m_nPopupFlag = TOOLBTN_POPBAR_POP_LBTNUP;
	m_pDlg = NULL;
	m_pFuncShowMenu = NULL;

	m_fFontSize = 0.f;
	m_eFontStyle = Gdiplus::FontStyleRegular;
	m_nBottom = 0;
}

CAmdEdt_TitleBtn::~CAmdEdt_TitleBtn()
{
	
	if (m_pTintOwnN) {
		m_pTintOwnN->Release();
		m_pTintOwnN = NULL;
	}
	if (m_pTintOwnS) {
		m_pTintOwnS->Release();
		m_pTintOwnS = NULL;
	}
	
















}

void CAmdEdt_TitleBtn::SetRect(LPCRECT lpRect) {
	m_rect = *lpRect;
}


void CAmdEdt_TitleBtn::SetShowDropArrow(BOOL bShowDropArrow)
{
	m_bShowDropArrow = bShowDropArrow;




}












BOOL CAmdEdt_TitleBtn::IsPtInDropArea(const CPoint& pt)
{
	if (!m_bShowDropArrow) {
		return FALSE;
	}
	int w = GetDropAreaWidth();
	if (w <= 0) {
		return FALSE;
	}
	if (w > m_rect.Width()) {
		w = m_rect.Width();
	}
	CRect rcDrop = m_rect;
	rcDrop.left = rcDrop.right - w;
	return rcDrop.PtInRect(pt);
}










void CAmdEdt_TitleBtn::SetHoverDrop(BOOL bHoverDrop)
{
	if (m_bHoverDrop == bHoverDrop) {
		return;
	}
	m_bHoverDrop = bHoverDrop;
	if (m_pParent) {
		CRect rcInv = m_rect;
		rcInv.InflateRect(2, 2);
		m_pParent->InvalidateRect(rcInv);
	}
}


CRect CAmdEdt_TitleBtn::GetHoverZoneRect()
{
	CRect rc = m_rect;
	int w = GetDropAreaWidth();
	if (w <= 0) {
		return rc;
	}
	if (w > rc.Width()) {
		w = rc.Width();
	}
	if (m_bHoverDrop) {
		rc.left = rc.right - w;     
	}
	else {
		rc.right -= w;              
	}
	return rc;
}


CRect CAmdEdt_TitleBtn::GetIconZoneRect()
{
	CRect rc = m_rect;
	int w = GetDropAreaWidth();
	if (w <= 0) {
		return rc;
	}
	if (w > rc.Width()) {
		w = rc.Width();
	}
	rc.right -= w;
	return rc;
}







static BOOL _IsMonochromeIcon(IPDF_DIBitmap* pBmp)
{
	if (pBmp == NULL || pBmp->GetBpp() != 32) {
		return FALSE;
	}
	const int w = pBmp->GetWidth();
	const int h = pBmp->GetHeight();
	unsigned char* p = pBmp->GetPixels();
	if (w <= 0 || h <= 0 || p == NULL) {
		return FALSE;
	}
	const unsigned nPitch = pBmp->GetPitch();
	DWORD uInk = 0;
	BOOL bHasInk = FALSE;
	for (int y = 0; y < h; ++y) {
		const DWORD* pRow = (const DWORD*)(p + (size_t)y * nPitch);
		for (int x = 0; x < w; ++x) {
			if ((pRow[x] >> 24) < 250) {
				continue;
			}
			const DWORD uRgb = pRow[x] & 0x00FFFFFFu;
			if (!bHasInk) {
				uInk = uRgb;
				bHasInk = TRUE;
				continue;
			}
			const int dr = (int)((uRgb >> 16) & 0xFF) - (int)((uInk >> 16) & 0xFF);
			const int dg = (int)((uRgb >> 8) & 0xFF) - (int)((uInk >> 8) & 0xFF);
			const int db = (int)(uRgb & 0xFF) - (int)(uInk & 0xFF);
			if (dr > 12 || dr < -12 || dg > 12 || dg < -12 || db > 12 || db < -12) {
				return FALSE;
			}
		}
	}
	return bHasInk;
}



static BOOL _RefreshTintCopy(IPDF_DIBitmap* pSrc, IPDF_DIBitmap** ppDst, DWORD uArgb)
{
	if (pSrc == NULL || ppDst == NULL) {
		return FALSE;
	}
	const int w = pSrc->GetWidth();
	const int h = pSrc->GetHeight();
	if (w <= 0 || h <= 0) {
		return FALSE;
	}
	if (*ppDst != NULL && ((*ppDst)->GetWidth() != w || (*ppDst)->GetHeight() != h)) {
		(*ppDst)->Release();
		*ppDst = NULL;
	}
	if (*ppDst == NULL) {
		*ppDst = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
		if (*ppDst == NULL) {
			return FALSE;
		}
	}
	unsigned char* pS = pSrc->GetPixels();
	unsigned char* pD = (*ppDst)->GetPixels();
	if (pS == NULL || pD == NULL) {
		(*ppDst)->Release();
		*ppDst = NULL;
		return FALSE;
	}
	const unsigned nSP = pSrc->GetPitch();
	const unsigned nDP = (*ppDst)->GetPitch();
	const DWORD uRgb = uArgb & 0x00FFFFFFu;
	for (int y = 0; y < h; ++y) {
		const DWORD* pRowS = (const DWORD*)(pS + (size_t)y * nSP);
		DWORD* pRowD = (DWORD*)(pD + (size_t)y * nDP);
		for (int x = 0; x < w; ++x) {
			const DWORD uA = (pRowS[x] >> 24) & 0xFFu;
			pRowD[x] = (uA == 0) ? 0u : ((uA << 24) | uRgb);
		}
	}
	return TRUE;
}

void CAmdEdt_TitleBtn::SetThemeTintedBmps(IPDF_DIBitmap* pBmp, IPDF_DIBitmap* pSelBmp)
{
	if (m_pTintOwnN) { m_pTintOwnN->Release(); m_pTintOwnN = NULL; }
	if (m_pTintOwnS) { m_pTintOwnS->Release(); m_pTintOwnS = NULL; }
	m_pTintSrcN = pBmp;
	m_pTintSrcS = (pSelBmp != NULL) ? pSelBmp : pBmp;
	m_uTintClrN = 0;
	m_uTintClrS = 0;
	m_bThemeTint = (pBmp != NULL) && _IsMonochromeIcon(pBmp)
	               && (m_pTintSrcS == pBmp || _IsMonochromeIcon(m_pTintSrcS));
	if (!m_bThemeTint) {
		
		SetBmps(pBmp, NULL, m_pTintSrcS);
		return;
	}
	SyncThemeTint(TRUE);
}

void CAmdEdt_TitleBtn::SyncThemeTint(BOOL bForce)
{
	if (!m_bThemeTint || m_pTintSrcN == NULL) {
		return;
	}
	CSkinMgr* pSkin = CSkinMgr::Get();
	
	const DWORD uClrN = (pSkin != NULL)
	    ? (DWORD)pSkin->m_clrMainToolbarBtnText.GetValue() : 0xFF5B5B5B;
	
	const DWORD uClrS = (pSkin != NULL)
	    ? (DWORD)pSkin->m_clrMainToolbarBtnTextChecked.GetValue() : 0xFFFFFFFF;
	if (!bForce && uClrN == m_uTintClrN && uClrS == m_uTintClrS) {
		return;   
	}
	if (!_RefreshTintCopy(m_pTintSrcN, &m_pTintOwnN, uClrN)
	    || !_RefreshTintCopy(m_pTintSrcS, &m_pTintOwnS, uClrS)) {
		
		if (m_pTintOwnN) { m_pTintOwnN->Release(); m_pTintOwnN = NULL; }
		if (m_pTintOwnS) { m_pTintOwnS->Release(); m_pTintOwnS = NULL; }
		m_bThemeTint = FALSE;
		SetBmps(m_pTintSrcN, NULL, m_pTintSrcS);
		return;
	}
	m_uTintClrN = uClrN;
	m_uTintClrS = uClrS;
	SetBmps(m_pTintOwnN, NULL, m_pTintOwnS);
}

void CAmdEdt_TitleBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC) {

	if (m_bSep) {
		Gdiplus::Pen pen(Color(125, 198, 198, 198));
		int left = m_rect.left + (m_rect.Width()) / 2;
		pen.SetStartCap(Gdiplus::LineCapRound); 
		pen.SetEndCap(Gdiplus::LineCapRound);   
		graphics.DrawLine(&pen, left, m_rect.top, left, m_rect.bottom);
		return;
	}
	
	if (!m_bVisible) {
		return;
	}
	
	if (m_bThemeTint) {
		SyncThemeTint();
	}

	
	IPDF_DIBitmap* pBmp = NULL;
	Color clrBg = m_clrBg;
	if (m_bCheck) {
		pBmp = m_pSelBmp;
	}
	else if (m_bDisabled) {
		pBmp = m_pColdBmp;
	}
	else if (m_bHovering) {
		pBmp = m_pHilightBmp;
		clrBg = m_clrHoveringBg;
	}
	else {
		pBmp = m_pBmp;
	}
	if (pBmp == NULL) {
		pBmp = m_pBmp;
	}
	
	int nPressedX = 0;
	int nPressedY = 0;
	if (m_bPressed) {
		nPressedX = 2;
		nPressedY = 2;
	}
	
	int xOffset = 0;
	int nImgeAndTextSpace = 0;
	int x = m_rect.left + nPressedX;
	if (m_csText.IsEmpty()) {
		if (m_bShowDropArrow) {
			IPDF_DIBitmap* pDropBmp = CSkinMgr::Get()->GetDropArrowBmp();
			if (pDropBmp) {
				int nBmpWidth = pDropBmp->GetWidth();
				int nBmpHeight = pDropBmp->GetHeight();
				int width = m_rect.Width() - nBmpWidth;
				if (pBmp) {
					x = m_rect.left + (width - pBmp->GetWidth()) / 2;
				}

			}
		}else if (pBmp) {
			x += (m_rect.Width() - pBmp->GetWidth()) / 2;
		}
	}
	CRect rcBtn = m_rect;
	rcBtn.OffsetRect(nPressedX, nPressedY);
	
	
	
	
	
	
	if (!m_bSkipBaseBg) {
		if (IsSplitHover()) {
			Gdiplus::GraphicsState nState = graphics.Save();
			CRect rcClip = GetHoverZoneRect();
			rcClip.OffsetRect(nPressedX, nPressedY);
			graphics.SetClip(Gdiplus::Rect(rcClip.left, rcClip.top,
				rcClip.Width(), rcClip.Height()));
			CSkinMgr::DrawRoundRect(graphics, rcBtn, 6, 1, clrBg, TRUE, clrBg);
			graphics.Restore(nState);
		}
		else {
			CSkinMgr::DrawRoundRect(graphics, rcBtn, 6, 1, clrBg, TRUE, clrBg);
		}
	}

	int xDrop = x;
	if (pBmp) {
		
		
		int nBmpWidth = pBmp->GetWidth();
		int nBmpHeight = pBmp->GetHeight();
		int y = m_rect.top + (m_rect.Height() - nBmpHeight) / 2 + nPressedY;
		pWinDC->SetDIBits(pBmp, x, y);
		

		nImgeAndTextSpace = m_nIconTextSpace;
		xOffset = nBmpWidth + nImgeAndTextSpace;

		
		xDrop = x + nBmpWidth + nImgeAndTextSpace;
		
	}
	
	
	
	
	if (!m_csText.IsEmpty() && m_bShowTitle){
		

		
		
	
		int TitleW = 0;
		int TitleH = 0;
		GetTextSize(TitleW, TitleH);

		
		RectF rcText;
		rcText.X = x + xOffset;
		if (!pBmp) {
			
			rcText.X = m_rect.left + (m_rect.Width() - TitleW) / 2 + nPressedX;
		}
		rcText.Y = m_rect.top + nPressedY;
		rcText.Width = TitleW;
		rcText.Height = m_rect.Height();
		
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		Gdiplus::Color clr = pSkinMgr->m_clrText36;
		if (m_bHovering) {
			clr = m_clrHoverText;
		}
		if (m_bCheck) {
			clr = m_clrSelText;
		}
		
	
		CSkinMgr::DrawText(graphics, m_csText, rcText, TRUE, FALSE, TRUE,
			clr, pSkinMgr->m_csFontMain,
			m_fFontSize, m_eFontStyle);

		CRect rcDraw(rcText.X, rcText.Y, rcText.X + rcText.Width, rcText.Y + rcText.Height);

		x = rcDraw.right;
		xDrop = x;
	}
	if (m_bShowDropArrow) {
		
		
		
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		Gdiplus::Color clrArrow = pSkinMgr->m_clrText129;
		if (m_bCheck) {
			if (m_bSplitBtn) {
				
				
				clrArrow = (m_bHovering && m_bHoverDrop)
					? pSkinMgr->m_clrText61 : pSkinMgr->m_clrText129;
			}
			else {
				clrArrow = Gdiplus::Color(255, 255, 255, 255);
			}
		}
		else if (m_bDisabled) {
			clrArrow = pSkinMgr->m_clrMainToolbarBtnTextCold;
		}
		const int nDropW = GetDropAreaWidth();
		int cx = xDrop + nDropW / 2;
		






		if (m_nMarginH <= 0 && cx + 4 > m_rect.right - 4) {
			
			
			cx = m_rect.right - 8;
		}
		const int cy = m_rect.top + m_rect.Height() / 2 + nPressedY;
		CSkinMgr::DrawDropChevron(graphics, cx, cy, 8, 5, clrArrow, 1.5f);
	}
	

}


void CAmdEdt_TitleBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	if (lpszCaption){
		m_csText = lpszCaption;
	}
	if (lpszTip) {
		m_csTip = lpszTip;
	}
	m_pCmdTargetWnd = pTargetCmdWnd;
	m_pParent = pParent;
	m_rect = lpRect;
	m_nCmdID = nID;

	
}
void CAmdEdt_TitleBtn::CalcSize(int& width, int& height, BOOL bShowTitle)
{
	if (m_bSep) {
		width = 2;
		height = 24;
	}
	
	
	
	if (!m_bShowTitle) {
		bShowTitle = FALSE;
	}
	int ImgW = 0;
	int ImgH = 0;
	GetImgSize(ImgW, ImgH);
	if (!bShowTitle) {
		height = ImgH;
		height += 2;
		width = ImgW + 2;
		
		
		if (m_bShowDropArrow) {
			width += GetDropAreaWidth();
		}
		return;
	}
	int TitleW = 0;
	int TitleH = 0;
	GetTextSize(TitleW, TitleH);
	int nSpaceImgAndText = m_nIconTextSpace;
	if (TitleW == 0) {
		nSpaceImgAndText = 0;
	}
	height = ImgH < TitleH ? TitleH : ImgH;
	height += 2 * m_nMarginV;
	
	
	width = ImgW + (2 * m_nMarginH) + TitleW + (ImgW > 0 ? nSpaceImgAndText : 0);

	if (m_bShowDropArrow ) {
		width += GetDropAreaWidth();
	}
}
int CAmdEdt_TitleBtn::GetDropAreaWidth()
{
	if (m_nDropAreaWidth > 0) {
		return m_nDropAreaWidth;
	}




	
	
	IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetDropArrowBmp();
	return pBmp ? pBmp->GetWidth() : BTN_DROP_WIDTH;
}
void CAmdEdt_TitleBtn::EnableButton(BOOL bEnable)
{
	m_bDisabled = !bEnable;
	





	CRect rcInv = m_rect;
	rcInv.InflateRect(2, 2);
	m_pParent->InvalidateRect(rcInv);
}
void CAmdEdt_TitleBtn::SetCheck(BOOL bCheck)
{
	if (m_bIgnorCheck) {
		return;
	}
	if (m_bCheck == bCheck) {
		return;
	}
	m_bCheck = bCheck;
	CRect rcInv = m_rect;
	rcInv.InflateRect(4, 4);
	if (m_pParent) {
		m_pParent->InvalidateRect(rcInv);
	}
}
void CAmdEdt_TitleBtn::DoCommand() {
	if (!m_bDisabled)
	{
		m_bCheck = !m_bCheck;
		m_pParent->InvalidateRect(m_rect);
		
		m_pCmdTargetWnd->PostMessage(WM_COMMAND, m_nCmdID);
	}
}

void CAmdEdt_TitleBtn::DoUpdate()
{
	m_cmdUI.m_nID = m_nCmdID;
	
	CWnd* pTargetWnd = m_pCmdTargetWnd;
	if (!pTargetWnd) {
		pTargetWnd = AfxGetMainWnd();
	}
	if (pTargetWnd->GetSafeHwnd()) {
		m_cmdUI.DoUpdate(pTargetWnd, FALSE);
	}
	
}

void CAmdEdt_TitleBtn::ShowMenu(const CPoint& pt)
{
	if (m_MenuID > 0) {
		



















































































		CAmdEdt_Menu m(this->GetParentWnd(), m_MenuID);
		m.SetMinWidth(CSkinMgr::Get()->m_nContextMenuMinWidth / 2);
		m.SetSubItemMinWidth(CSkinMgr::Get()->m_nContextSubMenuMinWidth);
		m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
		
		











		
		CRect rcScreen = m_rect;
		CWnd* pWnd = NULL;
		if (m_bShowMenuInTitleBar) {
			CWnd* pMFrm = AfxGetMainWnd();
			pMFrm->ClientToScreen(rcScreen);
			pWnd = pMFrm;
			rcScreen.OffsetRect(0, -40);
		}
		else if (m_bShowMenuInMainFrame) {
			CWnd* pMFrm = AfxGetMainWnd();
			pMFrm->ClientToScreen(rcScreen);
			pWnd = pMFrm;
		}
		else {
			if (m_pParent) {
				m_pParent->ClientToScreen(rcScreen);
			}
			pWnd = m_pCmdTargetWnd;
		}
		int nDels = m_arrDelMenuItems.GetSize();
		for (int i = 0; i < nDels; i++) {
			
			m.DeleteMenu(m_arrDelMenuItems[i]);
		}
		UINT uCmd = m.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
			rcScreen.left, rcScreen.bottom, pWnd);
		if (uCmd > 0) {
			pWnd->SendMessage(WM_COMMAND, uCmd);
		}
	}
}
void CAmdEdt_TitleBtn::LButtonDown(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled){
		








		BOOL bInDrop = m_bSplitBtn && IsPtInDropArea(pt);
		m_bDropPressed = bInDrop;
		if (m_bSplitBtn && !bInDrop) {
			m_bPressed = TRUE;
			m_pParent->InvalidateRect(m_rect);
			return;
		}

		if (!m_pFuncShowMenu && m_MenuID <= 0) {
			m_bPressed = TRUE;
		}

		
		
		

		
		if (m_pFuncShowMenu) {
			m_bCheck = TRUE;
			
			CRect rcBtn = m_rect;
			m_pParent->ClientToScreen(&rcBtn);
			m_pParent->InvalidateRect(m_rect);
			CWnd* pShowWnd = m_pCmdTargetWnd;
			int left = rcBtn.left + rcBtn.Width() / 2;
			if (m_bShowMenuInTitleBar) {
				rcBtn.OffsetRect(0, -40);
				pShowWnd = AfxGetMainWnd();
			}
			else if (m_bShowMenuInMainFrame) {
				pShowWnd = m_pParent;
				if (m_nCmdID == IDM_FILE_OPEN) {
					left = rcBtn.left;
				}
			}
			m_pFuncShowMenu(pShowWnd, left, rcBtn.bottom+1);
			return;
		}
		else {
			ShowMenu(pt);
		}
		
		
		m_pParent->Invalidate();
	}
}
void CAmdEdt_TitleBtn::LButtonUp(const CPoint& pt) {
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled){
		









		if (m_bDropPressed) {
			m_bDropPressed = FALSE;
			m_bPressed = FALSE;
			return;
		}
		if (m_bPressed){
			m_bPressed = FALSE;
			m_pParent->Invalidate();
			if (m_MenuID > 0) {
				
			}
			else {
				if (!m_bPopOnly) {
					if (m_pCmdTargetWnd) {
						m_pCmdTargetWnd->SendMessage(WM_COMMAND, m_nCmdID);
					
					}
					else {
						CWnd* pMFrm = AfxGetMainWnd();
						pMFrm->SendMessage(WM_COMMAND, m_nCmdID);
					}
				}
				if (m_pWndPopBar) {
					int n = m_nPopupFlag & TOOLBTN_POPBAR_POP_LBTNUP;
					if (TOOLBTN_POPBAR_POP_LBTNUP == (m_nPopupFlag & TOOLBTN_POPBAR_POP_LBTNUP)) {
						
						CRect rcBtn = m_rect;
						this->m_pParent->ClientToScreen(rcBtn);
						CRect rcPane;
						m_pWndPopBar->GetWindowRect(&rcPane);
						int xOffset = (rcBtn.left + rcBtn.Width() / 2) - (rcPane.left + rcPane.Width() / 2);
						int yOffset = (rcBtn.bottom + 2) - rcPane.top;
						rcPane.OffsetRect(xOffset, yOffset);
						m_pWndPopBar->MoveWindow(&rcPane);
						m_pWndPopBar->ShowWindow(SW_SHOW);
						m_pWndPopBar->UpdateWindow();
					
					}
				}
			}
			
		}
	}
	
}
void CAmdEdt_TitleBtn::SetCmdTargetWnd(CWnd* pWnd) { 
	m_pCmdTargetWnd = pWnd; 
}
void CAmdEdt_TitleBtn::MouseHover()
{
	if (m_bDisabled)
		return;
	if (!m_bHovering) {
		m_bHovering = TRUE;
		CRect rcInv = m_rect;
		rcInv.InflateRect(18, 18);
		m_pParent->InvalidateRect(rcInv);
	}

	





	if (m_pWndPopBar && m_bCheck
		&& (TOOLBTN_POPBAR_POP_CHECKANDHOVER == (m_nPopupFlag & TOOLBTN_POPBAR_POP_CHECKANDHOVER))) {
		CRect rcBtn = m_rect;
		this->m_pParent->ClientToScreen(rcBtn);
		CRect rcPane;
		m_pWndPopBar->GetWindowRect(&rcPane);
		int xOffset = (rcBtn.left + rcBtn.Width() / 2) - (rcPane.left + rcPane.Width() / 2);
		int yOffset = (rcBtn.bottom + 2) - rcPane.top;
		if (xOffset != 0 || yOffset != 0) {
			rcPane.OffsetRect(xOffset, yOffset);
			m_pWndPopBar->MoveWindow(&rcPane);
		}
		if (!m_pWndPopBar->IsWindowVisible()) {
			m_pWndPopBar->ShowWindow(SW_SHOW);
			m_pWndPopBar->UpdateWindow();
		}
	}
}
void CAmdEdt_TitleBtn::MouseLeave()
{
	if (!m_bDisabled)
	{
		m_bPressed = FALSE;
		m_bHovering = FALSE;
		m_bHoverDrop = FALSE;
		CRect rcInv = m_rect;
		rcInv.InflateRect(18, 18);
		m_pParent->InvalidateRect(rcInv);
	}

	if (m_pWndPopBar) {
	
	}
}

void CAmdEdt_TitleBtn::GetImgSize(int& width, int& height)
{
	width = 0;
	height = 0;
	if (m_pBmp) {
		width = m_pBmp->GetWidth() ;
		height = m_pBmp->GetHeight();
	}
}
void CAmdEdt_TitleBtn::GetTextSize(int& width, int& height) {
	width = 0;
	height = 0;
	if (m_csText.IsEmpty()) {
		return;
	}
	
	CDC* pDC = m_pParent->GetDC();
	if (pDC) {
		










		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		Gdiplus::Graphics graphics(pDC->m_hDC);
		graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias); 
		Gdiplus::Font font(pSkinMgr->m_csFontMain, m_fFontSize, m_eFontStyle, Gdiplus::UnitPoint); 

		
		
		Gdiplus::RectF rcF;
		Gdiplus::PointF pt(0, 0);
		graphics.MeasureString(
			(WCHAR*)(LPCTSTR)m_csText,  
			m_csText.GetLength(),                        
			&font,                     
			pt,    
			&rcF                    
		);

		
		
		width = (int)ceil(rcF.Width);  
		height = (int)ceil(rcF.Height);
		
	
	
		m_pParent->ReleaseDC(pDC);
	}

}

CAmdEdt_ToolBtnGroup::CAmdEdt_ToolBtnGroup(CWnd* pParent, BOOL bVert)
{
	m_bVert = bVert;
	m_pParent = pParent;
	m_nBtnSpace = TITLBTN_SPACE_H;
	m_bVisible = TRUE;
	m_nBtnInnerMargin = TITLBTN_INNER_MARGIN;
	m_bShowTitle = TRUE;
	m_bFixedBtnSize = FALSE;
	m_bFixedWidth = FALSE;
	m_nFixedWidth = 0;
	
}
CAmdEdt_ToolBtnGroup::~CAmdEdt_ToolBtnGroup()
{
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn) {
			delete pBtn;
		}
	}
	m_arrBtns.RemoveAll();
	
}

void CAmdEdt_ToolBtnGroup::SetStartPos(const CPoint& point, BOOL bLayout)
{
	m_ptStart = point;
	if (bLayout) {
		LayoutBtns();
	}
}








void CAmdEdt_ToolBtnGroup::AddBtn(CAmdEdt_TitleBtn* pBtn, UINT nID)
{
	m_arrBtns.Add(pBtn);
}
void CAmdEdt_ToolBtnGroup::LayoutBtns()
{
	m_rect.SetRectEmpty();
	int left = m_ptStart.x;
	int top = m_ptStart.y;

	BOOL bCollage = FALSE;
	CRect rcLast;
	CRect rcBtn(0, 0, 0, 0);
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];

		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		if (!pBtn->IsVisible()) {
			continue;
		}

		if (pBtn->IsSep()) {
			int t = top;
			int nH = 24;
			
			
			
			
			
			
			
			
			
			
			
			if (!rcLast.IsRectEmpty()) {
				t += (rcLast.Height() - nH) / 2;
			}
			int bottom = t + nH;
			rcBtn = CRect(left, t, left+ m_nBtnInnerMargin, bottom);
			
			if (m_bVert) {
				top = bottom + m_nBtnSpace;
			}
			else {
				left = rcBtn.right + m_nBtnSpace;
			}
		}
		else {
			int width = 0;
			int height = 0;
			pBtn->CalcSize(width, height, m_bShowTitle);
			if (m_bFixedBtnSize) {
				if (width < m_szBtn.cx) {
					width = m_szBtn.cx;
				}
				if (height < m_szBtn.cy) {
					height = m_szBtn.cy;
				}
			}
			int right = left + width;
			int bottom = top + height;
			
			rcBtn = CRect(left, top, right, bottom);
			if (m_bVert) {
				top = bottom + m_nBtnSpace;
			}
			else {
				left = right + m_nBtnSpace;
			}
		}
		if (!rcLast.IsRectEmpty()) {
			if (rcBtn.Height() < rcLast.Height()
				&& !pBtn->IsSep()) {
				int dy = (rcLast.Height() - rcBtn.Height()) / 2;
				rcBtn.OffsetRect(0, dy);
			}
		}
	
		if (m_bFixedWidth) {
			if ((rcBtn.right > m_nFixedWidth) && !pBtn->IsSep()) {
				rcBtn.OffsetRect((m_ptStart.x - rcBtn.left), (rcBtn.Height() + m_nBtnSpace));
				left = rcBtn.right + m_nBtnSpace;
				top = rcBtn.top;

				bCollage = TRUE;
			}
		}
		
		
		pBtn->SetRect(rcBtn);

		rcLast = rcBtn;
		if (m_rect.IsRectEmpty()) {
			m_rect = rcBtn;
		}
		else {
			m_rect.UnionRect(m_rect, rcBtn);
		}
	}
	
	
	if (!m_bVert && !bCollage) {
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
			CRect rcBtn;
			pBtn->GetRect(rcBtn);
			int dy = (m_rect.top + m_rect.Height() / 2) - (rcBtn.top + rcBtn.Height() / 2);
			if (dy != 0) {
				rcBtn.OffsetRect(0, dy);
				pBtn->SetRect(rcBtn);
			}
			
		}
	}
}
CRect CAmdEdt_ToolBtnGroup::GetRect() {
	return m_rect;
}
void CAmdEdt_ToolBtnGroup::SetRect(CRect& rect, BOOL bVCenterBtns)
{

	m_rect = rect;
	
	if (bVCenterBtns) {
		int nBtns = m_arrBtns.GetSize();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				int yOffset = (m_rect.top + m_rect.Height() / 2) - (rcBtn.top + rcBtn.Height() / 2);
				rcBtn.OffsetRect(0, yOffset);
				pBtn->SetRect(rcBtn);
			}
		}
	}
	
}
BOOL CAmdEdt_ToolBtnGroup::IsPointInGroup(const CPoint& point) {
	return m_rect.PtInRect(point);
}
CAmdEdt_TitleBtn* CAmdEdt_ToolBtnGroup::GetBtn(const CPoint& point) {
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];

		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		if (pBtn && pBtn->IsVisible()) {
			CRect rcBtn;
			pBtn->GetRect(rcBtn);
			if (rcBtn.PtInRect(point)) {
				return pBtn;
			}
		}
	}

	
	return NULL;
}
int CAmdEdt_ToolBtnGroup::GetBtnCount()
{
	return m_arrBtns.GetSize();
}
CAmdEdt_TitleBtn* CAmdEdt_ToolBtnGroup::GetBtn(int index) 
{
	int n = -1;
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		++n;
		if (n == index) {
			return pBtn;
		}
	}

	return NULL;
}
CAmdEdt_TitleBtn* CAmdEdt_ToolBtnGroup::GetBtnByCmdID(int cmd)
{
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn && pBtn->GetCmdID() == cmd) {
			return pBtn;
		}
	}
	return NULL;
}

void CAmdEdt_ToolBtnGroup::DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	if (!m_bVisible) {
		return;
	}
	CRect rcClip;
	pDC->GetClipBox(rcClip);
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
	
	
	
	
		if (pBtn) {
			CRect rc;
			pBtn->GetRect(rc);
			
			if (!rcClip.IsRectEmpty() && !CRect().IntersectRect(&rc, rcClip)) {
				continue;
			}
			if (!pBtn->IsVisible()) {
				continue;
			}
			pBtn->DrawButton(graphics, pDC, pWinDC);
		}
	}

}

void CAmdEdt_ToolBtnGroup::Offset(int dx, int dy)
{
	m_ptStart.x += dx;
	m_ptStart.y += dy;

	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn) {
			CRect rc;
			pBtn->GetRect(rc);

			rc.OffsetRect(dx, dy);
			pBtn->SetRect(rc);
		}
		
	}
	m_rect.OffsetRect(dx, dy);
}
void CAmdEdt_ToolBtnGroup::DeflateBtns(int dx, int dy)
{
	m_ptStart.x += dx;
	m_ptStart.y += dy;

	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn) {
			CRect rc;
			pBtn->GetRect(rc);

			rc.DeflateRect(dx, dy);
			pBtn->SetRect(rc);
		}

	}
	m_rect.DeflateRect(dx, dy);
}








void CAmdEdt_ToolBtnGroup::SetVisible(BOOL bVisible) 
{ 
	m_bVisible = bVisible; 
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn) {
			pBtn->SetVisible(bVisible);
		}
	}
}















struct _AmdUiBtnName
{
	const char* pszName;
	UINT        nCmdID;
};

static const _AmdUiBtnName g_AmdUiBtnNames[] =
{
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	{ "ID_MBTN_VIEW_GROUP",                    ID_MBTN_VIEW_GROUP },
	{ "ID_MBTN_EDIT_GROUP",                    ID_MBTN_EDIT_GROUP },
	{ "ID_MBTN_ANNOT_GROUP",                   ID_MBTN_ANNOT_GROUP },
	{ "ID_MBTN_CONVERT_GROUP",                 ID_MBTN_CONVERT_GROUP },
	{ "ID_MBTN_PAGE_GROUP",                    ID_MBTN_PAGE_GROUP },
	{ "ID_MBTN_PROTECT_GROUP",                 ID_MBTN_PROTECT_GROUP },
	{ "ID_MBTN_TOOLS_GROUP",                   ID_MBTN_TOOLS_GROUP },

	
	{ "ID_MBTN_VIEW_SHOWMODE",                 ID_MBTN_VIEW_SHOWMODE },
	{ "ID_MBTN_VIEW_HAND",                     ID_MBTN_VIEW_HAND },
	{ "ID_MBTN_VIEW_ZOOMOUT",                  ID_MBTN_VIEW_ZOOMOUT },
	{ "ID_MBTN_VIEW_ZOOMIN",                   ID_MBTN_VIEW_ZOOMIN },
	
	
	{ "ID_MBTN_BASIC_PREVPAGE",                ID_MBTN_BASIC_PREVPAGE },
	{ "ID_MBTN_BASIC_NEXTPAGE",                ID_MBTN_BASIC_NEXTPAGE },
	{ "ID_MBTN_VIEW_ROTATE_LEFT",              ID_MBTN_VIEW_ROTATE_LEFT },
	{ "ID_MBTN_VIEW_ROTATE_RIGHTR",            ID_MBTN_VIEW_ROTATE_RIGHTR },
	{ "ID_MBTN_VIEW_CROSS_READING",            ID_MBTN_VIEW_CROSS_READING },

	
	{ "ID_MBTN_EDIT_EDITTEXT",                 ID_MBTN_EDIT_EDITTEXT },
	{ "ID_MBTN_EDIT_ADDTEXT",                  ID_MBTN_EDIT_ADDTEXT },
	{ "ID_MBTN_EDIT_ADDIMG",                   ID_MBTN_EDIT_ADDIMG },
	{ "ID_MBTN_EDIT_LINK",                     ID_MBTN_EDIT_LINK },
	
	
	
	
	
	
	{ "ID_MBTN_EDIT_WATERMARK",                ID_MBTN_EDIT_WATERMARK },
	{ "ID_MBTN_PAGES_BACKGROUND",              ID_MBTN_PAGES_BACKGROUND },
	{ "ID_MBTN_EDIT_HEADERFOOTER",             ID_MBTN_EDIT_HEADERFOOTER },
	{ "ID_MBTN_PAGES_BATSECODE",               ID_MBTN_PAGES_BATSECODE },
	{ "ID_MBTN_PAGES_CLIP",                    ID_MBTN_PAGES_CLIP },

	
	{ "ID_MBTN_PAGES_INSERT",                  ID_MBTN_PAGES_INSERT },
	{ "ID_MBTN_PAGES_BLANKPAGE",               ID_MBTN_PAGES_BLANKPAGE },
	{ "ID_MBTN_PAGES_EXTRACT",                 ID_MBTN_PAGES_EXTRACT },
	{ "ID_MBTN_PAGES_REPLACE",                 ID_MBTN_PAGES_REPLACE },
	{ "ID_MBTN_PAGES_SPLIT",                   ID_MBTN_PAGES_SPLIT },
	{ "ID_MBTN_PAEGS_ROTATELEFT",              ID_MBTN_PAEGS_ROTATELEFT },
	{ "ID_MBTN_PAGES_ROTATE",                  ID_MBTN_PAGES_ROTATE },
	{ "ID_MBTN_PAGES_DELETE",                  ID_MBTN_PAGES_DELETE },

	
	{ "ID_MBTN_ANNOT_HILIGHT",                 ID_MBTN_ANNOT_HILIGHT },
	{ "ID_MBTN_ANNOT_UNDERLINE",               ID_MBTN_ANNOT_UNDERLINE },
	{ "ID_MBTN_ANNOT_STRIKEOUT",               ID_MBTN_ANNOT_STRIKEOUT },
	{ "ID_MBTN_ANNOT_PENCIL",                  ID_MBTN_ANNOT_PENCIL },
	{ "ID_MBTN_ANNOT_RUBBER",                  ID_MBTN_ANNOT_RUBBER },
	{ "ID_MBTN_ANNOT_LINE",                    ID_MBTN_ANNOT_LINE },
	{ "ID_MBTN_ANNOT_RECT",                    ID_MBTN_ANNOT_RECT },
	{ "ID_MBTN_ANNOT_ECLLIPSE",                ID_MBTN_ANNOT_ECLLIPSE },
	{ "ID_MBTN_ANNOT_POLYLINE",                ID_MBTN_ANNOT_POLYLINE },
	{ "ID_MBTN_ANNOT_POLYGON",                 ID_MBTN_ANNOT_POLYGON },
	{ "ID_MBTN_ANNOT_NOTE",                    ID_MBTN_ANNOT_NOTE },
	{ "ID_MBTN_ANNOT_TYPEWRITER",               ID_MBTN_ANNOT_TYPEWRITER },
	{ "ID_MBTN_ANNOT_TEXTBOX",                  ID_MBTN_ANNOT_TEXTBOX },
	{ "ID_MBTN_ANNOT_CALLOUT",                  ID_MBTN_ANNOT_CALLOUT },
	{ "ID_MBTN_ANNOT_DISTANCE",                 ID_MBTN_ANNOT_DISTANCE },
	{ "ID_MBTN_ANNOT_PERIMETER",                ID_MBTN_ANNOT_PERIMETER },
	{ "ID_MBTN_ANNOT_AREA",                     ID_MBTN_ANNOT_AREA },
	{ "ID_MBTN_ANNOT_SOUND",                    ID_MBTN_ANNOT_SOUND },
	{ "ID_MBTN_ANNOT_MOVIE",                    ID_MBTN_ANNOT_MOVIE },

	






	{ "ID_MBTN_ANNOT_DRAW",                     ID_MBTN_ANNOT_DRAW },
	{ "ID_MBTN_ANNOT_FREETEXT_GRP",             ID_MBTN_ANNOT_FREETEXT_GRP },
	{ "ID_MBTN_ANNOT_MEASURE_GRP",              ID_MBTN_ANNOT_MEASURE_GRP },
	{ "ID_MBTN_ANNOT_MEDIA_GRP",                ID_MBTN_ANNOT_MEDIA_GRP },
	{ "ID_MBTN_ANNOT_STAMP",                    ID_MBTN_ANNOT_STAMP },

	
	{ "ID_MBTN_PROTECT_ADDPWD",                ID_MBTN_PROTECT_ADDPWD },
	{ "ID_MBTN_PROTECT_DOUBLELAYER",          ID_MBTN_PROTECT_DOUBLELAYER },
	
	{ "ID_MBTN_PROTECT_DIGITALSIGN",          ID_MBTN_PROTECT_DIGITALSIGN },
	{ "ID_MBTN_PROTECT_REMOVEPWD",             ID_MBTN_PROTECT_REMOVEPWD },
	{ "ID_MBTN_PROTECT_SING",                  ID_MBTN_PROTECT_SING },
	{ "ID_MBTN_PROTECT_REDACTION",             ID_MBTN_PROTECT_REDACTION },
	{ "ID_MBTN_PROTECT_REDACTIION",            ID_MBTN_PROTECT_REDACTION },

	
	
	
	
	{ "IDM_FILE_OPEN",                         IDM_FILE_OPEN },
	{ "ID_FILE_SAVE",                          ID_FILE_SAVE },
	{ "ID_FILE_PRINT",                         ID_FILE_PRINT },
	{ "ID_FILE_EMAIL",                         ID_FILE_EMAIL },
	{ "ID_EDIT_UNDO",                          ID_EDIT_UNDO },
	{ "ID_EDIT_REDO",                          ID_EDIT_REDO },

	
	{ "ID_TITLEBAR_MORESETTINGS",              ID_TITLEBAR_MORESETTINGS },

	
	{ "ID_NAVBTN_PAGES",                       ID_NAVBTN_PAGES },
	{ "ID_NAVBTN_CATALOG",                     ID_NAVBTN_CATALOG },
	{ "ID_NAVBTN_ANNOTS",                      ID_NAVBTN_ANNOTS },
	{ "ID_NAVBTN_ATTACHMENT",                  ID_NAVBTN_ATTACHMENT },
	{ "ID_NAVBTN_SEARCH",                      ID_NAVBTN_SEARCH },
	{ "ID_NAVBTN_LAYER",                       ID_NAVBTN_LAYER },

	
	
	
	
	
	{ "ID_MBTN_CONVERT_WORD",                  ID_MBTN_CONVERT_WORD },
	{ "ID_MBTN_CONVERT_PPT",                   ID_MBTN_CONVERT_PPT },
	{ "ID_MBTN_CONVERT_EXCEL",                 ID_MBTN_CONVERT_EXCEL },
	{ "ID_MBTN_CONVERT_IMAGE",                 ID_MBTN_CONVERT_IMAGE },
	{ "ID_MBTN_TOOL_OCR",                      ID_MBTN_TOOL_OCR },
	{ "ID_MBTN_TOOL_COMPRESS",                 ID_MBTN_TOOL_COMPRESS },
	{ "ID_MBTN_TOOL_COMBINPDF",                ID_MBTN_TOOL_COMBINPDF },
	
	
	{ "ID_MBTN_TOOL_COMPARE",                  ID_MBTN_TOOL_COMPARE },
	{ "ID_MBTN_VIEW_TRANSDOC",                 ID_MBTN_VIEW_TRANSDOC },
	{ "ID_MBTN_VIEW_AI_ASSISTANT",             ID_MBTN_VIEW_AI_ASSISTANT },

	
	
	
	
	
	
	
	
	
	
	
	
	{ "ID_FILE_OPEN",                          ID_FILE_OPEN },
	{ "ID_HOMEPAGE_EDITPDF",                   ID_HOMEPAGE_EDITPDF },
	{ "ID_HOMEPAGE_CREATEPDF",                 ID_HOMEPAGE_CREATEPDF },
	{ "ID_HOMEPAGE_TOWORD",                    ID_HOMEPAGE_TOWORD },
	{ "ID_HOMEPAGE_COMBINPDF",                 ID_HOMEPAGE_COMBINPDF },
	{ "ID_HOMEPAGE_SPLITPDF",                  ID_HOMEPAGE_SPLITPDF },
	{ "ID_HOMEPAGE_COMPRESS",                  ID_HOMEPAGE_COMPRESS },
};

static BOOL _AmdUiCmdIDFromName(const CString& csName, UINT& nCmdID)
{
	
	
	CStringA strA(csName);
	LPCSTR pszName = (LPCSTR)strA;
	for (int i = 0; i < _countof(g_AmdUiBtnNames); i++) {
		if (strcmp(g_AmdUiBtnNames[i].pszName, pszName) == 0) {
			nCmdID = g_AmdUiBtnNames[i].nCmdID;
			return TRUE;
		}
	}

	
	
	
	
	
	
	
	
	
	
	
	{
		const int k = amdui::PluginTabSlotFromName(pszName);
		if (k >= 0) {
			nCmdID = amdui::PluginToolTabIdOf(k);
			return TRUE;
		}
	}

	return FALSE;
}













LPCSTR AmdUiNameFromCmdID(UINT nCmdID)
{
	if (nCmdID == 0) {
		return NULL;
	}
	for (int i = 0; i < _countof(g_AmdUiBtnNames); i++) {
		if (g_AmdUiBtnNames[i].nCmdID == nCmdID) {
			return g_AmdUiBtnNames[i].pszName;
		}
	}
	return NULL;
}

BOOL AmdUiCmdIDFromName(LPCSTR pszName, UINT& nCmdID)
{
	if (pszName == NULL || *pszName == '\0') {
		return FALSE;
	}
	
	
	
	return _AmdUiCmdIDFromName(CString(pszName), nCmdID);
}

void CAmdEdt_ToolBtnGroup::ApplyHidden(const CStringArray& arrNames,
                                       CStringArray* pArrUnknown)
{
	
	
	CUIntArray arrHiddenIDs;
	for (INT_PTR k = 0; k < arrNames.GetSize(); k++) {
		UINT nID = 0;
		if (_AmdUiCmdIDFromName(arrNames.GetAt(k), nID)) {
			arrHiddenIDs.Add(nID);
		}
		else if (pArrUnknown != NULL) {
			pArrUnknown->Add(arrNames.GetAt(k));
		}
	}

	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn == NULL) {
			continue;
		}

		
		
		BOOL bHide = FALSE;
		UINT nID = pBtn->GetCmdID();
		if (nID != 0) {
			for (INT_PTR k = 0; k < arrHiddenIDs.GetSize(); k++) {
				if (arrHiddenIDs.GetAt(k) == nID) {
					bHide = TRUE;
					break;
				}
			}
		}

		
		if (pBtn->IsSep()) {
			bHide = FALSE;
		}

		pBtn->SetVisible(!bHide);
	}

	
	CleanupSeparators();

	
	LayoutBtns();
}




































void CAmdEdt_ToolBtnGroup::CleanupSeparators()
{
	const int n = m_arrBtns.GetSize();

	
	for (int i = 0; i < n; i++) {
		CAmdEdt_TitleBtn* pSep = m_arrBtns[i];
		if (pSep == NULL || !pSep->IsSep() || !pSep->IsVisible()) {
			continue;
		}
		BOOL bBefore = FALSE;
		BOOL bAfter = FALSE;
		for (int j = 0; j < n && (!bBefore || !bAfter); j++) {
			CAmdEdt_TitleBtn* pOther = m_arrBtns[j];
			if (pOther == NULL || pOther->IsSep() || !pOther->IsVisible()) {
				continue;
			}
			if (j < i) {
				bBefore = TRUE;
			}
			else if (j > i) {
				bAfter = TRUE;
			}
		}
		if (!bBefore || !bAfter) {
			pSep->SetVisible(FALSE);
		}
	}

	
	BOOL bPrevKeptIsSep = FALSE;
	for (int i = 0; i < n; i++) {
		CAmdEdt_TitleBtn* pBtn2 = m_arrBtns[i];
		if (pBtn2 == NULL || !pBtn2->IsVisible()) {
			continue;
		}
		if (pBtn2->IsSep()) {
			if (bPrevKeptIsSep) {
				pBtn2->SetVisible(FALSE);
				continue;
			}
			bPrevKeptIsSep = TRUE;
		}
		else {
			bPrevKeptIsSep = FALSE;
		}
	}
}

void CAmdEdt_ToolBtnGroup::RemoveBtn(CAmdEdt_TitleBtn* pBtn)
{
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* p = m_arrBtns[i];
		if (p == pBtn) {
			m_arrBtns.RemoveAt(i);
			break;
		}
	}
}
void CAmdEdt_ToolBtnGroup::ShowTitle(BOOL bShow, BOOL bCalcLayout)
{
	m_bShowTitle = bShow;
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn) {
			pBtn->ShowTitle(m_bShowTitle);
		}
	}

	if (bCalcLayout) {
		LayoutBtns();
	}
}

void CAmdEdt_ToolBtnGroup::LockSubWnd()
{
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn) {
			pBtn->LockSubWnd();
		}
	}
}
void CAmdEdt_ToolBtnGroup::UnLockSubWnd()
{
	int nBtns = m_arrBtns.GetSize();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = m_arrBtns[i];
		if (pBtn) {
			pBtn->UnLockSubWnd();
		}
	}
}

