#include "pch.h"
#include "menu.h"
#include "../AmindPDF.h"
#include "../SkinMgr/SkinMgr.h"
#include "scrollbar.h"
#include "../Amd_Language.h"
#include "../FileMgr/FileDateMgr.h"

CAmdEdt_MenuItem::CAmdEdt_MenuItem() : CAmdEdt_DropItem()
{
	m_pBmp = NULL;
	m_bDelBmp = 0;
	m_pBmpSel = NULL;
	m_bDelBmpSel = 0;

	
	m_clrCheckBtn = CSkinMgr::Get()->m_clrMenuTextNormal;
	m_clrTextSel = CSkinMgr::Get()->m_clrMenuTextSelected;
}
CAmdEdt_MenuItem::~CAmdEdt_MenuItem()
{
	if (m_pBmp && m_bDelBmp) {
		m_pBmp->Release();
	}
	if (m_pBmpSel && m_bDelBmpSel) {
		m_pBmpSel->Release();
	}
}
void CAmdEdt_MenuItem::DrawItem(CDC* pDC, int nOffsetY)
{

	
	int nCheckBox = 16;
	int nSpace = 4;
	int nTSpace = 40;
	int nTrangle = 12;

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	

	CRect rcItem = m_rcItem;
	CRect rcBg = m_rcItem;
	rcItem.OffsetRect(0, nOffsetY);
	rcBg.OffsetRect(0, nOffsetY);
	if (m_bSep) {
		Gdiplus::Pen pen(pSkinMgr->m_clrMenuSep, 1);
		pen.SetStartCap(Gdiplus::LineCapRound); 
		pen.SetEndCap(Gdiplus::LineCapRound);   
		int y = rcItem.top + rcItem.Height() / 2;
		g.DrawLine(&pen, rcItem.left, y, rcItem.right, y);
		return;
	}


	Color clrBg = (m_bHovering) ? pSkinMgr->m_clrMenuBgHov : (m_bSelected ? pSkinMgr->m_clrMenuBgSelected : pSkinMgr->m_clrMenuBgNormal);
	CSkinMgr::DrawRoundRect(g, rcItem, 12, 1, clrBg, TRUE, clrBg);

	int left = rcItem.left + nSpace;
	
	if (m_bUseIcon) {
		IPDF_DIBitmap* pBmp = m_bChecked ? m_pBmpSel : m_pBmp;
		if (!pBmp) {
			pBmp = m_pBmp;
		}
		if (pBmp) {
			int t = rcItem.top + (rcItem.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, t);
			left += pBmp->GetWidth();
			left += nSpace;
		}
		else {
			left += pSkinMgr->GetMenuItemIconWidth();
			left += nSpace;
		}
	}
	
	CString csItem, csAcc;
	CString csText = m_csText;
	int nPos = csText.ReverseFind(L'\t');
	if (nPos == -1) {
		csItem = csText;
	}
	else {
		csItem = csText.Left(nPos);
		csItem.TrimRight(L'\t');
		csAcc = csText.Right(csText.GetLength() - nPos);
	}
	int w1 = 0, h1 = 0;
	CSkinMgr::MeasureText(g, csItem, pSkinMgr->m_csFontMain, pSkinMgr->m_fMenuItemFontSize, FontStyleRegular, w1, h1);
	int w2 = 0, h2 = 0;
	if (!csAcc.IsEmpty()) {
		CSkinMgr::MeasureText(g, csAcc, pSkinMgr->m_csFontMain, pSkinMgr->m_fMenuItemFontSize, FontStyleRegular, w2, h2);
		w2 += nSpace;
	}

	{
		RectF rcT;
		rcT.X = left; rcT.Y = rcItem.top;
		rcT.Width = rcItem.right - left; rcT.Height = rcItem.Height();
		Color clrT = (m_bHovering) ? pSkinMgr->m_clrMenuTextHilight : pSkinMgr->m_clrMenuTextNormal;
		if (m_bChecked) {
			clrT = m_clrTextSel;
		}
		if (!m_bEnable) {
			clrT = pSkinMgr->m_clrMenuTextDisabled;
			
		}
		CSkinMgr::DrawText(g, csItem, rcT, FALSE, FALSE, TRUE, clrT, pSkinMgr->m_csFontMain, pSkinMgr->m_fMenuItemFontSize, FontStyleRegular);
		left += w1;
		left += nSpace;
		if (!csAcc.IsEmpty()) {
			left += nTSpace;
		}
		
	}


	int right = rcItem.right;
	if (m_arrSubItems.GetSize() > 0) {

		
		int size = nTrangle;
		CRect rc = m_rcItem;
		rc.right -= nSpace;
		rc.left = rc.right - size;

		rc.top += (m_rcItem.Height() - size) / 2;
		rc.bottom = rc.top + size;
		{

			CRect rcT = rc;
			rcT.DeflateRect(2, 0);

			CRect rcInner = rcT;
			Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.top + rcInner.Height() / 2;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;


			Pen p2(pSkinMgr->m_clrMenuPopArrow, 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt2, pt3);
		}
		right = rc.left - nSpace;
	}
	else if (m_bChecked) {
		int x = right - nSpace - nCheckBox;

		int y = rcItem.top + (rcItem.Height() - nCheckBox) / 2;
		int w = nCheckBox;
		int h = nCheckBox;
		REAL x1 = x + w * 0.15f;
		REAL y1 = y + h * 0.45f;
		REAL x2 = x + w * 0.40f;
		REAL y2 = y + h * 0.70f;
		REAL x3 = x + w * 0.80f;
		REAL y3 = y + h * 0.20f;

		

		Gdiplus::Pen pen(m_clrCheckBtn, 2.f);
		g.DrawLine(&pen, x1, y1, x2, y2);
		g.DrawLine(&pen, x2, y2, x3, y3);
	}

	
	if (!csAcc.IsEmpty()) {
		RectF rcT;
		rcT.X = right - w2; rcT.Y = rcItem.top;
		rcT.Width = w2; rcT.Height = rcItem.Height();
		
			rcT.X -= nCheckBox - nSpace;
		
		Color clrT = (m_bHovering) ? pSkinMgr->m_clrMenuAccTextHilight : (m_bSelected ? pSkinMgr->m_clrMenuAccTextSelected : pSkinMgr->m_clrMenuAccTextNormal);

		if (!m_bEnable) {
			clrT = pSkinMgr->m_clrMenuTextDisabled;
		}
		CSkinMgr::DrawText(g, csAcc, rcT, FALSE, FALSE, TRUE, clrT, pSkinMgr->m_csFontMain, pSkinMgr->m_fMenuItemAccFontSize, FontStyleRegular);
	}

	pWinDC->Release();
}
void CAmdEdt_MenuItem::CalcSize(CDC* pDC, int& w, int& h)
{

	if (m_csText.IsEmpty()) {
		return;
	}
	int nCheckBox = 16;
	int nSpace = 4;
	int nTSpace = 40;
	int nTrangle = 12;

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CString csItem, csAcc;
	CString csText = m_csText;
	int nPos = csText.ReverseFind(L'\t');
	if (nPos == -1) {
		csItem = csText;
	}
	else {
		csItem = csText.Left(nPos);
		csItem.TrimRight(L'\t');
		csAcc = csText.Right(csText.GetLength() - nPos);
	}
	int w1 = 0, h1 = 0;
	CSkinMgr::MeasureText(g, csItem, pSkinMgr->m_csFontMain, pSkinMgr->m_fMenuItemFontSize, FontStyleRegular, w1, h1);
	int w2 = 0, h2 = 0;
	if (!csAcc.IsEmpty()) {
		CSkinMgr::MeasureText(g, csAcc, pSkinMgr->m_csFontMain, pSkinMgr->m_fMenuItemFontSize, FontStyleRegular, w2, h2);
		w2 += nTSpace;
	}
	
	
	w = nSpace;
	if (m_bUseIcon) {
		w += m_pBmp ? (m_pBmp->GetWidth() + nSpace) : (pSkinMgr->GetMenuItemIconWidth() + nSpace);
	}
	
	w += w1;
	w += w2;
	w += nCheckBox + nSpace;
	if (m_arrSubItems.GetSize() > 0) {
		w += nSpace;
		w += nTrangle;
	}
	h = h1;
	if (m_pBmp) {
		h = max(h1, m_pBmp->GetHeight());
	}
}

CAmdEdt_DropItem* CAmdEdt_MenuItem::AddSubItems(const CString& csSub, UINT uID)
{
	CAmdEdt_MenuItem* pItem = new CAmdEdt_MenuItem;
	pItem->SetText(csSub);
	pItem->SetCmdID(uID);
	pItem->SetItemFont(m_pFontItem);
	pItem->SetColors(RGB(255, 255, 255), RGB(224, 224, 224));

	m_arrSubItems.Add(pItem);
	return pItem;
}
CAmdEdt_Menu::CAmdEdt_Menu(CWnd* pParent, UINT uMenuID) : CAmdEdt_DropWnd(pParent)
{
	m_uMenuID = uMenuID;
	m_nFlags = 0;
	m_nSubItemMinWidth = 100;
	m_nMaxHeight = 0;
	m_pVScrollBar = NULL;
	m_bScrollBarPressed = FALSE;
	m_bNotModal = FALSE;
	LoadMenu();
}
CAmdEdt_Menu::~CAmdEdt_Menu()
{
	if (m_pVScrollBar) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}

}
static CAmdEdt_DropItem* _FindItemByID(const CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& ls, UINT uID) {
	int nItems = ls.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = ls[i];
		if (pItem) {
			if (pItem->GetCmdID() == uID) {
				return pItem;
			}
			if (pItem->CountSubItems() > 0) {
				CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> lsSub;
				pItem->GetSubItemArray(lsSub);
				CAmdEdt_DropItem* pSubItem = _FindItemByID(lsSub, uID);
				if (pSubItem && pSubItem->GetCmdID() == uID) {
					return pSubItem;
				}
			}
		}
	}
	return NULL;
}
void CAmdEdt_Menu::SetItemIcon(UINT uID, IPDF_DIBitmap* pIcon, BOOL bDelByItem)
{
	CAmdEdt_MenuItem* p = (CAmdEdt_MenuItem*)_FindItemByID(m_arrItems, uID);
	if (p) {
		p->SetIcon(pIcon, bDelByItem);
	}
}

void CAmdEdt_Menu::SetItemIconSel(UINT uID, IPDF_DIBitmap* pSelIcon, BOOL bDelByItem)
{
	CAmdEdt_MenuItem* p = (CAmdEdt_MenuItem*)_FindItemByID(m_arrItems, uID);
	if (p) {
		p->SetIconSel(pSelIcon, bDelByItem);
	}
}

static void  _SetItemCheckClrs(const CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& ls, Color clrCheckBtn, Color clrTextSel) {
	int nItems = ls.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_MenuItem* pItem = (CAmdEdt_MenuItem*)ls[i];
		if (pItem) {
			pItem->SetCheckClrs(clrCheckBtn, clrTextSel);
			
			if (pItem->CountSubItems() > 0) {
				CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> lsSub;
				pItem->GetSubItemArray(lsSub);
				_SetItemCheckClrs(lsSub, clrCheckBtn, clrTextSel);
			}
			
		}
	}
	return;
}
void CAmdEdt_Menu::SetCheckClrs(Color clrCheckBtn, Color clrTextSel)
{
	_SetItemCheckClrs(m_arrItems, clrCheckBtn, clrTextSel);
}
static void  _SetItemUseIcon(const CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& ls, BOOL bUse) {
	int nItems = ls.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = ls[i];
		if (pItem) {
			pItem->UseIcon(bUse);
			if (pItem->CountSubItems() > 0) {
				CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> lsSub;
				pItem->GetSubItemArray(lsSub);
				_SetItemUseIcon(lsSub, bUse);
				
			}
		}
	}
	return;
}
void CAmdEdt_Menu::UseIcon(BOOL bUseIcon)
{
	_SetItemUseIcon(m_arrItems, bUseIcon);
}

void CAmdEdt_Menu::AddReleaseCaptureWnd(CWnd* pWnd) {
	m_lsToReleaseWnd.Add(pWnd);
}
CWnd* CAmdEdt_Menu::GetToReleaseCaptureWnd(CPoint point)
{
	CPoint pt = point;
	ClientToScreen(&pt);
	CPoint ptWnd = pt;
	int n = m_lsToReleaseWnd.GetSize();
	for (int i = 0; i < n; i++) {
		CWnd* p = m_lsToReleaseWnd[i];
		if (p) {
			CRect rc;
			p->GetWindowRect(&rc);
			if (rc.PtInRect(ptWnd)) {
				return p;
			}
		}
		
	}
	return NULL;
}
BOOL CAmdEdt_Menu::DoMsgToReleaseCaptureWnd(UINT msg, UINT nFlags, CPoint point)
{
	CWnd* pWnd = GetToReleaseCaptureWnd(point);
	if (!pWnd) {
		return FALSE;
	}
	
	BOOL bCapture = FALSE;
	if (this->GetCapture() == this) {
		ReleaseCapture();
		bCapture = TRUE;
	}
	CPoint pt = point;
	ClientToScreen(&pt);
	pWnd->ScreenToClient(&pt);
	WPARAM wParam = nFlags;  
	LPARAM lParam = MAKELPARAM(pt.x, pt.y);  
	pWnd->SendMessage(msg, wParam, lParam);
	if (bCapture && msg == WM_MOUSEMOVE) {
		SetCapture();
	}
	return TRUE;
}
BOOL CAmdEdt_Menu::TrackPopupMenu(UINT nFlags, int x, int y,
	CWnd* pWnd, LPCRECT lpRect) {

	m_nFlags = nFlags;
	m_ptShow.x = x;
	m_ptShow.y = y;
	this->m_pParentWnd = pWnd;
	if (IDOK == DoModal()) {
		CAmdEdt_DropItem* p = GeSelItem();
		if (p) {
			return p->GetCmdID();
		}
		else {
			return GetSelID();
		}
	}
	return 0;
}
BOOL CAmdEdt_Menu::ShowPopupMenu(UINT nFlags, int x, int y,
	CWnd* pWnd, LPCRECT lpRect)
{
	m_bNotModal = TRUE;
	if (!this->Create(IDD_DROPWND_BASE, NULL)) {
		return 0;
	}
	this->ShowWindow(SW_SHOW);
	return TRUE;
}
static CAmdEdt_DropItem* _GetMenuItem(CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& arr, UINT nIDItem)
{
	int n = arr.GetSize();
	for (int i = 0; i < n; i++) {
		CAmdEdt_DropItem* pItem = arr.GetAt(i);
		if (pItem) {
			if (pItem->GetCmdID() == nIDItem) {
				return pItem;
			}
			if (pItem->CountSubItems()) {
				CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> ls;
				pItem->GetSubItemArray(ls);
				CAmdEdt_DropItem* pSubItem = _GetMenuItem(ls, nIDItem);
				if (pSubItem) {
					return pSubItem;
				}
			}
		}
	}
	return NULL;
}
UINT CAmdEdt_Menu::EnableMenuItem(UINT nIDEnableItem, UINT nEnable)
{
	CAmdEdt_MenuItem* p = (CAmdEdt_MenuItem*)_GetMenuItem(m_arrItems, nIDEnableItem);
	if (p) {
		if (nEnable & MF_GRAYED || nEnable & MF_DISABLED) {
			p->SetEnabled(FALSE);
		}
		else if (nEnable&MF_ENABLED) {
			p->SetEnabled(TRUE);
		}
		else if (nEnable&MF_CHECKED) {
			p->SetChecked(TRUE);
		}
		return p->GetCmdID();
	}
	return 0;
}
static BOOL _DelMenuItem(CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*>& arr, UINT uID) {
	int n = arr.GetSize();
	for (int i = 0; i < n; i++) {
		CAmdEdt_DropItem* pItem = arr.GetAt(i);
		if (pItem) {
			if (pItem->GetCmdID() == uID) {
				delete pItem;
				arr.RemoveAt(i);
				return TRUE;
			}
			if (pItem->CountSubItems()) {
				CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> ls;
				pItem->GetSubItemArray(ls);
				if (_DelMenuItem(ls, uID)) {
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
CAmdEdt_DropItem* CAmdEdt_Menu::FindTopLevelParentOfSubID(UINT uID)
{
	for (int i = 0; i < m_arrItems.GetSize(); i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (!pItem || pItem->CountSubItems() == 0) continue;
		CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> lsSub;
		pItem->GetSubItemArray(lsSub);
		for (int j = 0; j < lsSub.GetSize(); j++) {
			if (lsSub[j] && lsSub[j]->GetCmdID() == uID) return pItem;
		}
		for (int j = 0; j < lsSub.GetSize(); j++) {
			CAmdEdt_DropItem* pSub = lsSub[j];
			if (!pSub || pSub->CountSubItems() == 0) continue;
			CTypedPtrArray<CPtrArray, CAmdEdt_DropItem*> ls2;
			pSub->GetSubItemArray(ls2);
			for (int k = 0; k < ls2.GetSize(); k++) {
				if (ls2[k] && ls2[k]->GetCmdID() == uID) return pSub;
			}
		}
	}
	return NULL;
}
void CAmdEdt_Menu::DeleteMenu(UINT uID)
{
	_DelMenuItem(m_arrItems, uID);
}
void CAmdEdt_Menu::AppendMenuItem(const CString& csTitle, UINT uItemID)
{
	CAmdEdt_MenuItem* pItem = (CAmdEdt_MenuItem*)AddItem(csTitle);
	pItem->SetCmdID(uItemID);
}
void CAmdEdt_Menu::LoadFromMenu(CMenu* pMenu, CAmdEdt_MenuItem* pItem)
{
	if (pMenu) {
		int nItemCount = pMenu->GetMenuItemCount();
		
		for (int i = 0; i < nItemCount; i++)
		{
			MENUITEMINFO mii = { 0 };
			mii.cbSize = sizeof(MENUITEMINFO);
			mii.fMask = MIIM_TYPE | MIIM_SUBMENU | MIIM_ID | MIIM_DATA;  

			
			if (!pMenu->GetMenuItemInfo(i, &mii, TRUE))  
			{
				continue;
			}

			
			if (mii.fType & MFT_SEPARATOR)
			{
				if (NULL == pItem) {
					CAmdEdt_MenuItem* p = (CAmdEdt_MenuItem*)this->AddItem(L"");
					p->SetSep(TRUE);
				}
				else {
					CAmdEdt_MenuItem* pSubItem = (CAmdEdt_MenuItem*)pItem->AddSubItems(L"", 0);
					pSubItem->SetSep(TRUE);
				}
				
			}
			else
			{
				
				TCHAR szText[256] = { 0 };
				mii.dwTypeData = szText;
				mii.cch = 255;
				pMenu->GetMenuItemInfo(i, &mii, TRUE);


				
				if (mii.hSubMenu != nullptr)
				{
					CMenu* pSubMenu = CMenu::FromHandle(mii.hSubMenu);
					CAmdEdt_MenuItem* pSubItem = NULL;
					if (NULL == pItem) {
						pSubItem = (CAmdEdt_MenuItem*)this->AddItem(szText);
						
					}
					else {
						pSubItem = (CAmdEdt_MenuItem*)pItem->AddSubItems(szText, mii.wID);
					}
					LoadFromMenu(pSubMenu, pSubItem);
				}
				else {

					CAmdEdt_MenuItem* p = NULL;
					if (NULL == pItem) {
						p = (CAmdEdt_MenuItem*)this->AddItem(szText);
					}
					else {
						p = (CAmdEdt_MenuItem*)pItem->AddSubItems(szText, mii.wID);
					}
					p->SetCmdID(mii.wID);
					
				}
			}
		}
	}
}
void CAmdEdt_Menu::LoadMenu()
{
	if (0 == m_uMenuID) {
		return;
	}
	CMenu menu;
	menu.LoadMenu(m_uMenuID);
	
	CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF",
		menu.GetSafeHmenu(), MAKEINTRESOURCE(m_uMenuID));

	CMenu* pChildMenu = menu.GetSubMenu(0);
	if (m_uMenuID == IDR_MENU_FILE) {
				
		CAmdEdt_RecntFileListMgr mgr;
		int nFiles = mgr.CountRecord();
		if (0 == nFiles) {
			pChildMenu->EnableMenuItem(ID_FILE_RECENTLIST, MF_DISABLED);
		}
		CMenu* pSubMenu = pChildMenu->GetSubMenu(1);
		if (pSubMenu) {
			
			int nExistItems = pSubMenu->GetMenuItemCount();
			if (nExistItems > nFiles) {
				for (int i = 0; i < (nExistItems - nFiles); i++) {
					pSubMenu->DeleteMenu(nExistItems - 1 - i, MF_BYPOSITION);
				}
			}
			UINT uIDs[] = { ID_OPENRECENT_RECENTFILE1,ID_OPENRECENT_RECENTFILE2,ID_OPENRECENT_RECENTFILE3,
			ID_OPENRECENT_RECENTFILE4,ID_OPENRECENT_RECENTFILE5, ID_OPENRECENT_RECENTFILE6,
			ID_OPENRECENT_RECENTFILE7,ID_OPENRECENT_RECENTFILE8, ID_OPENRECENT_RECENTFILE9,
			ID_OPENRECENT_RECENTFILE10 };
			int nIDs = sizeof(uIDs) / sizeof(UINT);

			int nMin = min(nFiles, nIDs);
			int iModified = -1;
			for (int i = 0; i < nMin; i++) {
				CString csFile; BOOL bStick;
				mgr.GetRecord(i, csFile, bStick);
				CString csItem;
				csItem.Format(L"%d  ", i + 1);
				CString csTitle;
				int nPos = csFile.ReverseFind(L'\\');
				int nPos2 = csFile.ReverseFind(L'.');
				if (nPos > 0 && nPos2 > nPos) {
					csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
				}
				csItem += csFile;
				if (++iModified < nExistItems) {
					pSubMenu->ModifyMenu(i, MF_BYPOSITION, uIDs[i], csItem);
				}
				else {
					pSubMenu->AppendMenu(MF_STRING, uIDs[i], csItem);
				}

			}
		}
	}




	LoadFromMenu(pChildMenu, NULL);
}
CAmdEdt_DropItem* CAmdEdt_Menu::AddItem(const CString& csItem)
{
	CAmdEdt_MenuItem* pItem = new CAmdEdt_MenuItem;
	pItem->SetText(csItem);
	pItem->SetItemFont(&m_fontItem);
	pItem->SetColors(RGB(255, 255, 255), RGB(224, 224, 224));
	m_arrItems.Add(pItem);
	return pItem;
}

void CAmdEdt_Menu::RemoveAllTopItems()
{
	
	DestroySubDropWnd();
	if (m_pVScrollBar != NULL) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}
	m_bScrollBarPressed = FALSE;

	const int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; ++i) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem != NULL && pItem->GetDelFlag()) {
			delete pItem;
		}
	}
	m_arrItems.RemoveAll();
	m_nOffsetY = 0;
}

CAmdEdt_DropItem* CAmdEdt_Menu::InsertItem(int nIndex, const CString& csItem)
{
	
	CAmdEdt_MenuItem* pItem = new CAmdEdt_MenuItem;
	pItem->SetText(csItem);
	pItem->SetItemFont(&m_fontItem);
	pItem->SetColors(RGB(255, 255, 255), RGB(224, 224, 224));

	const int nCount = m_arrItems.GetSize();
	if (nIndex < 0) nIndex = 0;
	if (nIndex > nCount) nIndex = nCount;
	m_arrItems.InsertAt(nIndex, pItem);
	return pItem;
}

BEGIN_MESSAGE_MAP(CAmdEdt_Menu, CAmdEdt_DropWnd)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_VSCROLL()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

void CAmdEdt_Menu::OnCancelMode()
{
	if (m_pSubItemWnd) {
		return;
	}
	CAmdEdt_DropWnd::OnCancel();

}
void CAmdEdt_Menu::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);
	
	if (nState == WA_INACTIVE) {
		if (m_pSubItemWnd) {
			return;
		}
		if (m_pParentDropWnd) {
			m_pParentDropWnd->SetSubPopWndEmpty();
			m_pParentDropWnd->DestroyWindow();
		}
		CAmdEdt_DropWnd::OnCancel();

	}
}

BOOL CAmdEdt_Menu::DestroyWindow()
{
	return CAmdEdt_DropWnd::DestroyWindow();
}
static int _GetTaskbarHeight()
{
	
	APPBARDATA abd = { 0 };
	abd.cbSize = sizeof(APPBARDATA);  

	
	SHAppBarMessage(ABM_GETTASKBARPOS, &abd);

	
	int nTaskbarHeight = 0;
	if (abd.rc.bottom > abd.rc.top)
	{
		
		nTaskbarHeight = abd.rc.bottom - abd.rc.top;
	}
	else if (abd.rc.right > abd.rc.left)
	{
		
		nTaskbarHeight = abd.rc.right - abd.rc.left;
	}

	return nTaskbarHeight;
}



static int _GetPopupMaxHeight(int nItemHeight)
{
	RECT rcWork = { 0 };
	if (!::SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0)) {
		rcWork.right = ::GetSystemMetrics(SM_CXSCREEN);
		rcWork.bottom = ::GetSystemMetrics(SM_CYSCREEN);
	}
	int nH = rcWork.bottom - rcWork.top;
	int nMargin = CSkinMgr::ScaleWidth(80);	
	if (nH > nMargin * 2) {
		nH -= nMargin;
	}
	if (nItemHeight > 0) {
		int nCap = nItemHeight * 20 + 12;
		if (nCap < nH) {
			nH = nCap;
		}
	}
	return nH;
}
BOOL CAmdEdt_Menu::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();
	m_clrBg = CSkinMgr::Get()->m_clrDlgBg;
	LayoutItems(FALSE);
	
	CRect rcWin;
	GetWindowRect(&rcWin);
	int nClientW = rcWin.Width() - 12;
	if (nClientW != m_nMinWidth) {
		rcWin.right = rcWin.left + m_nMinWidth + 12;
		nClientW = m_nMinWidth - 12;
	}

	int nClientH = rcWin.Height() - 12;
	
	if (m_nMaxItemWidth > nClientW) {
		rcWin.right += (m_nMaxItemWidth - nClientW);
	}
	if (m_rcItems.Height() > nClientH) {
		rcWin.bottom += m_rcItems.Height() - nClientH;
	}
	else if (m_rcItems.Height() < nClientH) {
		rcWin.bottom = rcWin.top + m_rcItems.Height() + 8;
	}
	int dx = m_ptShow.x - rcWin.left;
	int dy = m_ptShow.y - rcWin.top;
	int x = m_ptShow.x;
	int y = m_ptShow.y;
	
	
	
	if (m_nFlags & TPM_LEFTALIGN) {
		dx = x - rcWin.left;
	}
	else if (m_nFlags & TPM_CENTERALIGN) {
		dx = x - (rcWin.left + rcWin.Width() / 2);
	}
	else if (m_nFlags & TPM_RIGHTALIGN) {
		dx = x - rcWin.right;
	}
	else if (m_nFlags & TPM_TOPALIGN) {
		dy = y - rcWin.top;
	}
	else if (m_nFlags & TPM_BOTTOMALIGN) {
		dy = y - rcWin.bottom;
	}
	rcWin.OffsetRect(dx, dy);

	
	
	
	if (m_nMaxHeight > 0 && rcWin.Height() > m_nMaxHeight) {
		rcWin.bottom = rcWin.top + m_nMaxHeight;
	}

	
	int nTaskBarHeight = _GetTaskbarHeight();
	CRect rcDesk;
	GetDesktopWindow()->GetWindowRect(&rcDesk);
	if (rcWin.Height() > rcDesk.Height()) {
		rcWin = rcDesk;
		rcWin.bottom -= nTaskBarHeight;
	}
	else {
		if (rcWin.bottom > rcDesk.bottom) {
			dy = rcDesk.bottom - rcWin.bottom - nTaskBarHeight*2;
			rcWin.OffsetRect(0, dy);
		}
	}
	
	if (rcWin.top < rcDesk.top) {
		rcWin.OffsetRect(0, rcDesk.top - rcWin.top + 4);
	}
	if (rcWin.right > rcDesk.right) {
		if (m_pParentDropWnd) {
			CRect rcParent;
			m_pParentDropWnd->GetWindowRect(&rcParent);
			dx = rcParent.left - rcWin.right+8;
			rcWin.OffsetRect(dx, 0);
		}
		else {
			dx = rcDesk.right - rcWin.right - 4;
			rcWin.OffsetRect(dx, 0);
		}
		
	}
	else if (rcWin.left < rcDesk.left) {
		if (m_pParentDropWnd) {
			CRect rcParent;
			m_pParentDropWnd->GetWindowRect(&rcParent);
			dx = rcParent.right - rcWin.left-8;
			rcWin.OffsetRect(dx, 0);
		}
		else {
			dx = -rcWin.left + 4;
			rcWin.OffsetRect(dx, 0);
		}
		
	}

	MoveWindow(&rcWin);
	UpdateScrollBar();	

	LayoutItems(FALSE);
	if (!m_bNotModal) {
		SetCapture();
	}
	
	return TRUE;
}
static void _DrawShadow(IPDF_WindowsDevice* pWinDC, const CRect& rcClient, const CRect& rcRealClient) {
	int corn_clr[48] = { 207,211,215,218,221,224,
						208,212,216,219,222,225,
						209,213,217,220,223,226,
						211,215,219,222,225,228,
						212,216,220,223,226,229,
						214,218,222,225,228,231,
						216,220,224,227,229,232,
						221,225,229,232,235,238 };
	
	
	int c[6] = { 187,193,202,207,210,221 };

	int xStart = rcRealClient.left;
	int yStart = rcRealClient.top;
	int xEnd = rcRealClient.right;
	
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart - i, (float)xEnd, (float)yStart - i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart, (float)yStart + i, (float)xEnd, (float)yStart + i,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}
	
	xStart = rcClient.left;
	xEnd = rcRealClient.left;
	yStart = rcRealClient.top;
	int yEnd = rcRealClient.bottom;

	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xEnd - i, (float)yStart, (float)xEnd - i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}

	
	xStart = rcRealClient.right + 1;
	for (int i = 0; i < 6; i++) {
		pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart, (float)xStart + i, (float)yEnd,
			COLOR_ARGB_MAKE(45, c[i], c[i], c[i]), PDSDK_FILL_WINDING, 45);
	}


	
	xStart = rcClient.left;
	yStart = rcRealClient.top;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			int clr = corn_clr[i * 6 + 2 + (5 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right + 1;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i >= 4 && j >= 4)
				continue;
			int clr = corn_clr[i * 6 + 2 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart - j, (float)xStart + i, (float)yStart - j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}

	
	xStart = rcClient.left;
	yStart = rcRealClient.bottom;
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (i <= 1 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + (7 - j)];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
	
	xStart = rcRealClient.right + 1;

	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 8; j++) {
			if (i >= 4 && j >= 6)
				continue;
			int clr = corn_clr[i * 6 + j];
			pWinDC->DrawCosmeticLine((float)xStart + i, (float)yStart + j, (float)xStart + i, (float)yStart + j,
				COLOR_ARGB_MAKE(45, clr, clr, clr), PDSDK_FILL_WINDING, 45);
		}
	}
}
void CAmdEdt_Menu::OnPaint() {
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);



	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, m_clrBg);

	

	
	
	
	
	
	int nItems = CountItems();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_DropItem* pItem = m_arrItems[i];
		if (pItem) {
			pItem->DrawItem(&memDC, m_nOffsetY);
		}
	}


	
	if (m_pVScrollBar) {
		m_pVScrollBar->Draw(&memDC);
	}

	





	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CAmdEdt_Menu::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_CHAR)
	{
		if (pMsg->wParam == VK_UP || pMsg->wParam == VK_DOWN || pMsg->wParam == VK_LEFT || pMsg->wParam == VK_RIGHT) {
			int iCurHov = -1;
			CRect rcHov;
			CAmdEdt_MenuItem* pCur = NULL;
			int n = m_arrItems.GetSize();
			for (int i = 0; i < n; i++) {
				CAmdEdt_MenuItem* p = (CAmdEdt_MenuItem*)m_arrItems.GetAt(i);
				if (p) {
					if (p->IsHovering()) {
						pCur = p;
						iCurHov = i;
						rcHov = p->GetItemRect();
						rcHov.OffsetRect(0, m_nOffsetY);
						break;
					}
				}
			}

			if (pMsg->wParam == VK_UP) {
				if (iCurHov > 0) {
					--iCurHov;
					CAmdEdt_DropItem* p = m_arrItems.GetAt(iCurHov);
					if (p->IsSep()) {
						--iCurHov;
						if (iCurHov >= 0) {
							p = m_arrItems.GetAt(iCurHov);
						}
					}
					p->SetHovering(TRUE);
					if (pCur) {
						pCur->SetHovering(FALSE);
					}
					CRect rcN = p->GetItemRect();
					rcN.OffsetRect(0, m_nOffsetY);
					CRect rcInv;
					rcInv.UnionRect(rcHov, rcN);
					if (!rcInv.IsRectEmpty()) {
						rcInv.InflateRect(0, 2);
						InvalidateRect(&rcInv);
					}
				}
			}
			else if (pMsg->wParam == VK_DOWN) {
				if (iCurHov < n - 1) {
					++iCurHov;
					CAmdEdt_DropItem* p = m_arrItems.GetAt(iCurHov);
					if (p->IsSep()) {
						++iCurHov;
						if (iCurHov <= n-1) {
							p = m_arrItems.GetAt(iCurHov);
						}
					}
					p->SetHovering(TRUE);
					if (pCur) {
						pCur->SetHovering(FALSE);
					}
					CRect rcN = p->GetItemRect();
					rcN.OffsetRect(0, m_nOffsetY);
					CRect rcInv;
					rcInv.UnionRect(rcHov, rcN);
					if (!rcInv.IsRectEmpty()) {
						rcInv.InflateRect(0, 2);
						InvalidateRect(&rcInv);
					}
				}
			}
			else if (pMsg->wParam == VK_LEFT) {
				if (m_pParentDropWnd) {
					ReleaseCapture();
					m_pParentDropWnd->SetActiveWindow();
					m_pParentDropWnd->SetFocus();
					m_pParentDropWnd->SetCapture();
					this->EndDialog(IDCANCEL);
					
				}
			}
			else if (pMsg->wParam == VK_RIGHT) {
				if (pCur && pCur->CountSubItems()>0) {
					if (m_pSubItemWnd) {
						m_pSubItemWnd->DestroyWindow();
						delete m_pSubItemWnd;
					}
					m_pSubItemWnd = new CAmdEdt_Menu(this->GetParent(), 0);
					m_pSubItemWnd->SetMinWidth(m_nSubItemMinWidth);
					m_pSubItemWnd->SetItemHeight(m_nItemHeight);
					((CAmdEdt_Menu*)m_pSubItemWnd)->SetMaxVisibleHeight(_GetPopupMaxHeight(m_nItemHeight));
					int nSubs = pCur->CountSubItems();
					for (int j = 0; j < nSubs; j++) {
						CString csSub = pCur->GetSubItem(j);
						UINT uID = pCur->GetSubItemID(j);
						CAmdEdt_MenuItem* pSubItem = (CAmdEdt_MenuItem*)m_pSubItemWnd->AddItem(csSub);
						if (pCur->IsSubItemSep(j)) {
							pSubItem->SetSep(TRUE);
							continue;
						}

						pSubItem->SetItemData(uID);
						Color clrN = 0; Color clrH = 0; Color clrSel = 0; Color clrCold = 0;
						pCur->GetColors(clrN, clrH, clrSel);
						pSubItem->SetColors(clrN, clrH, clrSel);
						pCur->GetTextColors(clrN, clrCold, clrH, clrSel);
						pSubItem->SetTextColors(clrN, clrCold, clrH, clrSel);
						
						pSubItem->SetItemFontSize(pCur->GetItemFontSize());
						pSubItem->SetCmdID(uID);
						pSubItem->SetChecked(pCur->IsSubItemChecked(j));
						
						pSubItem->SetIcon(pCur->GetSubItemIcon(j), FALSE);
					}
					CRect rcWin;
					this->GetWindowRect(&rcWin);
					CRect rcItem = pCur->GetItemRect();
					ClientToScreen(&rcItem);
					m_pSubItemWnd->m_ptShow = CPoint(rcWin.right - 8, rcItem.top - 8);
					m_pSubItemWnd->m_bSetCaptureOnShowWindow = FALSE;
					m_pSubItemWnd->SetParentDropWnd(this);
					
						
					m_pSubItemWnd->Create(IDD_DROPWND_BASE, this->GetParent());
					
					m_pSubItemWnd->RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
					m_pSubItemWnd->ShowWindow(SW_SHOW);
					m_pSubItemWnd->UpdateWindow();
				}
			}
		}
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CAmdEdt_Menu::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) {
	if (nChar == VK_ESCAPE) {
		if (GetCapture() == this)
			ReleaseCapture();
		this->ShowWindow(SW_HIDE);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CAmdEdt_Menu::OnLButtonDown(UINT nFlags, CPoint point) {
	if (ScrollBarMessage(WM_LBUTTONDOWN, nFlags, point)) {
		return;
	}

	CRect rcClient;
	GetClientRect(&rcClient);
	if (!m_bNotModal) {
		if (!rcClient.PtInRect(point)) {
			if (DoMsgToReleaseCaptureWnd(WM_LBUTTONDOWN, nFlags, point)) {
				EndDialog(IDCANCEL);
				return;
			}
			if (this == GetCapture()) {
				ReleaseCapture();
			}
			EndDialog(IDCANCEL);
			if (m_pParentDropWnd) {
				m_pParentDropWnd->EndDialog(IDCANCEL);
			}
			if (m_pSubItemWnd) {
				m_pSubItemWnd->EndDialog(IDCANCEL);
			}
			return;
		}

		
	}
	
	

	m_pLBtnDownItem = GetItem(point);

	CDialogEx::OnLButtonDown(nFlags, point);
}
void CAmdEdt_Menu::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (ScrollBarMessage(WM_LBUTTONUP, nFlags, point)) {
		return;
	}
	if (!m_bNotModal) {
		if (DoMsgToReleaseCaptureWnd(WM_LBUTTONUP, nFlags, point)) {
			EndDialog(IDCANCEL);
			return;
		}
	}
	CAmdEdt_DropItem* pItem = GetItem(point);
	if (pItem && pItem->IsEnable() && pItem == m_pLBtnDownItem) {
		
		if (pItem->CountSubItems() == 0) {
			int nItems = m_arrItems.GetSize();
			for (int i = 0; i < nItems; i++) {
				CAmdEdt_DropItem* pItem = m_arrItems[i];
				if (pItem) {
					pItem->SetSelected(FALSE);
				}
			}
			pItem->SetSelected(TRUE);

			if (GetCapture() == this) {
				ReleaseCapture();
			}

			EndDialog(IDOK);
			
			if (m_pSubItemWnd) {
				m_pSubItemWnd->EndDialog(IDOK);
			}
			if (m_pParentDropWnd) {
			
				if (m_pParentDropWnd == GetCapture()) {
					ReleaseCapture();
				}
				m_pParentDropWnd->EndDialog(IDOK);
			}
			
			
			
		}
		return;
		
	}
	m_pLBtnDownItem = NULL;
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CAmdEdt_Menu::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcClient;
	GetClientRect(&rcClient);
	if (!rcClient.PtInRect(point)) {
		if (DoMsgToReleaseCaptureWnd(WM_RBUTTONDOWN, nFlags, point)) {
			EndDialog(IDCANCEL);
			return;
		}
		if (this == GetCapture()) {
			ReleaseCapture();
		}
		EndDialog(IDCANCEL);
		if (m_pSubItemWnd) {
			m_pSubItemWnd->EndDialog(IDCANCEL);
		}
		if (m_pParentDropWnd) {
			m_pParentDropWnd->EndDialog(IDCANCEL);
		}
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}

void CAmdEdt_Menu::OnMouseMove(UINT nFlags, CPoint point)
{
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
	}
	HCURSOR hCursor = ::LoadCursor(NULL, IDC_ARROW);
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	if (!m_bNotModal) {
		CRect rcThis;
		GetClientRect(&rcThis);
		if (!rcThis.PtInRect(point)) {
			if (DoMsgToReleaseCaptureWnd(WM_MOUSEMOVE, nFlags, point)) {
				EndDialog(IDCANCEL);
				return;
			}
		}
		
		if (GetCapture() != this) {
			SetCapture();
		}
		if (m_pSubItemWnd) {
			CRect rcWin;
			m_pSubItemWnd->GetWindowRect(&rcWin);
			ScreenToClient(&rcWin);
			if (rcWin.PtInRect(point)) {
				ReleaseCapture();
				return;
			}
		}
		if (m_pParentDropWnd) {
			CRect rcWin;
			m_pParentDropWnd->GetWindowRect(&rcWin);
			ScreenToClient(&rcWin);
			if (rcWin.PtInRect(point)) {
				ReleaseCapture();
				return;
			}
		}
	}
	
	
	if (m_pVScrollBar && ScrollBarMessage(WM_MOUSEMOVE, nFlags, point)) {
		return;
	}

	CRect rcHov;
	CRect rcN;
	CPoint pt = point;
	pt.y -= m_nOffsetY;
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_MenuItem* p = (CAmdEdt_MenuItem*)m_arrItems.GetAt(i);
		if (p && p->IsEnable()) {
			if (p->IsPointInItem(pt)) {
				if (!p->IsHovering()) {
					p->SetHovering(TRUE);
					rcHov = p->GetItemRect();
					rcHov.OffsetRect(0, m_nOffsetY);

					
					if (p->CountSubItems() > 0) {
						if (m_pSubItemWnd) {
							m_pSubItemWnd->DestroyWindow();
							delete m_pSubItemWnd;
						}
						m_pSubItemWnd = new CAmdEdt_Menu(this->GetParent(), 0);
						m_pSubItemWnd->SetMinWidth(m_nSubItemMinWidth);
						m_pSubItemWnd->SetItemHeight(m_nItemHeight);
						((CAmdEdt_Menu*)m_pSubItemWnd)->SetMaxVisibleHeight(_GetPopupMaxHeight(m_nItemHeight));
						int nSubs = p->CountSubItems();
						for (int j = 0; j < nSubs; j++) {
							CString csSub = p->GetSubItem(j);
							UINT uID = p->GetSubItemID(j);
							CAmdEdt_MenuItem* pSubItem = (CAmdEdt_MenuItem*)m_pSubItemWnd->AddItem(csSub);
							if (p->IsSubItemSep(j)) {
								pSubItem->SetSep(TRUE);
								continue;
							}
							
							pSubItem->SetItemData(uID);
							Color clrN = 0; Color clrH = 0; Color clrSel = 0; Color clrCold = 0;
							p->GetColors(clrN, clrH, clrSel);
							pSubItem->SetColors(clrN, clrH, clrSel);
							p->GetTextColors(clrN, clrCold, clrH, clrSel);
							pSubItem->SetTextColors(clrN, clrCold, clrH, clrSel);
							
							pSubItem->SetItemFontSize(p->GetItemFontSize());
							pSubItem->SetCmdID(uID);
							pSubItem->SetChecked(p->IsSubItemChecked(j));
							
							pSubItem->SetIcon(p->GetSubItemIcon(j), FALSE);
						}
						CRect rcWin;
						this->GetWindowRect(&rcWin);
						CRect rcItem = p->GetItemRect();
						ClientToScreen(&rcItem);
						m_pSubItemWnd->m_ptShow = CPoint(rcWin.right - 8, rcItem.top - 8);
						m_pSubItemWnd->m_bSetCaptureOnShowWindow = FALSE;
						m_pSubItemWnd->SetParentDropWnd(this);
					
						
						m_pSubItemWnd->Create(IDD_DROPWND_BASE, this->GetParent());
						
						m_pSubItemWnd->RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
						m_pSubItemWnd->ShowWindow(SW_SHOW);
						m_pSubItemWnd->UpdateWindow();
					}
					else {
						DestroySubDropWnd();
					}
				}
				else {
					if (m_pSubItemWnd && !m_pSubItemWnd->IsWindowVisible()) {
						m_pSubItemWnd->ShowWindow(SW_SHOW);
					}
				}

			}
			else {
				if (p->IsHovering()) {
					rcN = p->GetItemRect();
					rcN.OffsetRect(0, m_nOffsetY);
				}
				p->SetHovering(FALSE);

			}
		}
	}
	CRect rcInv;
	rcInv.UnionRect(rcHov, rcN);
	if (!rcInv.IsRectEmpty()) {
		InvalidateRect(&rcInv);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
BOOL CAmdEdt_Menu::OnMouseWheel(UINT nFlags, short zDelta, CPoint point)
{
	
	
	if (m_pSubItemWnd && ::IsWindow(m_pSubItemWnd->GetSafeHwnd())) {
		CRect rcSub;
		m_pSubItemWnd->GetWindowRect(&rcSub);
		if (rcSub.PtInRect(point)) {
			return (BOOL)m_pSubItemWnd->SendMessage(WM_MOUSEWHEEL,
				MAKEWPARAM(nFlags, zDelta), MAKELPARAM(point.x, point.y));
		}
	}
	
	CRect rcClient;
	GetClientRect(&rcClient);

	int nOldY = m_nOffsetY;
	int nOffset = zDelta;
	CRect rcOld = m_rcItems;
	rcOld.OffsetRect(0, m_nOffsetY);
	CRect rcItems = m_rcItems;
	rcItems.OffsetRect(0, nOldY + nOffset);
	if (rcItems.bottom < rcClient.bottom) {
		nOffset = rcClient.bottom - rcOld.bottom;
	}
	if (rcItems.top > rcClient.top) {
		m_nOffsetY = 0;
		this->Invalidate();
	}
	else {
		nOldY += nOffset;
		if (nOldY != m_nOffsetY) {
			m_nOffsetY = nOldY;
			if (m_pVScrollBar) {	
				m_pVScrollBar->SetScrollPos(-m_nOffsetY);
			}
			this->Invalidate();
		}
	}


	return CDialogEx::OnMouseWheel(nFlags, zDelta, point);
}

void CAmdEdt_Menu::UpdateScrollBar()
{
	CRect rcClient;
	GetClientRect(rcClient);

	BOOL bNeed = (m_nMaxHeight > 0) && (m_rcItems.Height() > rcClient.Height());
	if (!bNeed) {
		if (m_pVScrollBar) {
			delete m_pVScrollBar;
			m_pVScrollBar = NULL;
		}
		return;
	}
	if (!m_pVScrollBar) {
		m_pVScrollBar = new CAmdEdt_ScrollBar(this, SB_VERT);
	}
	CRect rcBar(rcClient.right - 12, rcClient.top + 4,
	            rcClient.right - 3, rcClient.bottom - 4);
	m_pVScrollBar->SetRect(rcBar);
	m_pVScrollBar->SetScrollInfo(0, m_rcItems.Height(), rcClient.Height());
	m_pVScrollBar->SetScrollPos(-m_nOffsetY);
}
BOOL CAmdEdt_Menu::ScrollBarMessage(UINT uMsg, UINT nFlags, CPoint point)
{
	if (NULL == m_pVScrollBar) {
		return FALSE;
	}
	CRect rcBar = m_pVScrollBar->GetRect();
	rcBar.InflateRect(2, 2);
	BOOL bInBar = rcBar.PtInRect(point) != FALSE;
	
	
	BOOL bDragPhase = m_bScrollBarPressed &&
		(uMsg == WM_MOUSEMOVE || uMsg == WM_LBUTTONUP);
	if (!bInBar && !bDragPhase) {
		return FALSE;
	}
	BOOL bHandled = FALSE;
	switch (uMsg) {
	case WM_LBUTTONDOWN:
		bHandled = m_pVScrollBar->OnLBtnDown(point);
		if (bHandled) {
			m_bScrollBarPressed = TRUE;
		}
		break;
	case WM_LBUTTONUP:
		bHandled = m_pVScrollBar->OnLBtnUp(point);
		m_bScrollBarPressed = FALSE;
		break;
	case WM_MOUSEMOVE:   bHandled = m_pVScrollBar->OnMouseMove(nFlags, point); break;
	default: break;
	}
	int nPos = (int)m_pVScrollBar->GetScrollPos();
	if (nPos != -m_nOffsetY) {
		m_nOffsetY = -nPos;
		Invalidate();
	}
	return bHandled || bInBar || bDragPhase;
}



void CAmdEdt_Menu::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (NULL == m_pVScrollBar) {
		CDialogEx::OnVScroll(nSBCode, nPos, pScrollBar);
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	int nMaxPos = max(0, m_rcItems.Height() - rcClient.Height());
	int nOld = -m_nOffsetY;
	int nNew = nOld;
	switch (nSBCode) {
	case SB_LINEUP:   nNew = nOld - m_nItemHeight; break;
	case SB_LINEDOWN: nNew = nOld + m_nItemHeight; break;
	case SB_PAGEUP:   nNew = nOld - rcClient.Height(); break;
	case SB_PAGEDOWN: nNew = nOld + rcClient.Height(); break;
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION: nNew = (int)(short)LOWORD(nPos); break;
	case SB_TOP:      nNew = 0; break;
	case SB_BOTTOM:   nNew = nMaxPos; break;
	default: break;
	}
	if (nNew < 0) {
		nNew = 0;
	}
	if (nNew > nMaxPos) {
		nNew = nMaxPos;
	}
	
	
	m_pVScrollBar->SetScrollPos(nNew);
	if (nNew != nOld) {
		m_nOffsetY = -nNew;
		Invalidate();
	}
}

void CAmdEdt_Menu::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
}
BOOL CAmdEdt_Menu::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}
HBRUSH CAmdEdt_Menu::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	return (HBRUSH)::GetStockObject(WHITE_BRUSH);
}

LRESULT CAmdEdt_Menu::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	











	{
		CPoint ptScreen;
		::GetCursorPos(&ptScreen);
		CRect rcSelf;
		GetWindowRect(&rcSelf);
		if (rcSelf.PtInRect(ptScreen)) {
			m_bMouseEnter = FALSE;
			return 0;
		}
		if (m_pParentDropWnd != NULL) {
			CRect rcParent;
			m_pParentDropWnd->GetWindowRect(&rcParent);
			if (rcParent.PtInRect(ptScreen)) {
				m_bMouseEnter = FALSE;
				return 0;
			}
		}
	}

	if (m_bMouseEnter) {
		if (!m_pSubItemWnd) {
			if (this == GetCapture()) {
				ReleaseCapture();
			}
			EndDialog(IDCANCEL);
			return 0;
		}

	}
	m_bMouseEnter = FALSE;
	return 0;
}
LRESULT CAmdEdt_Menu::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	return 0;
}
void CAmdEdt_Menu::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) {
		if (m_bSetCaptureOnShowWindow) {
	
		}

	}
	else {
		if (this == GetCapture()) {
			ReleaseCapture();
		}
	}
}










































































































































































































































































































































































































































