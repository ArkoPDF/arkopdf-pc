#include "pch.h"
#include "maintoolbar.h"
#include "../redact/redact_menu.h"
#include "../sign_digital/sign_menu.h"
#include "../resource.h"
#include "../SkinMgr/SkinMgr.h"
#include "../MainFrm.h"
#include "../pdfview.h"   
#include "../Amd_Language.h"
#include "../AuthCpp/CUiConfigState.h"
#include "../Plugin/plugin_ui.h"   
#include "customtoolbar.h"          
#include "../widgets/soft_shadow.h" 












static int _AmdToolGroupCount()
{
	return 7 + amdui::CountPluginToolGroups() + 1;
}

CMainToolbar::CMainToolbar() noexcept 
{
	
	m_arrToolGroups.SetSize(_AmdToolGroupCount());
	int n = m_arrToolGroups.GetSize();
	for (int i = 0; i < n; i++) {
		m_arrToolGroups.SetAt(i, NULL);
	}
	m_iGroup = -1;
	m_uStatus = 0;
	m_pRedactMenu = NULL;
	m_pSignatureMenu = NULL;
	m_pShadow = NULL;
}
CMainToolbar::~CMainToolbar()
{
	
	m_pShadow = NULL;
	if (m_pSignatureMenu) {
		if (m_pSignatureMenu->GetSafeHwnd()) m_pSignatureMenu->DestroyWindow();
		delete m_pSignatureMenu;
		m_pSignatureMenu = NULL;
	}
	if (m_pRedactMenu) {
		if (m_pRedactMenu->GetSafeHwnd()) m_pRedactMenu->DestroyWindow();
		delete m_pRedactMenu;
		m_pRedactMenu = NULL;
	m_pSignatureMenu = NULL;
	}
}
BEGIN_MESSAGE_MAP(CMainToolbar, CWnd)
	
	ON_WM_DESTROY()
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_SHOWWINDOW()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CMainToolbar::OnThemeChanged)
END_MESSAGE_MAP()

LRESULT CMainToolbar::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM)
{
	







	SyncShadow();
	if (m_iGroup < 0 || m_iGroup >= _AmdToolGroupCount()) {
		return 0L;
	}
	CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
	if (pGroup) {
		int nBtns = pGroup->GetBtnCount();
		for (int j = 0; j < nBtns; j++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(j);
			if (pBtn) {
				pBtn->DoUpdate();
				

















			}
		}

	}

	return 0L;
}
void CMainToolbar::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}









void CMainToolbar::CalcSize(int&w, int& h) {
	if (m_iGroup < 0 || m_iGroup >= _AmdToolGroupCount()) {
		return;
	}
	CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
	if (NULL == pGroup) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	int nMarginH = pSkinMgr->GetMainToolBarMarginH();
	int nMarginV = pSkinMgr->GetMainToolBarMarginV();
	int nBtnWidth = pSkinMgr->GetMainToolBtnWidth();
	

















	CPoint pt(nMarginH, nMarginV);
	pGroup->SetStartPos(pt, TRUE);
	CRect rcGroup = pGroup->GetRect();
	w = rcGroup.Width() + 2 * nMarginH;
	h = rcGroup.Height() + 2 * nMarginV;
}
void CMainToolbar::LayoutBtns()
{
	if (m_iGroup < 0 || m_iGroup >= _AmdToolGroupCount()) {
		return;
	}
	CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
	if (NULL == pGroup) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	int nMarginH = pSkinMgr->GetMainToolBarMarginH();
	int nMarginV = pSkinMgr->GetMainToolBarMarginV();
	int nBtnWidth = pSkinMgr->GetMainToolBtnWidth();
	CPoint pt(nMarginH, nMarginV);
	
	pGroup->SetStartPos(pt, TRUE);

	
	RemoveToolTip(m_iGroup);
	UpdateToolTip(m_iGroup);
}

void CMainToolbar::RefreshTheme()
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pSkinMgr == NULL) {
		return;
	}
	
	m_TipInfo.m_clrFill = pSkinMgr->m_clrTabHov.ToCOLORREF();
	m_TipInfo.m_clrBorder = pSkinMgr->m_clrDlgBlockBorder.ToCOLORREF();
	m_TipInfo.m_clrText = pSkinMgr->m_clrText61.ToCOLORREF();
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.SetParams(&m_TipInfo);
	}
	
	
	for (int g = 0; g < m_arrToolGroups.GetSize(); g++) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[g];
		if (pGroup == NULL) {
			continue;
		}
		int nBtns = pGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i);
			if (pBtn == NULL) {
				continue;
			}
			pBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
			pBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
			pBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
			pBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
			pBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		}
	}
	InvalidateRect(NULL, FALSE);
	UpdateWindow();
	SyncShadow();   
}

void CMainToolbar::OnMove(int , int )
{
	SyncShadow();
}

void CMainToolbar::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	SyncShadow();
}



void CMainToolbar::SyncShadow()
{
	if (GetSafeHwnd() == NULL) {
		return;
	}
	
	if (!softshadow::IsBarInActiveDoc(GetSafeHwnd())) {
		return;
	}
	CWnd* pParentView = GetParent();
	







	
	
	if (pParentView != NULL && softshadow::IsViewShadowHost(pParentView->GetSafeHwnd())) {
		
		if (m_pShadow != NULL) {
			m_pShadow->ForceOff();
		}
		softshadow::RegisterViewBarShadow(pParentView->GetSafeHwnd(), GetSafeHwnd(),
		                                  softshadow::ViewBarShadowStyle_Bar, 5.0f);
		return;
	}
	if (m_pShadow == NULL) {
		const int nRole = softshadow::ShadowRole_NavToolbar;
		m_pShadow = softshadow::SharedShadow(nRole);
	}
	m_pShadow->SetBarWindow(GetSafeHwnd());

	CRect rcBar;
	GetWindowRect(&rcBar);
	CWnd* pParent = GetParent();
	
	m_pShadow->SetStyle(softshadow::BarStyle(5.0f,
		CSkinMgr::Get()->m_clrMainToolBarBg, CSkinMgr::Get()->m_clrMainToolBarBorder));
	
	if (!m_pShadow->EnsureCreated(AfxGetMainWnd())) {
		return;
	}
	
	
	CRect rcClip;
	const BOOL bHasClip = (pParent != NULL && pParent->GetSafeHwnd() != NULL);
	if (bHasClip) {
		pParent->GetClientRect(&rcClip);
		pParent->ClientToScreen(&rcClip);
	}

	if (!IsWindowVisible()) {
		
		
		m_pShadow->Follow(rcBar, FALSE, bHasClip ? &rcClip : NULL);
		return;
	}
	if (!m_pShadow->EnsureCreated(AfxGetMainWnd())) {
		return;
	}
	m_pShadow->Follow(rcBar, TRUE, bHasClip ? &rcClip : NULL);
}

void CMainToolbar::HideShadow()
{
	if (m_pShadow != NULL) {
		m_pShadow->ForceOff();
	}
	
	softshadow::UnregisterViewBarShadow(GetSafeHwnd());
}

void CMainToolbar::ShowShadow()
{
	SyncShadow();
}

LRESULT CMainToolbar::OnThemeChanged(WPARAM , LPARAM )
{
	RefreshTheme();
	return 0;
}


















struct _SpaceFitItem {
	UINT uID;
	BOOL bCheck;   
};

struct _SpaceFitOrder {
	int                  nGroup;
	const _SpaceFitItem* pItems;
	int                  nCount;
};






static const _SpaceFitItem g_SpaceFitOrder_Read[] = {
	{ ID_MBTN_VIEW_TRANSDOC,        TRUE  },
	{ ID_MBTN_VIEW_CROSS_READING,   TRUE  },
	{ ID_MBTN_VIEW_ROTATE_RIGHTR,   TRUE  },
	{ ID_MBTN_VIEW_ROTATE_LEFT,     TRUE  },
	{ ID_MBTN_VIEW_ZOOMIN,          TRUE  },
	{ ID_MBTN_VIEW_ZOOMOUT,         TRUE  },
	{ ID_MBTN_VIEW_SHOWMODE,        TRUE  },
	{ ID_MBTN_VIEW_AI_ASSISTANT,    TRUE  },
	{ ID_MBTN_VIEW_HAND,            TRUE  },
};






static const _SpaceFitItem g_SpaceFitOrder_Edit[] = {
	{ ID_MBTN_VIEW_SHOWMODE,        TRUE  },
	{ ID_MBTN_VIEW_ZOOMOUT,         TRUE  },
	{ ID_MBTN_VIEW_ZOOMIN,          TRUE  },
	
	{ ID_MBTN_EDIT_WATERMARK,       FALSE },
	{ ID_MBTN_PAGES_BACKGROUND,     FALSE },
	{ ID_MBTN_EDIT_HEADERFOOTER,    FALSE },
	{ ID_MBTN_PAGES_BATSECODE,      TRUE  },
	{ ID_MBTN_PAGES_CLIP,           TRUE  },
	{ ID_MBTN_EDIT_LINK,            TRUE  },
	{ ID_MBTN_EDIT_ADDIMG,          TRUE  },
	{ ID_MBTN_EDIT_ADDTEXT,         TRUE  },
	{ ID_MBTN_EDIT_EDITTEXT,        TRUE  },
	{ ID_MBTN_VIEW_AI_ASSISTANT,    TRUE  },
	{ ID_MBTN_VIEW_HAND,            TRUE  },
};




static const _SpaceFitOrder g_arrSpaceFitOrders[] = {
	{ 0, g_SpaceFitOrder_Read, _countof(g_SpaceFitOrder_Read) },
	{ 1, g_SpaceFitOrder_Edit, _countof(g_SpaceFitOrder_Edit) },
};

BOOL CMainToolbar::ApplySpaceFit(int nAvailWidth)
{
	if (m_iGroup < 0 || m_iGroup >= _AmdToolGroupCount()) {
		return FALSE;
	}
	CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
	if (NULL == pGroup) {
		return FALSE;
	}
	
	
	if (nAvailWidth <= 0) {
		return FALSE;
	}

	m_arrSpaceHiddenIDs.RemoveAll();

	
	
	
	
	
	
	
	
	
	
	
	pGroup->ApplyHidden(CUiConfigState::Names(), NULL);

	int w = 0, h = 0;
	CalcSize(w, h);
	if (w <= nAvailWidth) {
		return FALSE;   
	}

	
	const _SpaceFitItem* pItems = NULL;
	int nItems = 0;
	for (int i = 0; i < _countof(g_arrSpaceFitOrders); i++) {
		if (g_arrSpaceFitOrders[i].nGroup == m_iGroup) {
			pItems = g_arrSpaceFitOrders[i].pItems;
			nItems = g_arrSpaceFitOrders[i].nCount;
			break;
		}
	}

	BOOL bChanged = FALSE;

	if (pItems != NULL) {
		for (int k = 0; k < nItems; k++) {
			CAmdEdt_MainToolBtn* pBtn = GetBtnByCmdID((int)pItems[k].uID);
			
			if (pBtn == NULL || !pBtn->IsVisible()) {
				continue;
			}
			pBtn->SetVisible(FALSE);
			m_arrSpaceHiddenIDs.Add(pItems[k].uID);
			bChanged = TRUE;
			
			
			if (pItems[k].bCheck) {
				CalcSize(w, h);
				if (w <= nAvailWidth) {
					break;
				}
			}
		}
	}
	else {
		




		UINT arrIDs[256];
		int nIDs = 0;
		const int nBtns = pGroup->GetBtnCount();
		for (int i = 0; i < nBtns && nIDs < 256; i++) {
			CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(i);
			if (pBtn == NULL || pBtn->IsSep() || !pBtn->IsVisible()) {
				continue;
			}
			arrIDs[nIDs++] = (UINT)pBtn->GetCmdID();
		}
		for (int k = nIDs - 1; k >= 0; k--) {
			CAmdEdt_MainToolBtn* pBtn = GetBtnByCmdID((int)arrIDs[k]);
			if (pBtn == NULL || !pBtn->IsVisible()) {
				continue;
			}
			pBtn->SetVisible(FALSE);
			m_arrSpaceHiddenIDs.Add(arrIDs[k]);
			bChanged = TRUE;
			CalcSize(w, h);
			if (w <= nAvailWidth) {
				break;
			}
		}
	}

	if (bChanged) {
		
		
		pGroup->CleanupSeparators();
		LayoutBtns();
	}
	return bChanged;
}

void CMainToolbar::SetBtnBmps(int cmdID, IPDF_DIBitmap* pNormal, IPDF_DIBitmap* pSelBmp)
{
	CAmdEdt_MainToolBtn* pBtn = GetBtnByCmdID(cmdID);
	if (NULL == pBtn) {
		return;
	}
	
	
	if (pBtn->GetNormalBmp() == pNormal) {
		return;
	}
	pBtn->SetBmps(pNormal, NULL, pSelBmp);
	CRect rcBtn;
	pBtn->GetRect(&rcBtn);
	rcBtn.InflateRect(2, 2);
	InvalidateRect(rcBtn);
}
BOOL CMainToolbar::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CMainToolbar::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	
	
	
	
	
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(),
		CSkinMgr::Get()->m_clrMainToolBarBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcBorder = rcClient;
	rcBorder.bottom -= 1;
	rcBorder.right -= 1;
	CSkinMgr::DrawRoundRect(g, rcBorder, 10, 1,
		pSkinMgr->m_clrMainToolBarBorder, TRUE, pSkinMgr->m_clrMainToolBarBg);

	
	if (m_iGroup >= 0 && m_iGroup < _AmdToolGroupCount()) {
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		pWinDC->Attach(memDC.GetSafeHdc());
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
		if (pGroup) {
			pGroup->DrawBtns(g, &memDC, pWinDC);
		}
		pWinDC->Release();
	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();

	
	
	
	
	CWnd* pParent = GetParent();
	
	if (pParent == NULL || !softshadow::IsViewShadowHost(pParent->GetSafeHwnd())) {
		SyncShadow();
	}
}



































void CMainToolbar::OnDestroy()
{
	CWnd::OnDestroy();
	
	
}

BOOL CMainToolbar::PreTranslateMessage(MSG* pMsg)
{
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.RelayEvent(pMsg);
	}

	
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CWnd::PreTranslateMessage(pMsg);
}

void CMainToolbar::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx <= 0 || cy <= 0) {
		return;
	}
	







	CRgn rgn;
	rgn.CreateRoundRectRgn(0, 0, cx, cy, 10, 10);
	SetWindowRgn((HRGN)rgn.Detach(), TRUE);
	LayoutBtns();
	SyncShadow();
}






















int CMainToolbar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	
	










	

	m_TipCtrl.Create(this);
	
	m_TipInfo.m_bDrawDescription = TRUE;


	m_TipInfo.m_bDrawIcon = FALSE;

	m_TipInfo.m_bBoldLabel = TRUE;
	m_TipInfo.m_bRoundedCorners = TRUE;
	m_TipInfo.m_clrFill = CSkinMgr::Get()->m_clrTabHov.ToCOLORREF();
	
	m_TipInfo.m_clrBorder = CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF();
	m_TipInfo.m_clrText = CSkinMgr::Get()->m_clrText61.ToCOLORREF();
	
	m_TipCtrl.SetParams(&m_TipInfo);

	return 0;
}

struct _MainToolGroupBtn2 {
	int uCmdID;
	int uTitleID;
	UINT uTipID;
	UINT bmpID;
	UINT bmpSelID;
	UINT bmpColdID;
};

static _MainToolGroupBtn2 g_ReadSubGroup[] = {
	{ID_MBTN_VIEW_SHOWMODE, 0, IDS_MBTN_VIEW_SHOWMODE_TIP, ICON_MAINTOOLS_READ_CONTINUE,0,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_VIEW_HAND, 0, IDS_MBTN_VIEW_HAND_TIP, ICON_MAINTOOLS_READ_HANDTOOL,ICON_MAINTOOLS_READ_HANDTOOL_SEL,0},
	{ID_MBTN_VIEW_ZOOMOUT, 0, IDS_MBTN_VIEW_ZOOMOUT_TIP, ICON_MAINTOOLS_READ_ZOOMOUT,0,ICON_MAINTOOLS_READ_ZOOMOUT_COLD},
	{ID_MBTN_VIEW_ZOOMIN, 0, IDS_MBTN_VIEW_ZOOMIN_TIP, ICON_MAINTOOLS_READ_ZOOMIN,0,ICON_MAINTOOLS_READ_ZOOMIN_COLD},
	{ID_MBTN_VIEW_ROTATE_LEFT, 0, IDS_MBTN_VIEW_ROTATE_LEFT_TIP, ICON_MAINTOOLS_READ_ROTATELEFT,0,0},
	{ID_MBTN_VIEW_ROTATE_RIGHTR, 0, IDS_MBTN_VIEW_ROTATE_RIGHT_TIP,ICON_MAINTOOLS_READ_ROTATERIGHT,0,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_VIEW_CROSS_READING, 0, IDS_MBTN_VIEW_CROSS_READING_TIP, ICON_MAINTOOLS_READ_CROSSREAD,0,0},
	{ID_MBTN_VIEW_TRANSDOC, 0, IDS_MBTN_VIEW_TRANSDOC_TIP, ICON_MAINTOOLS_READ_TRANCDOC,0,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_VIEW_AI_ASSISTANT, IDS_MBTN_VIEW_AI_ASSISTANT_TITLE, IDS_MBTN_VIEW_AI_ASSISTANT_TIP, ICON_MAINTOOLS_READ_AI,0,0}
};

void CMainToolbar::LoadReadTools(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadReadBarIcons();
	pSkinMgr->LoadReadBarSelIcons();
	int nBtns = sizeof(g_ReadSubGroup) / sizeof(_MainToolGroupBtn2);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_ReadSubGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ReadSubGroup[i].uTitleID);
		}
		CString csTip;
		if (g_ReadSubGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ReadSubGroup[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pSubBtn = new CAmdEdt_MainToolBtn;
		pSubBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
		pSubBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
		pSubBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
		pSubBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pSubBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		pSubBtn->SetBmps(pSkinMgr->GetReadBarIcon(g_ReadSubGroup[i].bmpID), 
			pSkinMgr->GetReadBarIcon(g_ReadSubGroup[i].bmpColdID),
			pSkinMgr->GetReadBarSelIcon(g_ReadSubGroup[i].bmpSelID));
		pSubBtn->UseBkg(TRUE, TRUE);

		pSubBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this->GetParent(), L"", g_ReadSubGroup[i].uCmdID);
		if (g_ReadSubGroup[i].uCmdID == ID_MBTN_SEP) {
			pSubBtn->SetSep(TRUE);
		}
		
		pSubBtn->ShowTitle(FALSE);
		if (ID_MBTN_VIEW_SHOWMODE == g_ReadSubGroup[i].uCmdID) {
			
			pSubBtn->SetShowDropArrow(TRUE);
		}
		else if (ID_MBTN_VIEW_AI_ASSISTANT == g_ReadSubGroup[i].uCmdID) {
		
		
		
			pSubBtn->SetShowDropArrow(TRUE);
		}
		pSubBtn->m_bShowMenuInMainFrame = FALSE;
		pSubBtn->m_bShowMenuInTitleBar = FALSE;
		pSubBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
			pSkinMgr->GetMainToolIconWidth());
		pGroup->AddBtn(pSubBtn, g_ReadSubGroup[i].uCmdID);
	}
}

static _MainToolGroupBtn2 g_EditSubGroup[] = {
	{ID_MBTN_VIEW_SHOWMODE, 0, IDS_MBTN_VIEW_SHOWMODE_TIP, ICON_MAINTOOLS_READ_CONTINUE,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_VIEW_HAND, 0, IDS_MBTN_VIEW_HAND_TIP, ICON_MAINTOOLS_READ_HANDTOOL,ICON_MAINTOOLS_READ_HANDTOOL_SEL,0},
	{ID_MBTN_VIEW_ZOOMOUT, 0, IDS_MBTN_VIEW_ZOOMOUT_TIP, ICON_MAINTOOLS_READ_ZOOMOUT,0,ICON_MAINTOOLS_READ_ZOOMOUT_COLD},
	{ID_MBTN_VIEW_ZOOMIN, 0, IDS_MBTN_VIEW_ZOOMIN_TIP, ICON_MAINTOOLS_READ_ZOOMIN,0,ICON_MAINTOOLS_READ_ZOOMIN_COLD},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_EDIT_EDITTEXT, 0, IDS_TIP_MBTN_EDIT_EDITTEXT, ICON_MAINTOOLS_EDIT_EDITALL,ICON_MAINTOOLS_EDIT_EDITALL_SEL,0},
	{ID_MBTN_EDIT_ADDTEXT, 0, IDS_TIP_MBTN_EDIT_ADDTEXT, ICON_MAINTOOLS_EDIT_ADDTEXT,ICON_MAINTOOLS_EDIT_ADDTEXT_SEL,0},
	{ID_MBTN_EDIT_ADDIMG, 0, IDS_TIP_MBTN_EDIT_ADDIMG, ICON_MAINTOOLS_EDIT_ADDIMG,ICON_MAINTOOLS_EDIT_ADDIMG_SEL,0},
	{ID_MBTN_EDIT_LINK, 0, IDS_TIP_MBTN_EDIT_ADDLINK, ICON_MAINTOOLS_EDIT_LINK,ICON_MAINTOOLS_EDIT_LINK_SEL,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_EDIT_WATERMARK, IDS_MBTN_EDIT_WATERMARK, IDS_TIP_MBTN_EDIT_ADDWATERMARK, ICON_MAINTOOLS_EDIT_WM,ICON_MAINTOOLS_EDIT_WM_SEL,0},
	{ID_MBTN_PAGES_BACKGROUND, IDS_MBTN_PAGES_BACKGROUND, IDS_TIP_MBTN_EDIT_ADDBACKGROUND, ICON_MAINTOOLS_EDIT_BG,ICON_MAINTOOLS_EDIT_BG_SEL,0},
	{ID_MBTN_EDIT_HEADERFOOTER, IDS_MBTN_EDIT_HEADERFOOTER, IDS_TIP_MBTN_EDIT_HEADERFOOTER,ICON_MAINTOOLS_EDIT_HF,ICON_MAINTOOLS_EDIT_HF_SEL,0},
	{ID_MBTN_PAGES_BATSECODE, IDS_MBTN_PAGES_BATSECODE, IDS_TIP_MBTN_EDIT_BATES, ICON_MAINTOOLS_EDIT_BATES,ICON_MAINTOOLS_EDIT_BATES_SEL,0},
	{ID_MBTN_SEP,0,0,0,0,0},
	{ID_MBTN_PAGES_CLIP, 0, IDS_TIP_MBTN_PAGES_CROP, ICON_MAINTOOLS_EDIT_CROP,ICON_MAINTOOLS_EDIT_CROP_SEL,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_VIEW_AI_ASSISTANT, IDS_MBTN_VIEW_AI_ASSISTANT_TITLE, IDS_MBTN_VIEW_AI_ASSISTANT_TIP, ICON_MAINTOOLS_READ_AI,0,0}
};
void CMainToolbar::LoadEditTools(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadEditBarIcons();
	pSkinMgr->LoadEditBarSelIcons();
	
	int nBtns = sizeof(g_EditSubGroup) / sizeof(_MainToolGroupBtn2);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_EditSubGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_EditSubGroup[i].uTitleID);
		}
		CString csTip;
		if (g_EditSubGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_EditSubGroup[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pSubBtn = new CAmdEdt_MainToolBtn;
		pSubBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
		pSubBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
		pSubBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
		pSubBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pSubBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		if (i <= 4 || ID_MBTN_VIEW_AI_ASSISTANT == g_EditSubGroup[i].uCmdID) {
			pSubBtn->SetBmps(pSkinMgr->GetReadBarIcon(g_EditSubGroup[i].bmpID),
				pSkinMgr->GetReadBarIcon(g_EditSubGroup[i].bmpColdID),
				pSkinMgr->GetReadBarSelIcon(g_EditSubGroup[i].bmpSelID));
			
		}
		else {
			pSubBtn->SetBmps(pSkinMgr->GetEditBarIcon(g_EditSubGroup[i].bmpID), NULL,
				pSkinMgr->GetEditBarSelIcon(g_EditSubGroup[i].bmpSelID));
		}
		
		pSubBtn->UseBkg(TRUE, TRUE);
		pSubBtn->ShowTitle(FALSE);
		
		pSubBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this->GetParent(), L"", g_EditSubGroup[i].uCmdID);
		if (g_EditSubGroup[i].uCmdID == ID_MBTN_SEP) {
			pSubBtn->SetSep(TRUE);
		}
		if (ID_MBTN_VIEW_SHOWMODE == g_EditSubGroup[i].uCmdID) {
			
			pSubBtn->SetShowDropArrow(TRUE);

		}
		if (ID_MBTN_EDIT_WATERMARK == g_EditSubGroup[i].uCmdID) {
		
			pSubBtn->SetShowDropArrow(TRUE);
			
		}
		else if (ID_MBTN_PAGES_BACKGROUND == g_EditSubGroup[i].uCmdID) {
		
			pSubBtn->SetShowDropArrow(TRUE);
		}
		else if (ID_MBTN_EDIT_HEADERFOOTER == g_EditSubGroup[i].uCmdID) {
		
			pSubBtn->SetShowDropArrow(TRUE);
		}
		else if (ID_MBTN_PAGES_BATSECODE == g_EditSubGroup[i].uCmdID) {
		
			pSubBtn->SetShowDropArrow(TRUE);
		}
		else if (ID_MBTN_VIEW_AI_ASSISTANT == g_EditSubGroup[i].uCmdID) {

			
			
			pSubBtn->SetShowDropArrow(TRUE);
		}
		pSubBtn->m_bShowMenuInMainFrame = FALSE;
		pSubBtn->m_bShowMenuInTitleBar = FALSE;
		pSubBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
			pSkinMgr->GetMainToolIconWidth());
		
		pGroup->AddBtn(pSubBtn, g_EditSubGroup[i].uCmdID);
	}
	
}

static _MainToolGroupBtn2 g_PagesGroup[] = {
	{ID_MBTN_PAGES_INSERT, IDS_MBTN_PAGES_INSERT, IDS_TIP_MBTN_PAGES_INSERTPAGE, ICON_MAINTOOLS_ORGNZ_INSERT,0,0},
	{ID_MBTN_PAGES_BLANKPAGE, IDS_MBTN_PAGES_BLANKPAGE, IDS_TIP_MBTN_PAGES_BLANKPAGE, ICON_MAINTOOLS_ORGNZ_BLANK,0,0},
	{ID_MBTN_PAGES_EXTRACT, IDS_MBTN_PAGES_EXTRACT, IDS_TIP_MBTN_PAGES_EXTRACT,ICON_MAINTOOLS_ORGNZ_EXTRACT,0,0},
	{ID_MBTN_PAGES_REPLACE, IDS_MBTN_PAGES_REPLACE,IDS_TIP_MBTN_PAGES_REPLACE,ICON_MAINTOOLS_ORGNZ_REPLACE,0,0},
	{ID_MBTN_PAGES_SPLIT, IDS_MBTN_PAGES_SPLIT, IDS_TIP_MBTN_PAGES_SPLIT, ICON_MAINTOOLS_ORGNZ_SPLIT,0,0},
	

	{ID_MBTN_SEP, 0, 0, 0,0,0},
	{ID_MBTN_PAEGS_ROTATELEFT, 0, IDS_TIP_MBTN_PAGES_ROTATE_LEFT, ICON_MAINTOOLS_ORGNZ_ROTATELEFT,0,0},
	{ID_MBTN_PAGES_ROTATE, 0, IDS_TIP_MBTN_PAGES_ROTATE_RIGHT, ICON_MAINTOOLS_ORGNZ_ROTATERIGHT,0,0},
	{ID_MBTN_PAGES_DELETE, 0, IDS_TIP_MBTN_PAGES_DELETE, ICON_MAINTOOLS_ORGNZ_DELETE,0,0},



};
void CMainToolbar::LoadPagesTools(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadOrganizeBarIcons();
	int nBtns = sizeof(g_PagesGroup) / sizeof(_MainToolGroupBtn2);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_PagesGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_PagesGroup[i].uTitleID);
		}
		CString csTip;
		if (g_PagesGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_PagesGroup[i].uTipID);
		}
		
		CAmdEdt_MainToolBtn* pSubBtn = new CAmdEdt_MainToolBtn();
		
		if (g_PagesGroup[i].uCmdID == ID_MBTN_SEP) {
			pSubBtn->SetSep(TRUE);
		}
		else {
			pSubBtn->m_bShowMenuInMainFrame = FALSE;
			pSubBtn->m_bShowMenuInTitleBar = FALSE;
			pSubBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
				pSkinMgr->GetMainToolIconWidth());
			pSubBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
			pSubBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
			pSubBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
			pSubBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
			pSubBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
			pSubBtn->UseBkg(TRUE, TRUE);
			pSubBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this->GetParent(), L"", g_PagesGroup[i].uCmdID);

			if (ID_MBTN_VIEW_AI_ASSISTANT == g_PagesGroup[i].uCmdID) {
				pSubBtn->ShowTitle(FALSE);
				
				pSubBtn->SetBmps(pSkinMgr->GetReadBarIcon(g_PagesGroup[i].bmpID),
					pSkinMgr->GetReadBarIcon(g_PagesGroup[i].bmpColdID),
					pSkinMgr->GetReadBarSelIcon(g_PagesGroup[i].bmpSelID));
				pSubBtn->SetShowDropArrow(TRUE);
			}
			else {
				pSubBtn->ShowTitle(FALSE);
				pSubBtn->SetFontStyle(pSkinMgr->m_fMainToolBarFontSize, Gdiplus::FontStyleRegular);

				pSubBtn->SetBmps(pSkinMgr->GetOrganizeBarIcon(g_PagesGroup[i].bmpID), NULL, NULL);
			}
			
		}
		
		
		pGroup->AddBtn(pSubBtn, g_PagesGroup[i].uCmdID);
	}
}

static _MainToolGroupBtn2 g_AnnotGroup[] = {
	{ID_MBTN_SEP,0,0,0,0},
	
	{ID_MBTN_VIEW_HAND, 0, IDS_MBTN_VIEW_HAND_TIP, ICON_MAINTOOLS_READ_HANDTOOL,ICON_MAINTOOLS_READ_HANDTOOL_SEL,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_ANNOT_HILIGHT, 0, IDS_MBTN_ANNOT_HILIGHT, ICON_MAINTOOLS_ANNOT_HILIGHT,ICON_MAINTOOLS_ANNOT_HILIGHT_SEL,0},
	{ID_MBTN_ANNOT_UNDERLINE, 0, IDS_MBTN_ANNOT_UNDERLINE,ICON_MAINTOOLS_ANNOT_UNDERLINE_SEL,ICON_MAINTOOLS_ANNOT_UNDERLINE_SEL,0},
	{ID_MBTN_ANNOT_STRIKEOUT, 0, IDS_MBTN_ANNOT_STRIKEOUT, ICON_MAINTOOLS_ANNOT_STRIKEOUT,ICON_MAINTOOLS_ANNOT_STRIKEOUT_SEL,0},
	
	
	
		
		{ID_MBTN_SEP,0,0,0,0},
		
			
			
			
			
			
			
			
			
			
			
			{ID_MBTN_ANNOT_DRAW, 0, IDS_MBTN_ANNOT_DRAW, ICON_MAINTOOLS_ANNOT_LINE,ICON_MAINTOOLS_ANNOT_LINE_SEL,0},
	
	{ID_MBTN_ANNOT_FREETEXT_GRP, 0, IDS_MBTN_ANNOT_FREETEXT_GRP, ICON_MAINTOOLS_ANNOT_FREETEXT,ICON_MAINTOOLS_ANNOT_FREETEXT_SEL,0},
	{ID_MBTN_ANNOT_MEASURE_GRP, 0, IDS_MBTN_ANNOT_MEASURE_GRP, ICON_MAINTOOLS_ANNOT_MEASURE,ICON_MAINTOOLS_ANNOT_MEASURE_SEL,0},
	{ID_MBTN_ANNOT_STAMP, 0, IDS_MBTN_ANNOT_STAMP, ICON_MAINTOOLS_ANNOT_STAMP,ICON_MAINTOOLS_ANNOT_STAMP_SEL,0},
	{ID_MBTN_ANNOT_MEDIA_GRP, 0, IDS_MBTN_ANNOT_MEDIA_GRP, ICON_MAINTOOLS_ANNOT_MEDIA,ICON_MAINTOOLS_ANNOT_MEDIA_SEL,0},
	
			{ID_MBTN_SEP,0,0,0,0},
			{ID_MBTN_ANNOT_NOTE, 0, IDS_MBTN_ANNOT_NOTE, ICON_MAINTOOLS_ANNOT_STICKENOTE,ICON_MAINTOOLS_ANNOT_STICKENOTE_SEL,0},
			
};





static BOOL _IsReadBarViewBtn(UINT uCmdID)
{
	return uCmdID == ID_MBTN_VIEW_SHOWMODE
		|| uCmdID == ID_MBTN_VIEW_HAND
		|| uCmdID == ID_MBTN_VIEW_ZOOMOUT
		|| uCmdID == ID_MBTN_VIEW_ZOOMIN
		|| uCmdID == ID_MBTN_VIEW_ROTATE_LEFT
		|| uCmdID == ID_MBTN_VIEW_ROTATE_RIGHTR;
}

void CMainToolbar::LoadAnnotTools(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadCommentBarIcons();
	pSkinMgr->LoadCommentBarSelIcons();
	int nBtns = sizeof(g_AnnotGroup) / sizeof(_MainToolGroupBtn2);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_AnnotGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_AnnotGroup[i].uTitleID);
		}
		CString csTip;
		if (g_AnnotGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_AnnotGroup[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pSubBtn = new CAmdEdt_MainToolBtn;
		pSubBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
		pSubBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
		pSubBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
		pSubBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pSubBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		pSubBtn->UseBkg(TRUE, TRUE);
		pSubBtn->ShowTitle(FALSE);
		pSubBtn->SetCanUnCheck(TRUE);
		
		if (g_AnnotGroup[i].uCmdID == ID_MBTN_SEP) {
			pSubBtn->SetSep(TRUE);
		}
		else {
			
			pSubBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this->GetParent(), L"", g_AnnotGroup[i].uCmdID);
			if (_IsReadBarViewBtn(g_AnnotGroup[i].uCmdID) || ID_MBTN_VIEW_AI_ASSISTANT == g_AnnotGroup[i].uCmdID) {
				pSubBtn->SetBmps(pSkinMgr->GetReadBarIcon(g_AnnotGroup[i].bmpID),
					pSkinMgr->GetReadBarIcon(g_AnnotGroup[i].bmpColdID),
					pSkinMgr->GetReadBarSelIcon(g_AnnotGroup[i].bmpSelID));
				if (ID_MBTN_VIEW_SHOWMODE == g_AnnotGroup[i].uCmdID) {
					pSubBtn->SetShowDropArrow(TRUE);
				}
				if (ID_MBTN_VIEW_AI_ASSISTANT == g_AnnotGroup[i].uCmdID) {

					
					
					pSubBtn->SetShowDropArrow(TRUE);
				}
			}
			else {
				if (ID_MBTN_ANNOT_DRAW == g_AnnotGroup[i].uCmdID
					|| ID_MBTN_ANNOT_FREETEXT_GRP == g_AnnotGroup[i].uCmdID
					|| ID_MBTN_ANNOT_MEASURE_GRP == g_AnnotGroup[i].uCmdID
					|| ID_MBTN_ANNOT_MEDIA_GRP == g_AnnotGroup[i].uCmdID
					|| ID_MBTN_ANNOT_STAMP == g_AnnotGroup[i].uCmdID) {   
					



























					pSubBtn->SetCanUnCheck(TRUE);
					pSubBtn->SetShowDropArrow(TRUE);
					pSubBtn->SetSplitBtn(TRUE);
					
					
					
					if (ID_MBTN_ANNOT_FREETEXT_GRP == g_AnnotGroup[i].uCmdID
						|| ID_MBTN_ANNOT_DRAW == g_AnnotGroup[i].uCmdID
						|| ID_MBTN_ANNOT_MEASURE_GRP == g_AnnotGroup[i].uCmdID) {
						pSubBtn->SetPopFlag(TOOLBTN_POPBAR_POP_CHECKANDHOVER);
					}
					pSubBtn->SetBmps(pSkinMgr->GetCommentBarIcon(g_AnnotGroup[i].bmpID),
						pSkinMgr->GetCommentBarIcon(g_AnnotGroup[i].bmpColdID),
						pSkinMgr->GetCommentBarSelIcon(g_AnnotGroup[i].bmpSelID));
				}
				else {
					pSubBtn->SetPopFlag(TOOLBTN_POPBAR_POP_CHECKANDHOVER | TOOLBTN_POPBAR_POP_LBTNUP);
					pSubBtn->SetBmps(pSkinMgr->GetCommentBarIcon(g_AnnotGroup[i].bmpID),
						pSkinMgr->GetCommentBarIcon(g_AnnotGroup[i].bmpColdID),
						pSkinMgr->GetCommentBarSelIcon(g_AnnotGroup[i].bmpSelID));
				}
			}
			
			pSubBtn->m_bShowMenuInMainFrame = FALSE;
			pSubBtn->m_bShowMenuInTitleBar = FALSE;
			pSubBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
				pSkinMgr->GetMainToolIconWidth());
			

		}
		pGroup->AddBtn(pSubBtn, g_AnnotGroup[i].uCmdID);

	}
}


static _MainToolGroupBtn2 g_ProtectGroup[] = {






	{ID_MBTN_PROTECT_ADDPWD, IDS_MBTN_PROTECT_ADDPWD, IDS_TIP_MBTN_ADDPWD, ICON_MAINTOOLS_PROTECT_PASSWORD,0,0},
	{ID_MBTN_PROTECT_REMOVEPWD, IDS_MBTN_PROTECT_REMOVEPWD, IDS_TIP_MBTN_REMOVEPWD,ICON_MAINTOOLS_PROTECT_REMOVEPWD,0,0},
	{ID_MBTN_SEP,0,0,0,0 },
	{ID_MBTN_PROTECT_SING, IDS_MBTN_PLACESIGN, IDS_MBTN_PLACESIGN_TIP, ICON_MAINTOOLS_PROTECT_PLACESIGN,0,0},
	{ID_MBTN_PROTECT_DIGITALSIGN, IDS_MBTN_PROTECT_DIGITALSIGN, IDS_TIP_MBTN_DIGITALSIGN, ICON_MAINTOOLS_PROTECT_DIGITALSIGN,0,0},
	{ID_MBTN_SEP,0,0,0,0 },
	{ID_MBTN_PROTECT_REDACTION, IDS_MBTN_PROTECT_REDACTION, IDS_MBTN_PROTECT_REDACTIION_TIP, ICON_MAINTOOLS_PROTECT_REDACTION,0,0},
	{ID_MBTN_PROTECT_DOUBLELAYER, IDS_MBTN_PROTECT_DOUBLELAYER, IDS_TIP_MBTN_DOUBLELAYER, ICON_MAINTOOLS_PROTECT_DOUBLELAYER,0,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_VIEW_AI_ASSISTANT, IDS_MBTN_VIEW_AI_ASSISTANT_TITLE, IDS_MBTN_VIEW_AI_ASSISTANT_TIP, ICON_MAINTOOLS_READ_AI,0,0}
	
	
	
};
void CMainToolbar::LoadProtectTools(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadProtectBarIcons();
	int nBtns = sizeof(g_ProtectGroup) / sizeof(_MainToolGroupBtn2);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_ProtectGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ProtectGroup[i].uTitleID);
		}
		CString csTip;
		if (g_ProtectGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ProtectGroup[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pSubBtn = new CAmdEdt_MainToolBtn;
		pSubBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
		pSubBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
		pSubBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
		pSubBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pSubBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		pSubBtn->UseBkg(TRUE, TRUE);
		if (g_ProtectGroup[i].uCmdID == ID_MBTN_SEP) {
			pSubBtn->SetSep(TRUE);
		}
		
		pSubBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this->GetParent(), L"", g_ProtectGroup[i].uCmdID);
		
		pSubBtn->UseBkg(TRUE, TRUE);
		if (ID_MBTN_PROTECT_SING == g_ProtectGroup[i].uCmdID) {
			pSubBtn->SetPopFlag(TOOLBTN_POPBAR_POP_CHECKANDHOVER | TOOLBTN_POPBAR_POP_LBTNUP);
		}
		if (ID_MBTN_PROTECT_DIGITALSIGN == g_ProtectGroup[i].uCmdID) {
			pSubBtn->SetPopFlag(TOOLBTN_POPBAR_POP_CHECKANDHOVER | TOOLBTN_POPBAR_POP_LBTNUP);
			pSubBtn->SetShowDropArrow(TRUE);
			
			
			pSubBtn->SetPopOnly(TRUE);
			if (NULL == m_pSignatureMenu) {
				CWnd* pOwner = GetTopLevelParent();
				if (NULL == pOwner) pOwner = AfxGetMainWnd();
				m_pSignatureMenu = new CSignatureMenuPane();
				if (!pOwner || !m_pSignatureMenu->CreatePane(pOwner)) {
					delete m_pSignatureMenu;
					m_pSignatureMenu = NULL;
				}
			}
			if (m_pSignatureMenu) pSubBtn->SetPopBar(m_pSignatureMenu);
		}
		if (ID_MBTN_PROTECT_REDACTION == g_ProtectGroup[i].uCmdID) {
			pSubBtn->SetPopFlag(TOOLBTN_POPBAR_POP_CHECKANDHOVER | TOOLBTN_POPBAR_POP_LBTNUP);
			pSubBtn->SetShowDropArrow(TRUE);
			
			
			pSubBtn->SetPopOnly(TRUE);
			
			
			if (NULL == m_pRedactMenu) {
				
				
				CWnd* pOwner = GetTopLevelParent();
				if (NULL == pOwner) pOwner = AfxGetMainWnd();
				m_pRedactMenu = new CRedactMenuPane();
				if (!pOwner || !m_pRedactMenu->CreatePane(pOwner)) {
					delete m_pRedactMenu;
					m_pRedactMenu = NULL;
	m_pSignatureMenu = NULL;
				}
			}
			if (m_pRedactMenu) {
				pSubBtn->SetPopBar(m_pRedactMenu);
			}
		}
		
		pSubBtn->m_bShowMenuInMainFrame = FALSE;
		pSubBtn->m_bShowMenuInTitleBar = FALSE;
		pSubBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
			pSkinMgr->GetMainToolIconWidth());
		if (ID_MBTN_VIEW_AI_ASSISTANT == g_ProtectGroup[i].uCmdID) {
			pSubBtn->ShowTitle(FALSE);
			pSubBtn->SetBmps(pSkinMgr->GetReadBarIcon(g_ProtectGroup[i].bmpID),
				pSkinMgr->GetReadBarIcon(g_ProtectGroup[i].bmpColdID),
				pSkinMgr->GetReadBarSelIcon(g_ProtectGroup[i].bmpSelID));
		
			if (ID_MBTN_VIEW_AI_ASSISTANT == g_ProtectGroup[i].uCmdID) {

				
				
				pSubBtn->SetShowDropArrow(TRUE);
			}
		}
		else {
			pSubBtn->ShowTitle(FALSE);
			pSubBtn->SetFontStyle(pSkinMgr->m_fMainToolBarFontSize, Gdiplus::FontStyleRegular);

			pSubBtn->SetBmps(pSkinMgr->GetProtectBarIcon(g_ProtectGroup[i].bmpID), NULL, NULL);
			
		}
		
		pGroup->AddBtn(pSubBtn, g_ProtectGroup[i].uCmdID);
	}
}
static _MainToolGroupBtn2 g_ConvertGroup[] = {






	{ID_MBTN_CONVERT_WORD, IDS_MBTN_CONVERT_WORD, IDS_MBTN_CONVERT_WORD, ICON_MAINTOOLS_CONVERT_TOWORD,0,0},
	{ID_MBTN_CONVERT_PPT, IDS_MBTN_CONVERT_PPT, IDS_MBTN_CONVERT_PPT, ICON_MAINTOOLS_CONVERT_TOPPT,0,0},
	{ID_MBTN_CONVERT_EXCEL, IDS_MBTN_CONVERT_EXCEL, IDS_MBTN_CONVERT_EXCEL, ICON_MAINTOOLS_CONVERT_TOEXCEL,0,0},
	
	{ID_MBTN_CONVERT_IMAGE, IDS_MBTN_CONVERT_IMAGE, IDS_MBTN_CONVERT_IMAGE, ICON_MAINTOOLS_CONVERT_TOIMG,0,0},
	{ID_MBTN_SEP,0,0,0,0},
	{ID_MBTN_VIEW_AI_ASSISTANT, IDS_MBTN_VIEW_AI_ASSISTANT_TITLE, IDS_MBTN_VIEW_AI_ASSISTANT_TIP, ICON_MAINTOOLS_READ_AI,0,0}

};
void CMainToolbar::LoadConvertTools(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadConvertBarIcons();

	CAmdEdt_MainToolGroup* pSubGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	pSubGroup->SetFixedBtnSize(48, 48);
	int nBtns = sizeof(g_ConvertGroup) / sizeof(_MainToolGroupBtn2);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_ConvertGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ConvertGroup[i].uTitleID);
		}
		CString csTip;
		if (g_ConvertGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ConvertGroup[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pSubBtn = new CAmdEdt_MainToolBtn;
		pSubBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
		pSubBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
		pSubBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
		pSubBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pSubBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		pSubBtn->UseBkg(TRUE, TRUE); 
		
		pSubBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this->GetParent(), L"", g_ConvertGroup[i].uCmdID);
		pGroup->AddBtn(pSubBtn, g_ConvertGroup[i].uCmdID);

		if (ID_MBTN_CONVERT_IMAGE == g_ConvertGroup[i].uCmdID) {
		
			pSubBtn->SetShowDropArrow(TRUE);
		}

		pSubBtn->m_bShowMenuInMainFrame = FALSE;
		pSubBtn->m_bShowMenuInTitleBar = FALSE;
		pSubBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
			pSkinMgr->GetMainToolIconWidth());
		if (ID_MBTN_VIEW_AI_ASSISTANT == g_ConvertGroup[i].uCmdID) {
			pSubBtn->ShowTitle(FALSE);
			pSubBtn->SetBmps(pSkinMgr->GetReadBarIcon(g_ConvertGroup[i].bmpID),
				pSkinMgr->GetReadBarIcon(g_ConvertGroup[i].bmpColdID),
				pSkinMgr->GetReadBarSelIcon(g_ConvertGroup[i].bmpSelID));

			pSubBtn->SetShowDropArrow(TRUE);
		}
		else {
			pSubBtn->ShowTitle(FALSE);
			pSubBtn->SetFontStyle(pSkinMgr->m_fMainToolBarFontSize, Gdiplus::FontStyleRegular);

			pSubBtn->SetBmps(pSkinMgr->GetConvertBarIcon(g_ConvertGroup[i].bmpID), NULL, NULL);
			
		}
		
	}
}



































static _MainToolGroupBtn2 g_ToolsGroup[] = {






	{ID_MBTN_TOOL_OCR, IDS_MBTN_TOOL_OCR, IDS_TIP_MBTN_TOOLS_OCR, ICON_MAINTOOLS_TOOLS_OCR,0,0},
	
		{ID_MBTN_TOOL_COMPRESS, IDS_MBTN_TOOL_COMPRESS, IDS_TIP_MBTN_TOOLS_COMPRESS, ICON_MAINTOOLS_TOOLS_COMPRESS,0,0},

		{ID_HOMEPAGE_CREATEPDF, IDS_HOMEPAGE_CREATEPDF, IDS_HOMEPAGE_CREATEPDF, ICON_MAINTOOLS_TOOLS_CREATEPDF,0,0},
		{ID_MBTN_TOOL_COMBINPDF, IDS_MBTN_TOOL_COMBINPDF, IDS_TIP_MBTN_TOOLS_COMBINPDF,ICON_MAINTOOLS_TOOLS_COMBIN,0,0},
		{ID_MBTN_TOOL_COMPARE, IDS_MBTN_TOOL_COMPARE, IDS_TIP_MBTN_TOOLS_COMPARE, ICON_MAINTOOLS_TOOLS_COMPARE,0,0},
		{ID_MBTN_VIEW_AI_ASSISTANT, IDS_MBTN_VIEW_AI_ASSISTANT_TITLE, IDS_MBTN_VIEW_AI_ASSISTANT_TIP, ICON_MAINTOOLS_READ_AI,0,0}

};
void CMainToolbar::LoadToolTools(CAmdEdt_MainToolGroup* pGroup)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadToolsBarIcons();
	int nBtns = sizeof(g_ToolsGroup) / sizeof(_MainToolGroupBtn2);
	for (int i = 0; i < nBtns; i++) {
		CString csTitle;
		if (g_ToolsGroup[i].uTitleID > 0) {
			csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ToolsGroup[i].uTitleID);
		}
		CString csTip;
		if (g_ToolsGroup[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ToolsGroup[i].uTipID);
		}
		CAmdEdt_MainToolBtn* pSubBtn = new CAmdEdt_MainToolBtn;
		pSubBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
		pSubBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
		pSubBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
		pSubBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
		pSubBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
		pSubBtn->UseBkg(TRUE, TRUE); 
		
		pSubBtn->CreateButton(csTitle, csTip, CRect(0, 0, 0, 0), this, this->GetParent(), L"", g_ToolsGroup[i].uCmdID);
		pGroup->AddBtn(pSubBtn, g_ToolsGroup[i].uCmdID);
		if (g_ToolsGroup[i].uCmdID == ID_HOMEPAGE_CREATEPDF) {
			
			pSubBtn->SetShowDropArrow(TRUE);
		}

		pSubBtn->m_bShowMenuInMainFrame = FALSE;
		pSubBtn->m_bShowMenuInTitleBar = FALSE;
		pSubBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
			pSkinMgr->GetMainToolIconWidth());
		if (ID_MBTN_VIEW_AI_ASSISTANT == g_ToolsGroup[i].uCmdID) {
			pSubBtn->ShowTitle(FALSE);
			pSubBtn->SetBmps(pSkinMgr->GetReadBarIcon(g_ToolsGroup[i].bmpID),
				pSkinMgr->GetReadBarIcon(g_ToolsGroup[i].bmpColdID),
				pSkinMgr->GetReadBarSelIcon(g_ToolsGroup[i].bmpSelID));
			pSubBtn->SetShowDropArrow(TRUE);
		}
		else {
			pSubBtn->ShowTitle(FALSE);
			pSubBtn->SetFontStyle(pSkinMgr->m_fMainToolBarFontSize, Gdiplus::FontStyleRegular);


			pSubBtn->SetBmps(pSkinMgr->GetToolsBarIcon(g_ToolsGroup[i].bmpID), NULL, NULL);
			
		}
	}
}
CAmdEdt_MainToolBtn* CMainToolbar::GetBtn(int iBtn)
{
	if (m_iGroup >= 0 && m_iGroup < _AmdToolGroupCount()) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
		if (pGroup) {
			return (CAmdEdt_MainToolBtn*)pGroup->GetBtn(iBtn);
		}
	}
	return NULL;
}
CAmdEdt_MainToolBtn* CMainToolbar::GetBtnByCmdID(int cmdID)
{
	if (m_iGroup >= 0 && m_iGroup < _AmdToolGroupCount()) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
		if (pGroup) {
			return (CAmdEdt_MainToolBtn*)pGroup->GetBtnByCmdID(cmdID);
		}
	}
	return NULL;
}
void CMainToolbar::SetMenuProc(int cmdID, _ShowBtnMenu proc)
{
	for (int i = 0; i <= m_iGroup; i++) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[i];
		if (pGroup) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtnByCmdID(cmdID);
			if (pBtn) {
				pBtn->SetShouMenuFunc(proc);
			}
		}
	}
}
void CMainToolbar::SetBtnBmp(int cmdID, IPDF_DIBitmap* pBmp)
{
	CAmdEdt_MainToolBtn* pBtn = GetBtnByCmdID(cmdID);
	if (pBtn) {
		pBtn->SetNormalBmp(pBmp);
	}
}
void CMainToolbar::UpdateBtn(int cmdID, BOOL bHov, BOOL bSel)
{
	CAmdEdt_MainToolBtn* pBtn = GetBtnByCmdID(cmdID);
	if (pBtn) {
		pBtn->SetHovering(bHov);
		pBtn->SetCheck(bSel);
		CRect rcBtn;
		rcBtn.InflateRect(4, 4);
		InvalidateRect(rcBtn);
	}
}
UINT CMainToolbar::GetCurrentGroupBtnID()
{
	switch (m_iGroup)
	{
	case 0:
		return ID_MBTN_VIEW_GROUP;
		
	case 1:
		return ID_MBTN_EDIT_GROUP;
		
	case 2:
		return ID_MBTN_ANNOT_GROUP;
	case 3:
		return ID_MBTN_CONVERT_GROUP;
	case 4:
		return ID_MBTN_PAGE_GROUP;
	case 5:
		return ID_MBTN_PROTECT_GROUP;
	case 6:
		return ID_MBTN_TOOLS_GROUP;
	default:
		
		
		
		
		if (m_iGroup == amdcustom::GroupIndex()) {
			return amdcustom::TabId();
		}
		
		
		
		if (m_iGroup >= 7 && m_iGroup < _AmdToolGroupCount()) {
			return amdui::PluginToolTabIdOf(m_iGroup - 7);
		}
		return (DWORD) - 1;
	}
}
BOOL CMainToolbar::LoadBtns(int iGroup)
{
	
	
	if (iGroup < 0 || iGroup >= _AmdToolGroupCount()) {
		return FALSE;
	}
	if (m_iGroup == iGroup && m_arrToolGroups[iGroup] != NULL) {
		return TRUE;
	}
	RemoveToolTip(m_iGroup);

	if (m_arrToolGroups[iGroup] != NULL) {
		m_iGroup = iGroup;
		return TRUE;
	}
	

	





















	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadReadBarIcons();
	pSkinMgr->LoadReadBarSelIcons();

	CAmdEdt_MainToolGroup* pGroup = new CAmdEdt_MainToolGroup(this, FALSE);
	
	
	pGroup->SetBtnSpace(8);
	switch (iGroup)
	{
	case 0:
		LoadReadTools(pGroup);
		break;
	case 1:
		LoadEditTools(pGroup);
		break;
	case 2:
		LoadAnnotTools(pGroup);
		break;
	case 3:
		LoadConvertTools(pGroup);
		break;
	case 4:
		LoadPagesTools(pGroup);
		break;
	case 5:
		LoadProtectTools(pGroup);
		break;
	case 6:
		LoadToolTools(pGroup);
		break;
	default:
		
		
		
		
		if (iGroup == amdcustom::GroupIndex()) {
			
			
			if (amdcustom::IsRowMode()) {
				delete pGroup;
				return FALSE;
			}
			
			
			if (!amdcustom::Has() || amdcustom::AppendButtons(this, pGroup) == 0) {
				delete pGroup;
				return FALSE;
			}
			break;
		}
		
		
		
		if (amdui::ToolGroupKeyForToolbarGroup(iGroup) < 0) {
			delete pGroup;			
			return FALSE;
		}
		break;
	}
	
	m_arrToolGroups[iGroup] = pGroup;
	m_iGroup = iGroup;

	
	
	
	
	
	
	if (CUiConfigState::HasAny()) {
		pGroup->ApplyHidden(CUiConfigState::Names(), NULL);
	}

	
	
	
	
	
	amdui::AppendPluginToolButtons(pGroup, iGroup, this, this->GetParent());

	return TRUE;
}
void CMainToolbar::RemoveToolTip(int iGroup)
{
	if (iGroup < 0 || iGroup >= _AmdToolGroupCount()) {
		return;
	}
	CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[iGroup];
	if ( pGroup != NULL) {
		int nBtns = pGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i);
			if (pBtn) {
				m_TipCtrl.DelTool(this, pBtn->GetCmdID());
			}
		}
	}
}
void CMainToolbar::UpdateToolTip(int iGroup)
{
	if (iGroup < 0 || iGroup >= _AmdToolGroupCount()) {
		return;
	}
	
	CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[iGroup];
	if (pGroup != NULL) {
		int nBtns = pGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i);
			if (pBtn) {
				
				
				
				
				
				
				
				
				if (!pBtn->IsVisible()) {
					continue;
				}
				CRect rcBtn;
				pBtn->GetRect(&rcBtn);
				CString csTip = pBtn->GetTip();

				m_TipCtrl.AddTool(this, csTip, rcBtn, pBtn->GetCmdID());
			}
		}
	}
}
LRESULT CMainToolbar::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	







	return CWnd::DefWindowProc(message, wParam, lParam);
}


CAmdEdt_MainToolBtn* CMainToolbar::HitTestBtn(CPoint point)
{
	if (m_iGroup >= 0 && m_iGroup < _AmdToolGroupCount()) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i);
				if (NULL == pBtn) {
					continue;
				}
				
				
				
				
				
				
				
				
				
				
				
				
				
				if (!pBtn->IsVisible()) {
					continue;
				}
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				if (rcBtn.PtInRect(point)) {
					return pBtn;
				}
			}
		}
	}
	return NULL;
}
CAmdEdt_MainToolBtn* CMainToolbar::GetHoveringBtn()
{
	CAmdEdt_MainToolBtn* pOldHovBtn = NULL;
	if (m_iGroup >= 0 && m_iGroup < _AmdToolGroupCount()) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i);
				if (pBtn->IsHovering()) {
					pOldHovBtn = pBtn;
					break;
				}
			}
		}
	}
	return pOldHovBtn;
}
void CMainToolbar::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_MainToolBtn* pOldHovBtn = GetHoveringBtn();
	CAmdEdt_MainToolBtn* pBtn = HitTestBtn(point);
	if (pBtn) {
		if (pBtn->IsCheck()&&!pBtn->CanUnCheck()) {
			return;
		}
		this->SetCapture();
		
		pBtn->LButtonDown(point);
		
		if (pBtn->IsDropDownBtn()) {
			if (this == GetCapture()) {
				ReleaseCapture();
			}
		}
	}
	if (pOldHovBtn && pOldHovBtn != pBtn) {
		CRect rcOld;
		pOldHovBtn->SetHovering(FALSE);
		pOldHovBtn->GetRect(rcOld);
		rcOld.InflateRect(2, 2);
		InvalidateRect(rcOld);
	}
	CWnd::OnLButtonDown(nFlags, point);
}

void CMainToolbar::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (this == GetCapture()) {
		ReleaseCapture();
	}
	
	CAmdEdt_MainToolBtn* pBtn = HitTestBtn(point);
	if (pBtn) {
		if (pBtn->IsCheck() && !pBtn->CanUnCheck()) {
			return;
		}
		pBtn->LButtonUp(point);
	}
	if (m_iGroup >= 0 && m_iGroup < _AmdToolGroupCount()) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i);
				if (pBtn->IsPressed()) {
					pBtn->SetPressed(FALSE);
				}
			}
		}
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CMainToolbar::OnMouseMove(UINT nFlags, CPoint point)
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
	HCURSOR hCursor = ::LoadCursor(NULL, IDC_ARROW);
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	CAmdEdt_MainToolBtn* pOldHovBtn = GetHoveringBtn();
	CAmdEdt_MainToolBtn* pBtn = HitTestBtn(point);
	if (pBtn) {
		













		if (pOldHovBtn && pOldHovBtn != pBtn) {
			pOldHovBtn->SetHovering(FALSE);
			CRect rcOld;
			pOldHovBtn->GetRect(rcOld);
			rcOld.InflateRect(2, 2);
			InvalidateRect(rcOld);
		}

		









		if (pBtn->IsSplitBtn()) {
			pBtn->SetHoverDrop(pBtn->IsPtInDropArea(point));
		}
		if (pBtn->IsCheck()) {
			




			if (pBtn->IsSplitBtn() && pBtn->IsPtInDropArea(point)) {
				




				if (!pBtn->IsHovering()) {
					pBtn->SetHovering(TRUE);
					Invalidate();
				}
				pBtn->HidePopBar();
			}
			else {
				pBtn->MouseHover();
			}
		}else if (pBtn != pOldHovBtn) {
			CRect rcBtn;
			pBtn->GetRect(rcBtn);
			pBtn->SetHovering(TRUE);
			Invalidate();
		}
	}
	else {
		CRect rcOld;
		if (pOldHovBtn) {
			pOldHovBtn->SetHovering(FALSE);
			pOldHovBtn->GetRect(rcOld);
			rcOld.InflateRect(2, 2);
			
			Invalidate();
		}
	}
	CWnd::OnMouseMove(nFlags, point);
}

LRESULT CMainToolbar::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	
	if (m_iGroup >= 0 && m_iGroup < _AmdToolGroupCount()) {
		CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
		if (pGroup) {
			int nBtns = pGroup->GetBtnCount();
			for (int i = 0; i < nBtns; i++) {
				CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(i);
				pBtn->SetPressed(FALSE);
				pBtn->SetHovering(FALSE);
			}
		}
	}

	this->Invalidate();
	return 0;
}

void CMainToolbar::RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar)
{
	if (m_iGroup < 0 || m_iGroup >= _AmdToolGroupCount()) {
		return;
	}
	CAmdEdt_MainToolGroup* pGroup = m_arrToolGroups[m_iGroup];
	if (pGroup) {
		int nBtns = pGroup->GetBtnCount();
		for (int j = 0; j < nBtns; j++) {
			CAmdEdt_MainToolBtn* pBtn = (CAmdEdt_MainToolBtn*)pGroup->GetBtn(j);
			if (pBtn) {
				if (uID == pBtn->GetCmdID()) {
					pBtn->SetPopBar(pPopBar);
					return;
				}
			}
		}

	}
}
BOOL AmdToolbarLabelFromCmd(UINT uCmdID, CString& csOut)
{
	csOut.Empty();
	struct _Table { const _MainToolGroupBtn2* pArr; int n; };
	static const _Table kTables[] = {
		{ g_ReadSubGroup,   _countof(g_ReadSubGroup)   },
		{ g_EditSubGroup,   _countof(g_EditSubGroup)   },
		{ g_PagesGroup,     _countof(g_PagesGroup)     },
		{ g_AnnotGroup,     _countof(g_AnnotGroup)     },
		{ g_ProtectGroup,   _countof(g_ProtectGroup)   },
		{ g_ConvertGroup,   _countof(g_ConvertGroup)   },
		{ g_ToolsGroup,     _countof(g_ToolsGroup)     },
	};
	for (int t = 0; t < _countof(kTables); ++t) {
		for (int i = 0; i < kTables[t].n; ++i) {
			const _MainToolGroupBtn2& e = kTables[t].pArr[i];
			if (e.uCmdID != (int)uCmdID) continue;
			const UINT uStr = (e.uTitleID > 0) ? (UINT)e.uTitleID : e.uTipID;
			if (uStr > 0) {
				csOut = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStr);
			}
			return !csOut.IsEmpty();
		}
	}
	return FALSE;
}

BOOL AmdToolbarMenuIconFromCmd(UINT uCmdID, int* pnFamily, int* pnIcon)
{
	if (pnFamily == NULL || pnIcon == NULL) return FALSE;

	
	
	struct _IconTable {
		const _MainToolGroupBtn2* pArr;
		int n;
		int nFamily;
	};
	static const _IconTable kTables[] = {
		{ g_ReadSubGroup,   _countof(g_ReadSubGroup),   0 },
		{ g_EditSubGroup,   _countof(g_EditSubGroup),   5 },   
		{ g_PagesGroup,     _countof(g_PagesGroup),     4 },   
		{ g_AnnotGroup,     _countof(g_AnnotGroup),     1 },   
		{ g_ProtectGroup,   _countof(g_ProtectGroup),   6 },   
		{ g_ConvertGroup,   _countof(g_ConvertGroup),   2 },   
		{ g_ToolsGroup,     _countof(g_ToolsGroup),     7 },   
	};
	for (int t = 0; t < _countof(kTables); ++t) {
		for (int i = 0; i < kTables[t].n; ++i) {
			const _MainToolGroupBtn2& e = kTables[t].pArr[i];
			if (e.uCmdID != (int)uCmdID) continue;
			if (e.bmpID <= 0) return FALSE;

			int nFamily = kTables[t].nFamily;
			if (t == 1) {            
				if (i <= 4 || uCmdID == ID_MBTN_VIEW_AI_ASSISTANT) nFamily = 0;
			}
			else if (t == 2) {       
				if (uCmdID == ID_MBTN_VIEW_AI_ASSISTANT) nFamily = 0;
			}
			else if (t == 3) {       
				if (_IsReadBarViewBtn(uCmdID) || uCmdID == ID_MBTN_VIEW_AI_ASSISTANT) {
					nFamily = 0;
				}
			}
			else if (t >= 4) {       
				if (uCmdID == ID_MBTN_VIEW_AI_ASSISTANT) nFamily = 0;
			}
			*pnFamily = nFamily;
			*pnIcon = (int)e.bmpID;
			return TRUE;
		}
	}
	return FALSE;
}
