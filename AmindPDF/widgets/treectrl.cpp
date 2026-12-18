#include "pch.h"
#include "treectrl.h"
#include "../SkinMgr/SkinMgr.h"
#include "menu.h"
#include "scrollbar.h"
#include "../navviews/catalogview.h"
#include "../pdfview.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../AmindPDFDoc.h"
#include "../ui_style.h"

CTreeItem::CTreeItem()
	: m_pParent(NULL),
	m_pFirstChild(NULL),
	m_pNextSibling(NULL),
	m_pIcon(NULL),
	m_pIconSel(NULL),
	m_bExpanded(FALSE),
	m_bHilight(FALSE),
	m_bSelected(FALSE),
	m_bHover(FALSE),
	m_nLevel(0),
	m_bEditing(FALSE),
	m_nCaretPos(0),
	m_pItemData(NULL)
{

}
CTreeItem::CTreeItem(const CString& csText, IPDF_DIBitmap* pIcon, IPDF_DIBitmap* pIconSel)
	: m_pParent(NULL),
	m_pFirstChild(NULL),
	m_pNextSibling(NULL),
	m_pIcon(pIcon),
	m_pIconSel(pIconSel),
	m_bExpanded(FALSE),
	m_bHilight(FALSE),
	m_bSelected(FALSE),
	m_bHover(FALSE),
	m_nLevel(0),
	m_bEditing(FALSE),
	m_nCaretPos(0),
	m_pItemData(NULL)
{
	m_rcItem.SetRectEmpty();
	m_strText = csText;
}

CTreeItem::~CTreeItem()
{
	
	CTreeItem* pChild = m_pFirstChild;
	DeleteChild(pChild);
}
CTreeItem* CTreeItem::Clone(int nLevel)
{
	CTreeItem* pNew = new CTreeItem();
	pNew->m_strText = m_strText;
	pNew->m_pParent = NULL;
	pNew->m_pFirstChild = NULL;
	pNew->m_pNextSibling = NULL;
	pNew->m_pIcon = m_pIcon;
	pNew->m_pIconSel = m_pIconSel;
	pNew->m_pItemData = m_pItemData;
	pNew->m_nLevel = nLevel;
	pNew->m_bExpanded = m_bExpanded;

	if (m_pFirstChild) {
		CloneChild(pNew, m_pFirstChild);
	}

	return pNew;
}
void CTreeItem::CloneChild(CTreeItem* pParent, CTreeItem* pChild) {
	while (pChild) {
		CTreeItem* pNew = pChild->Clone(0);
		pParent->AddChild(pNew);
		pChild = pChild->m_pNextSibling;
	}
}

void CTreeItem::AddChild(CTreeItem* pChild)
{
	if (!pChild) return;

	pChild->m_pParent = this;
	pChild->m_nLevel = m_nLevel + 1;
	pChild->m_pNextSibling = NULL;

	if (m_pFirstChild == NULL)
	{
		m_pFirstChild = pChild;
	}
	else
	{
		CTreeItem* pSib = m_pFirstChild;
		while (pSib->m_pNextSibling)
			pSib = pSib->m_pNextSibling;
		pSib->m_pNextSibling = pChild;
	}
}


void CTreeItem::RemoveChild(CTreeItem* pChild)
{
	if (!m_pFirstChild || !pChild) return;

	if (m_pFirstChild == pChild)
	{
		m_pFirstChild = pChild->m_pNextSibling;
		return;
	}

	CTreeItem* pPrev = m_pFirstChild;
	while (pPrev && pPrev->m_pNextSibling != pChild)
		pPrev = pPrev->m_pNextSibling;

	if (pPrev)
		pPrev->m_pNextSibling = pChild->m_pNextSibling;
}

void CTreeItem::DeleteChild(CTreeItem* pChild)
{
	while (pChild) {
		if (pChild->m_pFirstChild) {
			DeleteChild(pChild->m_pFirstChild);
			pChild->m_pFirstChild = NULL;
		}

		CTreeItem* pNext = pChild->m_pNextSibling;
		delete pChild;

		pChild = pNext;
	}
}

void CTreeItem::DrawItem(CDC* pDC, int nOffsetX, int nOffsetY)
{

	int nSpace = 4;
	CRect rcItem = m_rcItem;
	rcItem.OffsetRect(nOffsetX, nOffsetY);

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Color clrBg = (m_bHover||m_bHilight) ? pSkinMgr->m_clrBMItemHov : pSkinMgr->m_clrBMBg;
	CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, clrBg, TRUE, clrBg);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());

	m_rcExpandBtn.SetRectEmpty();
	int left = rcItem.left;
	left += 8;

	IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetBookmarkIcon(m_bExpanded ? ICON_BK_ITEM_EXPANDED : ICON_BK_ITEM_SHRINK);
	if (pBmp) {
		int l = left;
		int top = rcItem.top + (rcItem.Height() - pBmp->GetHeight()) / 2;
		m_rcExpandBtn = CRect(l, top, l + pBmp->GetWidth(), top + pBmp->GetHeight());
		m_rcExpandBtn.OffsetRect(-nOffsetX, -nOffsetY);
		m_rcExpandBtn.InflateRect(2, 2);
		if (HasChildren()) {
			pWinDC->SetDIBits(pBmp, l, top);
		}
		else {
			m_rcExpandBtn.SetRectEmpty();
		}
		left += pBmp->GetWidth();
		left += 4;
	}
	IPDF_DIBitmap* pIcon = m_bSelected ? m_pIconSel : m_pIcon;
	if (pIcon) {
		int top = rcItem.top + (rcItem.Height() - pIcon->GetHeight()) / 2;
		pWinDC->SetDIBits(pIcon, left, top);
		left += pIcon->GetWidth();
		left += 4;
	}
	
	m_rcTitle = m_rcItem;
	m_rcTitle.left = left;
	m_rcTitle.right -= 12;
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, m_strText, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular, w, h);
	m_rcTitle.top = m_rcItem.top + (m_rcItem.Height() - h) / 2;
	m_rcTitle.bottom = m_rcTitle.top + h;
	
	RectF rf; rf.X = left; rf.Width = rcItem.right - left;
	rf.Y = rcItem.top; rf.Height = rcItem.Height();
	
	Color clrText = m_bSelected ? pSkinMgr->m_clrTextBookmarkSel : pSkinMgr->m_clrTextBookmark;
	CSkinMgr::DrawText(g, m_strText, rf, FALSE, FALSE, TRUE, clrText,
		pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular);
	
	pWinDC->Release();
}
void CTreeItem::DrawItemStatic(CDC* pDC)
{
	DrawItem(pDC, -m_rcItem.left, -m_rcItem.top);
}
void CTreeItem::CalcSize(CDC* pDC, Graphics& g, int& w, int& h)
{
	int nSpace = 4;
	
	h = 0;

		IPDF_DIBitmap* pBmp = CSkinMgr::Get()->GetBookmarkIcon(ICON_BK_ITEM_SHRINK);
		if (pBmp) {
			w += pBmp->GetWidth();
			h = pBmp->GetHeight();
		}

	if (m_pIcon) {
		w += nSpace;
		w += m_pIcon->GetWidth();
		h = max(h, m_pIcon->GetHeight());
	}

	int wT=0, hT = 0;
	CSkinMgr::MeasureText(g, m_strText, CSkinMgr::Get()->m_csFontMain, 14 * 0.75f, FontStyleRegular, wT, hT);
	h = max(h, hT);
	w += nSpace;
	w += wT;
}
void CTreeItem::SetRect(CRect rc)
{
	m_rcItem = rc;
	
























}

BOOL CTreeItem::OnClickedAt(CPoint point, int nOffsetX, int nOffsetY)
{
	CRect rcItem = m_rcItem;
	rcItem.OffsetRect(nOffsetX, nOffsetY);
	if (!rcItem.PtInRect(point)) {
		return FALSE;
	}
	CRect rcBtn = m_rcExpandBtn;
	rcBtn.OffsetRect(nOffsetX, nOffsetY);
	if (rcBtn.PtInRect(point)) {
		return 1;
	}
	return 2;
}




IMPLEMENT_DYNAMIC(CAmdEdt_TreeCtrl2, CWnd)

CAmdEdt_TreeCtrl2::CAmdEdt_TreeCtrl2() : m_uStatus(0), m_pHoverItem(NULL),
m_pEditItem(NULL), m_pSelectItem(NULL),
m_pRoot(NULL),
m_bDragging(FALSE), m_bEditingMode(FALSE),
m_pDropTarget(NULL),
m_nScrollPosY(0), m_nScrollPosX(0), m_nTotalHeight(0), m_nMaxWidth(0),
m_pIcon(NULL), m_pIconSel(NULL), m_msgSelItem(0), m_msgChanged(0),m_pDragBmp(NULL),
m_pRClickedItem(NULL), m_pPDFBkTree(NULL), m_pSetDestDlg(NULL), m_pEdit(NULL),
m_pVScrollBar(NULL), m_pHScrollBar(NULL)
{
	m_nInsertAtTopOrBottom = 0;
}
CAmdEdt_TreeCtrl2::~CAmdEdt_TreeCtrl2()
{
	if (m_pRoot) {
		DeleteAllItems();
	}
	







}

BEGIN_MESSAGE_MAP(CAmdEdt_TreeCtrl2, CWnd)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_LBUTTONUP()
	ON_WM_KEYDOWN()
	ON_WM_CHAR()
	ON_WM_TIMER()
	ON_WM_MOUSEWHEEL()
	ON_WM_VSCROLL()
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_KILLFOCUS()
	ON_WM_DESTROY()
	ON_WM_MOUSELEAVE()




	ON_COMMAND(ID_EDITCATALOGITEM_DELETE, OnEditcatalogitemDelete)
	ON_COMMAND(ID_EDITCATALOGITEM_RENAME, OnEditcatalogitemRename)
	ON_COMMAND(ID_EDITCATALOGITEM_ADDITEM, OnEditcatalogitemAdditem)
	ON_COMMAND(ID_EDITCATALOGITEM_ADDCHILD, OnEditcatalogitemAddchild)
	ON_COMMAND(ID_EDITCATALOGITEM_SETDESTINATION, OnEditcatalogitemSetdestination)
	ON_MESSAGE(WM_BK_EDIT_ITEM_END, OnEndEditNode)

END_MESSAGE_MAP()

void CAmdEdt_TreeCtrl2::OnEditcatalogitemDelete()
{
	if (m_arrSelItems.GetSize() == 0) {
		CTreeItem* pSel = m_pRClickedItem;
		if (!pSel) {
			pSel = m_pSelectItem;
		}
		if (!pSel) {
			return;
		}
		m_arrSelItems.Add(pSel);
		
	}
	
	DeleteSelectedItems();
	m_pRClickedItem = NULL;
}

void CAmdEdt_TreeCtrl2::OnEditcatalogitemSetdestination()
{
	CAmdEdt_NavCatalogView* pView = (CAmdEdt_NavCatalogView*)GetParent();
	if (!m_pSetDestDlg) {

		if (pView && pView->m_pPDFView) {
			m_pSetDestDlg = new CAmdEdt_SetDestDlg(pView->m_pPDFView);
			m_pSetDestDlg->m_pDestCtrl = this;
			m_pSetDestDlg->m_pCmdTargetWnd = pView->m_pPDFView;
			m_pSetDestDlg->Create(CAmdEdt_SetDestDlg::IDD, pView->m_pPDFView);

		}
	}
	if (m_pSetDestDlg) {
		m_pSetDestDlg->ShowWindow(SW_SHOW);
		m_pSetDestDlg->CenterWindow(pView->m_pPDFView);
	}
	m_pRClickedItem = NULL;
}

LRESULT CAmdEdt_TreeCtrl2::OnEndEditNode(WPARAM wParam, LPARAM lParam)
{
	if (!m_pEdit) {
		return 0;
	}
	CTreeItem* pSel = m_pEditItem;
	if (!pSel) {
	
		return 0;
	}

	
	CString csTitle;
	m_pEdit->GetWindowText(csTitle);
	BOOL bChange = (0 != csTitle.Compare(pSel->m_strText));
	if (bChange) {
		pSel->m_strText = csTitle;
		IPDF_Bookmark* pBm = (IPDF_Bookmark*)pSel->GetItemData();
		if (pBm) {
			pBm->SetTitle(csTitle);
		}
	}
	
	m_pEdit->DestroyWindow();
	delete m_pEdit;
	m_pEdit = NULL;
	m_pRClickedItem = NULL;
	m_pEditItem = NULL;
	pSel->m_bHilight = FALSE;

	CRect rcItem = pSel->GetRect();
	rcItem.OffsetRect(m_nScrollPosX, m_nScrollPosY);
	rcItem.InflateRect(2, 2);
	InvalidateRect(rcItem);
	if (bChange) {
		this->GetParent()->GetParent()->SendMessage(m_msgChanged, 0, 1);
	}
	
	return 0;
}
void CAmdEdt_TreeCtrl2::OnEditcatalogitemRename()
{
	CTreeItem* pSel = m_pEditItem;
	if (!pSel) {
		pSel = m_pRClickedItem;
	}
	if (!pSel) {
		pSel = m_pSelectItem;
	}
	if (!pSel) {

		return;
	}
	EnsureItemVisible(pSel);
	CRect rcItem = pSel->GetRect();
	rcItem.OffsetRect(m_nScrollPosX, m_nScrollPosY);
	CRect rc = pSel->GetTitleRect();
	rc.right -= 12;
	rc.OffsetRect(m_nScrollPosX, m_nScrollPosY);
	if (!m_pEdit) {
		m_pEdit = new CAmdEdit_TreeCtrlEdit;
		m_pEdit->Create(WS_CHILD | WS_VISIBLE, CRect(0,0,0,0), this, 0);
		m_pEdit->SetFont(&m_fontEdit);
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	if (rc.right >= rcClient.right - 12) {
		rc.right = rcClient.right - 12;
	}
	
	m_pEdit->MoveWindow(rc);
	m_pEdit->SetWindowText(pSel->m_strText);
	m_pEdit->SetFocus();
	m_pEdit->SetSel(0, pSel->m_strText.GetLength());

	m_pEditItem = pSel;
	pSel->m_bHilight = TRUE;
	rcItem.InflateRect(2, 2);
	InvalidateRect(rcItem);

}
void CAmdEdt_TreeCtrl2::EnsureItemVisible(CTreeItem* pItem)
{
	CRect rcItem = pItem->GetRect();
	rcItem.OffsetRect(m_nScrollPosX, m_nScrollPosY);
	CRect rcClient;
	GetClientRect(&rcClient);
	CRect rc;
	rc.IntersectRect(rcItem, rcClient);
	if (rc != rcItem) {
		int dy = 0;
		if (rcItem.top < rcClient.top) {
			dy = rcClient.top- rcItem.top;
			dy += 4;
		}
		else if (rcItem.bottom > rcClient.bottom) {
			dy = rcClient.bottom - rcItem.bottom;
		}
		m_nScrollPosY += dy;

		Invalidate();
		UpdateWindow();
	}
}
void CAmdEdt_TreeCtrl2::OnEditcatalogitemAdditem()
{
	CTreeItem* pSel = m_pRClickedItem;
	CString csTitle = L"Untitled";
	CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNTITLED);
	if (!m_pRoot) {
		pSel = AddItem(NULL, csTitle);
	}
	else {
		if (!pSel) {
			pSel = m_pSelectItem;
		}
		if (!pSel) {
			pSel = AddItem(NULL, csTitle);
		}
		else {
			CTreeItem* pNewItem = AddSbling(pSel, csTitle);
			if (pNewItem) {
				pSel = pNewItem;
			}
		}
	}
	if (pSel) {
		BindPDBookmark(pSel, csTitle);
	}
	
	LayoutTree();
	EnsureItemVisible(pSel);
	
	Invalidate();
	UpdateWindow();
	m_pEditItem = pSel;
	
	PostMessage(WM_COMMAND, ID_EDITCATALOGITEM_RENAME);

	
	m_pRClickedItem = NULL;
}
void CAmdEdt_TreeCtrl2::BindPDBookmark(CTreeItem* pItem, const CString& csTitle)
{
	if (m_pPDFBkTree) {
		CAmdEdt_NavCatalogView* pView = (CAmdEdt_NavCatalogView*)GetParent();
		if (pView->m_pAmdEdtDoc) {
			IPDF_Bookmark* pParent = pItem->m_pParent ? (IPDF_Bookmark*)pItem->m_pParent->GetItemData() : NULL;
			IPDF_Bookmark* pInsertAfter = pItem ? (IPDF_Bookmark*)pItem->GetItemData() : NULL;
			IPDF_Bookmark* pInsert = m_pPDFBkTree->InsertBookmark(csTitle, pParent, pInsertAfter);
			if (pInsert) {
				pItem->SetItemData((void*)pInsert);
				
				if (pView->m_pPDFView) {

					int iPage = 0;
					float zoom = 0;
					float x = 0;
					float y = 0;
					BOOL bCover = FALSE;
					pView->m_pPDFView->GetCurPageStates(iPage, zoom, x, y, bCover);
					PDSDK_Dest dest;
					dest.page_index = iPage;
					dest.zoom_mode = PDF_ZOOM_XYZ;
					dest.dest[0] = x;
					dest.dest[1] = y;
					dest.dest[2] = zoom;
					dest.dest[3] = 0;

					if (pView->m_pAmdEdtDoc) {
						if (pView->m_pAmdEdtDoc->GetPDDoc()) {
							pInsert->SetDestInfo(&dest, pView->m_pAmdEdtDoc->GetPDDoc());
						}

					}

				}

			}

			pView->m_pAmdEdtDoc->SetChanged(TRUE);
		}


	}
}

void CAmdEdt_TreeCtrl2::OnEditcatalogitemAddchild()
{
	CTreeItem* pSel = m_pRClickedItem;
	CString csTitle = L"Untitled";
	CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UNTITLED);
	if (!pSel) {
		pSel = m_pSelectItem;
	}
	if (!pSel) {
		
		m_pRClickedItem = NULL;
		return;
	}
	CTreeItem* pItem = new CTreeItem(csTitle, m_pIcon, m_pIconSel);
	pSel->AddChild(pItem);
	BindPDBookmark(pItem, csTitle);
	pSel->SetExpand(TRUE);
	ExpandItem(pSel);
	EnsureItemVisible(pItem);
	Invalidate();
	UpdateWindow();
	m_pEditItem = pItem;

	PostMessage(WM_COMMAND, ID_EDITCATALOGITEM_RENAME);
	m_pRClickedItem = NULL;
}

CTreeItem* CAmdEdt_TreeCtrl2::AddItem(CTreeItem* pParent, LPCTSTR szText)
{
	CTreeItem* pItem = new CTreeItem(szText, m_pIcon, m_pIconSel);
	if (!m_pRoot) {
		m_pRoot = pItem;
		return m_pRoot;
	}

	if (!pParent) {
		CTreeItem* pLastItem = m_pRoot;
		while (pLastItem->m_pNextSibling) {
			pLastItem = pLastItem->m_pNextSibling;
		}
		pLastItem->m_pNextSibling = pItem;
		pItem->m_pParent = pLastItem->m_pParent;
		pItem->m_nLevel = pLastItem->m_nLevel;
		return pItem;
	}

	pParent->AddChild(pItem);
	return pItem;
}
CTreeItem* CAmdEdt_TreeCtrl2::AddSbling(CTreeItem* pPrev, LPCTSTR szText)
{
	CTreeItem* pNext = pPrev->m_pNextSibling;
	CTreeItem* pItem = new CTreeItem(szText, m_pIcon, m_pIconSel);
	pPrev->m_pNextSibling = pItem;
	if (pNext) {
		pItem->m_pNextSibling = pNext;
	}
	return pItem;
}
void CAmdEdt_TreeCtrl2::DeleteAllItems()
{
	





	CTreeItem* p = m_pRoot;
	while (p) {
		CTreeItem* pNext = p->GetNextSpling();
		delete p;
		p = pNext;
	}
}
void CAmdEdt_TreeCtrl2::LayoutTree()
{
	if (m_pRoot) {
		int nTop = 12;
		Layout(m_pRoot, nTop);
	}
}

void CAmdEdt_TreeCtrl2::DeleteSelectedItems()
{
	int n = m_arrSelItems.GetSize();
	for (int i = 0; i < n; i++) {
		CTreeItem* p = m_arrSelItems[i];
		if (p) {
			if (p->m_pParent) {
				p->m_pParent->RemoveChild(p);
			}
			else {
				
				if (p == m_pRoot) {
					
					
					CTreeItem* pRoot = m_pRoot;
					m_pRoot = pRoot->m_pNextSibling;
					pRoot->m_pNextSibling = NULL;
					
					break;
				}
				
				CTreeItem* pPrev = m_pRoot;
				while (pPrev) {
					if (p == pPrev->m_pNextSibling) {
						pPrev->m_pNextSibling = p->m_pNextSibling;
						break;
					}
					pPrev = pPrev->m_pNextSibling;
				}
			}
			IPDF_Bookmark* pBm = (IPDF_Bookmark*)p->GetItemData();
			if (m_pPDFBkTree) {
				m_pPDFBkTree->RemoveBookmark(pBm);
			}
			if (p == m_pSelectItem) {
				m_pSelectItem->m_bSelected = FALSE;
				m_pSelectItem = NULL;
			}
			if (p == m_pHoverItem) {
				m_pHoverItem->m_bHover = FALSE;
				m_pHoverItem = NULL;
			}
			delete p;
		}
	}
	if (n>0) {
		m_arrSelItems.RemoveAll();
		LayoutTree();
		Invalidate();
		if (!m_pSelectItem) {
			this->GetParent()->SendMessage(m_msgSelItem, 0, 0);
		}
		this->GetParent()->GetParent()->SendMessage(m_msgChanged, 0, 1);
	}
	
}
void CAmdEdt_TreeCtrl2::MoveSelectedItemsTo(CTreeItem* pInsertAfter)
{
	int nLevel = 0;
	if (pInsertAfter) {
		nLevel = pInsertAfter->m_nLevel;
	}
	
	CTypedPtrArray<CPtrArray, CTreeItem*> lsClone;
	int n = m_arrSelItems.GetSize();
	for (int i = 0; i < n; i++) {
		CTreeItem* p = m_arrSelItems[i];
		if (p) {
			CTreeItem* pNew = p->Clone(nLevel);
			lsClone.Add(pNew);
			if (m_pSelectItem && m_pSelectItem == p) {
				m_pSelectItem = pNew;
				m_pSelectItem->m_bSelected = TRUE;
			}
		}
	}

	
	for (int i = 0; i < n; i++) {
		CTreeItem* p = m_arrSelItems[i];
		if (p) {
			if (p->m_pParent) {
				p->m_pParent->RemoveChild(p);
				delete p;
			}
			else {
				CTreeItem* pPrev = NULL;
				CTreeItem* pNext = m_pRoot;
				while (pNext) {
					if (pNext->GetNextSpling() == p) {
						pPrev = pNext;
						break;
					}
					pNext = pNext->GetNextSpling();
				}
				if (pPrev) {
					pPrev->m_pNextSibling = p->m_pNextSibling;
					delete p;
				}
				else {
					CTreeItem* pRoot = m_pRoot;
					m_pRoot = m_pRoot->m_pNextSibling;
					delete pRoot;
				}
			}
		}
	}
	
	int nClone = lsClone.GetSize();
	if (NULL == pInsertAfter) {
		if (nClone > 0) {
			CTreeItem* pNewRoot = lsClone[0];
			pNewRoot->m_pParent = NULL;
			pNewRoot->m_pNextSibling = m_pRoot;
			pNewRoot->m_nLevel = 0;
			for (int i = 1; i < nClone; i++) {
				CTreeItem* p = lsClone[i];
				if (p) {
					pNewRoot->m_pNextSibling = p;
					p->m_pNextSibling = m_pRoot;
					p->m_nLevel = 0;
					p->m_pParent = NULL;
					pNewRoot = p;
				}
			}
			m_pRoot = lsClone[0];
		}
		
	
	}
	else {
		CTreeItem* pInsert = pInsertAfter;
		for (int i = 0; i < nClone; i++) {
			CTreeItem* p = lsClone[i];
			if (p) {
				CTreeItem* pNext = pInsert->m_pNextSibling;
				pInsert->m_pNextSibling = p;
				p->m_pNextSibling = pNext;
				p->m_pParent = pInsert->m_pParent;
				p->m_nLevel = pInsert->m_nLevel;
				pInsert = p;
			}
		}
	}
	
	this->GetParent()->GetParent()->SendMessage(m_msgChanged, 0, 1);
	LayoutTree();
	Invalidate();
}


void CAmdEdt_TreeCtrl2::InitToolTip()
{
	
	if (!m_toolTip.Create(this, TTS_ALWAYSTIP | TTS_NOPREFIX))
		return;

	m_toolTip.Activate(TRUE);
	m_toolTip.SetDelayTime(200);    

	m_toolTip.SetMaxTipWidth(500);  

	
	CRect rc;
	GetClientRect(rc);

}

BOOL CAmdEdt_TreeCtrl2::OnToolTipText(UINT id, NMHDR* pNMHDR, LRESULT* pResult)
{
	*pResult = 0;

	
	if (pNMHDR->code != TTN_NEEDTEXTW && pNMHDR->code != TTN_NEEDTEXTA)
		return FALSE;

	
	if (m_bEditingMode)
		return FALSE;

	
	CPoint pt;
	GetCursorPos(&pt);
	ScreenToClient(&pt);

	
	CTreeItem* pItem = NULL;
	if (pItem == nullptr)
		return FALSE;

	



	
	TOOLTIPTEXTW* pTTT = (TOOLTIPTEXTW*)pNMHDR;
	pTTT->lpszText = (LPWSTR)(LPCWSTR)pItem->m_strText;

	return TRUE;
}

void CAmdEdt_TreeCtrl2::OnKillFocus(CWnd* pNewWnd)
{
	CWnd::OnKillFocus(pNewWnd);

	
	if (m_bEditingMode)
	{
		EndEdit(TRUE);
	}
}

void CAmdEdt_TreeCtrl2::StartEdit(CTreeItem* pItem)
{
	

















	
}
void CAmdEdt_TreeCtrl2::EndEdit(BOOL bSave)
{
	





















}

void CAmdEdt_TreeCtrl2::SetDest(int iPage, float zoom, float x, float y) {
	CTreeItem* pSel = m_pSelectItem;
	if (pSel) {
		IPDF_Bookmark* p = (IPDF_Bookmark*)pSel->GetItemData();
		if (p) {
			PDSDK_Dest dest;
			dest.page_index = iPage;
			dest.zoom_mode = PDF_ZOOM_XYZ;
			dest.dest[0] = x;
			dest.dest[1] = y;
			dest.dest[2] = zoom;
			dest.dest[3] = 0;
			CAmdEdt_NavCatalogView* pView = (CAmdEdt_NavCatalogView*)GetParent();
			if (pView->m_pAmdEdtDoc) {
				p->SetDestInfo(&dest, pView->m_pAmdEdtDoc->GetPDDoc());
			}
			
			this->GetParent()->GetParent()->SendMessage(m_msgChanged, 0, 1);

		}
	}
}

BOOL CAmdEdt_TreeCtrl2::PreTranslateMessage(MSG* pMsg)
{
	
	if (pMsg->message == WM_MOUSEMOVE ||
		pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP)
	{
		m_toolTip.RelayEvent(pMsg);
	}

	
	if (m_bEditingMode && pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN)
		{
			
			EndEdit(TRUE);
			return TRUE;
		}
		if (pMsg->wParam == VK_ESCAPE)
		{
			
			EndEdit(FALSE);
			return TRUE;
		}
	}

	return CWnd::PreTranslateMessage(pMsg);
}

int CAmdEdt_TreeCtrl2::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1) 
		return -1;

	
	
	InitToolTip();

	m_fontEdit.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	CSkinMgr::Get()->LoadBookmarkIcons();
	m_pIcon = CSkinMgr::Get()->GetBookmarkIcon(ICON_BK_ITEM_BK);
	m_pIconSel = CSkinMgr::Get()->GetBookmarkIcon(ICON_BK_ITEM_BK_SEL);
	return 0;
}
void CAmdEdt_TreeCtrl2::OnDestroy()
{
	CWnd::OnDestroy();
	if (m_pDragBmp) {
		m_pDragBmp->DeleteObject();
		m_pDragBmp = NULL;
	}
	if (m_pEdit) {
		m_pEdit->DestroyWindow();
		delete m_pEdit;
		m_pEdit = NULL;
	}
	m_fontEdit.DeleteObject();

	if (m_pVScrollBar) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}
	if (m_pHScrollBar) {
		delete m_pHScrollBar;
		m_pHScrollBar = NULL;
	}
}

void CAmdEdt_TreeCtrl2::Layout(CTreeItem* pNode, int& top)
{
	int nMinHeight = 40;
	int nMargin = 12;
	CRect rcClient;
	GetClientRect(&rcClient);
	CDC* pDC = this->GetDC();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	
	CTreeItem* pItem = pNode;
	while (pItem) {
		int w=0, h=0;
		pItem->CalcSize(pDC, g, w, h);
		h = max(h, nMinHeight);
		int left = pItem->m_nLevel * LEVEL_OFFSET + nMargin;
		CRect rcItem(left, top, left + w, top + h);
		if (rcItem.right < rcClient.right - nMargin) {
			rcItem.right = rcClient.right-nMargin;
		}
		pItem->SetRect(rcItem);
		top += h;
		top += SPACE_ITEM_V;

		m_nTotalHeight = top;
		m_nMaxWidth = max(m_nMaxWidth, w);

		if (pItem->HasChildren()) {
			if (pItem->IsExpanded()) {
				CTreeItem* pChild = pItem->GetFirstChild();
				Layout(pChild, top);
			}
		}
		pItem = pItem->GetNextSpling();
	}
	ReleaseDC(pDC);
}
void CAmdEdt_TreeCtrl2::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0) {
		return;
	}
	LayoutTree();
	UpdateScrollBar();
}

void CAmdEdt_TreeCtrl2::OnPaint()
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

	Graphics g(memDC);
	g.SetSmoothingMode(SmoothingModeAntiAlias);

	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrBMBg, TRUE);

	DrawNode(m_pRoot, g, &memDC);

	if (m_bDragging) {
		DrawDragingState(&memDC);
	}
	if (m_pEdit) {
		CRect rcEdit;
		m_pEdit->GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		rcEdit.InflateRect(2, 2);
		CSkinMgr::DrawRoundRect(g, rcEdit, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, pSkinMgr->m_clrNavViewBg);
	}
	if (m_pVScrollBar) {
		m_pVScrollBar->Draw(&memDC);
	}
	if (m_pHScrollBar) {
		m_pHScrollBar->Draw(&memDC);
	}


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_TreeCtrl2::DrawNode(CTreeItem* pNode, Graphics&g, CDC* pDC) {
	
	CRect rcClient;
	GetClientRect(&rcClient);
	BOOL bStartVis = FALSE;
	CTreeItem* p = pNode;
	while (p) {
		CRect rcItem = p->GetRect();
		rcItem.OffsetRect(m_nScrollPosX, m_nScrollPosY);
		CRect rcVis;
		rcVis.UnionRect(rcItem, rcClient);
		BOOL bVis = !rcVis.IsRectEmpty();
		if (bVis) {
			if (!bStartVis) {
				bStartVis = TRUE;
			}
		}
		else {
			if (bStartVis) {
				break;
			}
		}
		if (bVis) {
			p->DrawItem(pDC, m_nScrollPosX, m_nScrollPosY);
		}
		if (p->HasChildren() && p->IsExpanded()) {
			CTreeItem* pChild = p->GetFirstChild();
			while (pChild) {
				DrawNode(pChild, g, pDC);
				pChild = pChild->GetNextSpling();
			}
		}
		p = p->GetNextSpling();
	}
	
}
void CAmdEdt_TreeCtrl2::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLbtnDown = point;
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	OnEndEditNode(0,0);

	if (m_pVScrollBar && m_pVScrollBar->OnLBtnDown(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnDown(point)) {
		return;
	}

	CTreeItem* pItem = HitTest(m_pRoot, point);
	if (pItem) {
		if ((nFlags & MK_CONTROL)) {
			BOOL bSel = FALSE;
			int nSels = m_arrSelItems.GetSize();
			for (int i = 0; i < nSels; i++) {
				CTreeItem* pSel = m_arrSelItems[i];
				if (pSel == pItem) {
					m_arrSelItems.RemoveAt(i);
					bSel = TRUE;
					break;
				}
			}
			if (bSel) {
				pItem->m_bHilight = FALSE;
				CRect rc = pItem->GetRect();
				rc.OffsetRect(m_nScrollPosX, m_nScrollPosY);
				InvalidateRect(rc);
			}
			else {
				BOOL bAdd = TRUE;
				int nSels = m_arrSelItems.GetSize();
				for (int i = 0; i < nSels; i++) {
					CTreeItem* pSel = m_arrSelItems[i];
					while (pItem->m_pParent) {
						if (pItem->m_pParent == pSel || pItem == m_pEditItem) {
							bAdd = FALSE;
							break;
						}
					}
				}
				if (bAdd) {
					m_arrSelItems.Add(pItem);
				}
				pItem->m_bHilight = TRUE;

				CRect rc = pItem->GetRect();
				rc.OffsetRect(m_nScrollPosX, m_nScrollPosY);
				InvalidateRect(rc);
			}
			
		}
		else {
			
			BOOL bSel = FALSE;
			int nSels = m_arrSelItems.GetSize();
			for (int i = 0; i < nSels; i++) {
				CTreeItem* pSel = m_arrSelItems[i];
				if (pSel == pItem) {
					bSel = TRUE;
					break;
				}
			}
			if (bSel) {

				return;
			}
			else {
				int nSels = m_arrSelItems.GetSize();
				for (int i = 0; i < nSels; i++) {
					CTreeItem* pSel = m_arrSelItems[i];
					if (pSel) {
						pSel->m_bHilight = FALSE;
					}
				}
				m_arrSelItems.RemoveAll();
				if (nSels) {
					Invalidate();
				}
			}

			
			BOOL n = pItem->OnClickedAt(point, m_nScrollPosX, m_nScrollPosY);
			if (n == 1) {
				pItem->SetExpand(!pItem->IsExpanded());
				ExpandItem(pItem);
				CRect rcItem = pItem->GetRect();
				rcItem.OffsetRect(m_nScrollPosX, m_nScrollPosY);
				CRect rcClient;
				GetClientRect(&rcClient);
				rcClient.top = rcItem.bottom;
				InvalidateRect(rcClient);
			}
			else if (n == 2) {
				if (m_pSelectItem != pItem) {
					CRect rcInv;
					if (m_pSelectItem) {
						m_pSelectItem->m_bSelected = FALSE;
						CRect rcLast = m_pSelectItem->GetRect();
						rcLast.OffsetRect(m_nScrollPosX, m_nScrollPosY);
						rcInv.UnionRect(rcInv, rcLast);
					}
					m_pSelectItem = pItem;
					m_pSelectItem->m_bSelected = TRUE;
					CRect rcItem = pItem->GetRect();
					rcItem.OffsetRect(m_nScrollPosX, m_nScrollPosY);
					rcInv.UnionRect(rcInv, rcItem);
					InvalidateRect(rcInv);

				}
			}
		}
		
	}
	else {
		if (m_pSelectItem) {
			m_pSelectItem->m_bSelected = FALSE;
			CRect rc = m_pSelectItem->GetRect();
			rc.OffsetRect(m_nScrollPosX, m_nScrollPosY);
			InvalidateRect(rc);
		}
		else if (m_arrSelItems.GetSize()) {
			CRect rcInv;
			int nSels = m_arrSelItems.GetSize();
			for (int i = 0; i < nSels; i++) {
				CTreeItem* pSel = m_arrSelItems[i];
				pSel->m_bSelected = FALSE;
				CRect rc = pSel->GetRect();
				rcInv.UnionRect(rcInv, rc);
			}
			m_arrSelItems.RemoveAll();
			rcInv.OffsetRect(m_nScrollPosX, m_nScrollPosY);
			InvalidateRect(rcInv);
		}
	}
	

}

void CAmdEdt_TreeCtrl2::OnLButtonUp(UINT nFlags, CPoint point)
{
	
	if (GetCapture() == this) {
		ReleaseCapture();
	}
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnUp(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnUp(point)) {
		return;
	}

	if (m_bDragging) {
		m_bDragging = FALSE;
		MoveSelectedItemsTo(m_pDropTarget);
		if (m_pSelectItem) {
			void* pData = m_pSelectItem->GetItemData();
			if (pData) {
				IPDF_Bookmark* pBm = (IPDF_Bookmark*)pData;
				this->GetParent()->GetParent()->SendMessage(m_msgSelItem, 0, (LPARAM)pBm);
				this->GetParent()->SendMessage(m_msgSelItem, 0, 1);
			}
		}
		Invalidate();
		return;
	}

	
	CTreeItem* pItem = HitTest(m_pRoot, point);
	if (!(nFlags & MK_CONTROL))
	{
		if (m_arrSelItems.GetSize() > 0) {
			CRect rcInv;
			int nSels = m_arrSelItems.GetSize();
			for (int i = 0; i < nSels; i++) {
				CTreeItem* pSel = m_arrSelItems[i];
				pSel->m_bHilight = FALSE;
				CRect rc = pSel->GetRect();
				rcInv.UnionRect(rcInv, rc);
			}
			m_arrSelItems.RemoveAll();
			rcInv.OffsetRect(m_nScrollPosX, m_nScrollPosY);
			InvalidateRect(rcInv);
			
			return;
		}

	}

	if (m_pSelectItem && m_pSelectItem == pItem) {
		void* pData = m_pSelectItem->GetItemData();
		if (pData) {
			IPDF_Bookmark* pBm = (IPDF_Bookmark*)pData;
			this->GetParent()->GetParent()->SendMessage(m_msgSelItem, 0, (LPARAM)pBm);
			this->GetParent()->SendMessage(m_msgSelItem, 0, 1);
		}
	}
	if (!m_pSelectItem) {
		this->GetParent()->SendMessage(m_msgSelItem, 0, 0);
	}

}
void CAmdEdt_TreeCtrl2::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurMoving = point;
	if (m_pVScrollBar && m_pVScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnMouseMove(nFlags, point)) {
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

	
	MSG msg;
	msg.hwnd = this->GetSafeHwnd();
	msg.message = WM_MOUSEMOVE;
	msg.wParam = 0;
	msg.lParam = MAKELPARAM(point.x, point.y);
	m_toolTip.RelayEvent(&msg);

	
	CTreeItem* pLast = m_pHoverItem;
	CTreeItem* pHover = HitTest(m_pRoot, point);
	if (pLast != pHover) {
		CRect rcInv;
		if (pLast) {
			pLast->m_bHover = FALSE;
			CRect rcLast = pLast->GetRect();
			rcInv = rcLast;
		}
		if (pHover) {
			pHover->m_bHover = TRUE;
			CRect rcHov = pHover->GetRect();
			rcInv.UnionRect(rcInv, rcHov);
		}
		m_pHoverItem = pHover;

		if (!rcInv.IsRectEmpty()) {
			rcInv.OffsetRect(m_nScrollPosX, m_nScrollPosY);
			rcInv.InflateRect(2, 2);
			InvalidateRect(rcInv);
		}
	}
	
	if ((nFlags & MK_LBUTTON) && (m_arrSelItems.GetSize() > 0 || m_pSelectItem))
	{
		int dx = abs(point.x - m_ptLbtnDown.x);
		int dy = abs(point.y - m_ptLbtnDown.y);
		if (dx >= 8 || dy >= 8) {
			if (m_arrSelItems.GetSize() == 0 && m_pSelectItem != m_pEditItem) {
				m_arrSelItems.Add(m_pSelectItem);
			}
			m_nInsertAtTopOrBottom = 0;
			m_pDropTarget = pHover; 
			if (!m_pDropTarget) {
				CRect rcTop = m_pRoot->GetRect();
				rcTop.OffsetRect(m_nScrollPosX, m_nScrollPosY);
				if (rcTop.top >= point.y) {
					m_nInsertAtTopOrBottom = 1;
				}
				else {
					CTreeItem* pInsertAfter = NULL;
					CTreeItem* pTail = m_pRoot;
					while (pTail) {
						CRect rc = pTail->GetRect();
						rc.OffsetRect(m_nScrollPosX, m_nScrollPosY);
						if (rc.top > point.y) {
							if (NULL == pInsertAfter) {
								pInsertAfter = pTail;
							}
						}
						if (NULL == pTail->GetNextSpling()) {
							if (rc.bottom <= point.y) {
								m_nInsertAtTopOrBottom = 2;
								m_pDropTarget = pTail;
							}

							break;
						}
						pTail = pTail->GetNextSpling();
					}
					if (m_nInsertAtTopOrBottom == 0 && pInsertAfter) {
						m_pDropTarget = pInsertAfter;
					}
				}
			}

			if (!m_bDragging) {
				BuildDragingBmp();
			}

			m_bDragging = TRUE;
			
			SetCapture();

			Invalidate(FALSE);
		}
		
	}
	
	CWnd::OnMouseMove(nFlags, point);
}

void CAmdEdt_TreeCtrl2::OnMouseLeave()
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	if (m_pHoverItem) {
		CRect rcHover = m_pHoverItem->GetRect();
		rcHover.OffsetRect(m_nScrollPosX, m_nScrollPosY);
		m_pHoverItem->m_bHover = FALSE;
		m_pHoverItem = NULL;
		InvalidateRect(rcHover);
	}

}

void CAmdEdt_TreeCtrl2::BuildDragingBmp()
{
	CTreeItem* pSel = m_pSelectItem;
	if (m_arrSelItems.GetSize() > 0) {
		pSel = m_arrSelItems[0];
	}
	if (!pSel) {
		return;
	}

	
	CRect rcItem = pSel->GetRect();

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

	pSel->DrawItemStatic(&memDC);

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	
	memDC.DeleteDC();
	ReleaseDC(pDC);
	
	
}
void CAmdEdt_TreeCtrl2::DrawDragingState(CDC* pDC)
{
	if (!m_bDragging) {
		return;
	}
	if (!m_pDragBmp) {
		return;
	}
	
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CTreeItem* pSel = m_pSelectItem;
	if (m_arrSelItems.GetSize() > 0) {
		pSel = m_arrSelItems[0];
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	int nLineW = 4;
	BOOL bInsertAtTop = (m_pDropTarget == NULL && m_nInsertAtTopOrBottom==1);
	if (bInsertAtTop) {
		CRect rcTop = m_pRoot->GetRect();
		rcTop.OffsetRect(m_nScrollPosX, m_nScrollPosY);
		int y = rcTop.top - nLineW / 2;

		CSkinMgr::DrawLine(g, pSkinMgr->m_clrMultiDlgItemMovingBg, nLineW,
			rcTop.left, y, rcClient.right-12, y);
	}
	else {
		CRect rcTo = m_pDropTarget->GetRect();
		rcTo.OffsetRect(m_nScrollPosX, m_nScrollPosY);
		CRect rcMid(rcTo.left, rcTo.bottom,
			rcTo.right, rcTo.bottom);

		int y = rcMid.top + rcMid.Height() / 2 - nLineW / 2;

		CSkinMgr::DrawLine(g, pSkinMgr->m_clrMultiDlgItemMovingBg, nLineW,
			rcMid.left, y, rcMid.right, y);
	}


	
	if (pSel) {
		CRect rcItem = pSel->GetRect();
		rcItem.OffsetRect(m_nScrollPosX, m_nScrollPosY);
		if (m_pDragBmp) {
			int dx = m_ptCurMoving.x - m_ptLbtnDown.x;
			int dy = m_ptCurMoving.y - m_ptLbtnDown.y;
		
		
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
void CAmdEdt_TreeCtrl2::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CTreeItem* pItem = HitTest(m_pRoot, point);

	

	CWnd::OnLButtonDblClk(nFlags, point);
}

void CAmdEdt_TreeCtrl2::OnRButtonDown(UINT nFlags, CPoint point)
{
	m_pRClickedItem = HitTest(m_pRoot, point);
	if (m_pRClickedItem) {
		CAmdEdt_Menu m(this, IDR_MENU_EDITCATALOGITEM);
		m.SetMinWidth(200);
		
		m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);

		CPoint pt = point;
		this->ClientToScreen(&pt);
		UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
			pt.x, pt.y, this);

		if (uCmd > 0) {
			this->SendMessage(WM_COMMAND, uCmd);
		}
	}
	else {
		OnEndEditNode(0,0);
	}
	

}

void CAmdEdt_TreeCtrl2::OnRButtonUp(UINT nFlags, CPoint point)
{

}


void CAmdEdt_TreeCtrl2::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	














	if (nChar == VK_DELETE) DeleteSelectedItems();
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}



void CAmdEdt_TreeCtrl2::OnTimer(UINT_PTR nIDEvent)
{

	CWnd::OnTimer(nIDEvent);
}

BOOL CAmdEdt_TreeCtrl2::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	int nOld = m_nScrollPosY;
	m_nScrollPosY += zDelta / WHEEL_DELTA * SCROLL_STEP;
	CRect rcClient;
	GetClientRect(&rcClient);
	int nMax = max(m_nScrollPosY, rcClient.Height()- m_nTotalHeight);
	m_nScrollPosY = min(0, nMax);
	UpdateScrollBar();
	Invalidate();

	int dy = m_nScrollPosY - nOld;
	if (m_pEdit) {
		CRect rc;
		m_pEdit->GetWindowRect(&rc);
		ScreenToClient(&rc);
		rc.OffsetRect(0, dy);
		m_pEdit->MoveWindow(rc);
	}
	return TRUE;
}



















void CAmdEdt_TreeCtrl2::UpdateScrollBar()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	
	































	if (rcClient.Height() >= m_nTotalHeight)
	{
		if (m_pVScrollBar) {
			CRect rcV = m_pVScrollBar->GetRect();
			delete m_pVScrollBar;
			m_pVScrollBar = NULL;

			if (m_pHScrollBar) {
				CRect rvH = m_pHScrollBar->GetRect();
				rvH.right += rcV.Width() + 1;
				m_pHScrollBar->SetRect(rvH);
			}
		}

	}
	else
	{

		CRect rcScroll;
		if (!m_pVScrollBar) {
			m_pVScrollBar = new CAmdEdt_ScrollBar(this, SB_VERT);

		}
		CRect rcClient;
		GetClientRect(rcClient);
		rcScroll = rcClient;
		rcScroll.left = rcScroll.right - 12;
		m_pVScrollBar->SetRect(rcScroll);
		m_pVScrollBar->SetScrollInfo(0, m_nTotalHeight, rcClient.bottom + 1);
		m_pVScrollBar->SetScrollPos(-m_nScrollPosY);
		if (m_pHScrollBar) {
			CRect rcH = m_pHScrollBar->GetRect();
			rcH.right -= rcScroll.Width() - 1;
			m_pHScrollBar->SetRect(rcH);
			InvalidateRect(&rcH);
		}
		InvalidateRect(&rcScroll);
	}
}
void CAmdEdt_TreeCtrl2::ExpandItem(CTreeItem* pItem)
{
	if (!pItem) {
		return;
	}
	CTreeItem* pStart = pItem;
	while (pStart->m_pParent) {
		pStart = pStart->m_pParent;
	}
	CRect rcParent = pStart->GetRect();
	int nTop = rcParent.top;
	Layout(pStart, nTop);

	Invalidate();
}

CTreeItem* CAmdEdt_TreeCtrl2::HitTest(CTreeItem* pNode, CPoint point)
{
	if (!pNode) {
		return NULL;
	}
	CTreeItem* p = pNode;
	while (p) {
		CRect rc = p->GetRect();
		rc.OffsetRect(m_nScrollPosX, m_nScrollPosY);
		if (rc.PtInRect(point)) {
			return p;
		}
		if (p->HasChildren() && p->IsExpanded()) {
			CTreeItem* pChild = p->GetFirstChild();
			CTreeItem* pFind = HitTest(pChild, point);
			if (pFind) {
				return pFind;
			}
		}
		p = p->GetNextSpling();
	}
	return NULL;
}

void CAmdEdt_TreeCtrl2::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CRect rcClient;
	GetClientRect(&rcClient);

	unsigned nOldPosY = m_nScrollPosY;
	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:
		m_nScrollPosY -= SCROLL_STEP;

		break;
	case SB_LINEUP:
		m_nScrollPosY += SCROLL_STEP;

		break;
	case SB_PAGEDOWN:
		m_nScrollPosY -= rcClient.Height();

		break;
	case SB_PAGEUP:
		m_nScrollPosY += rcClient.Height();

		break;
	case SB_BOTTOM:
		break;

	case SB_TOP:

		m_nScrollPosY = 0;
		break;
	case SB_THUMBTRACK:
	{
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_nScrollPosY = -nPos;
		long dy = abs(long(nPos - nOldPosY));
		if (dy <= 5) {
			bUpdateView = FALSE;
		}
		else {
			bUpdateView = TRUE;
		}
		break;
	}
	case SB_THUMBPOSITION:
	{
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_nScrollPosY = -nPos;

		break;
	}
	default:
		break;
	}

	int nMax = max(m_nScrollPosY, rcClient.Height() - m_nTotalHeight);
	m_nScrollPosY = min(0, nMax);
	if (nOldPosY == m_nScrollPosY)
		return;
	UpdateScrollBar();
	Invalidate();
	UpdateWindow();
}
