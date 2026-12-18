#include "pch.h"
#include "../AmindPDFDoc.h"
#include "AmdEdt_TextFormatView.h"
#include "../Resource.h"
#include "rightpanelbtns.h"
#include "../Amd_Language.h"
#include "../titlebar/mainfrm_titlebtns.h"
#include "../titlebar/SkinManager.h"
#ifndef SHARED_HANDLERS
#include "../AmindPDF.h"
#endif
#include "../rightpanel.h"
#include "thumbbar_widgets.h"
#include "../Utilities.h"
#include "../pdfview.h"

static float _gFontSize[] = { 5.f,5.5f,6.5f,7.5f,8.f,9.f,10.f,10.5f,11.f,12.f,14.f,16.f,18.f,20.f,22.f,24.f,26.f,28.f,36.f,48.f,72.f };


IMPLEMENT_DYNCREATE(CAmdEdt_TextFormatView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_TextFormatView, CView)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_TIMER()
	ON_WM_VSCROLL()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	
	
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, &CAmdEdt_TextFormatView::OnUserMsgComboSelChange)

	
	ON_MESSAGE(UMSG_LISTBOX_ITEM_HOVERING, &CAmdEdt_TextFormatView::OnUserMsgComboItemOvering)
	
	ON_COMMAND(ID_FORMAT_FONTSIZEUP, &CAmdEdt_TextFormatView::OnFontSizeUp)
	ON_COMMAND(ID_FORMAT_FONTSIZEDOWN, &CAmdEdt_TextFormatView::OnFontSizeDown)
	ON_COMMAND(ID_FORMAT_BOLD, &CAmdEdt_TextFormatView::OnBold)
	ON_COMMAND(ID_FORMAT_ITALIC, &CAmdEdt_TextFormatView::OnItalic)
	ON_COMMAND(ID_FORMAT_TEXTCOLOR, &CAmdEdt_TextFormatView::OnColor)
	ON_COMMAND(ID_RP_TEXT_CORLOR1, &CAmdEdt_TextFormatView::OnColor1)
	ON_COMMAND(ID_RP_TEXT_CORLOR2, &CAmdEdt_TextFormatView::OnColor2)
	ON_COMMAND(ID_RP_TEXT_CORLOR3, &CAmdEdt_TextFormatView::OnColor3)
	ON_COMMAND(ID_RP_TEXT_CORLOR4, &CAmdEdt_TextFormatView::OnColor4)
	ON_COMMAND(ID_RP_TEXT_CORLOR5, &CAmdEdt_TextFormatView::OnColor5)
	

	ON_COMMAND(ID_FORMAT_ALIGN_LEFT, &CAmdEdt_TextFormatView::OnAlignLeft)
	ON_COMMAND(ID_FORMAT_ALIGN_CENTER, &CAmdEdt_TextFormatView::OnAlignCenter)
	ON_COMMAND(ID_FORMAT_ALIGN_RIGHT, &CAmdEdt_TextFormatView::OnAlignRight)
	ON_COMMAND(ID_FORMAT_ALIGN_ADJUST, &CAmdEdt_TextFormatView::OnAlignAdjusty)
	ON_COMMAND(ID_FORMAT_UNDERLINE, &CAmdEdt_TextFormatView::OnUnderline)
	ON_COMMAND(ID_FORMAT_STRIKEOUT, &CAmdEdt_TextFormatView::OnStrikeout)
	ON_COMMAND(ID_FORMAT_SUPSCRIPT, &CAmdEdt_TextFormatView::OnSupperScript)
	ON_COMMAND(ID_FORMAT_SUBSCRIPT, &CAmdEdt_TextFormatView::OnSubScript)
	ON_COMMAND(ID_FORMAT_CHARSPACE, &CAmdEdt_TextFormatView::OnCharSpace)
	ON_COMMAND(ID_FORMAT_LINESPACE, &CAmdEdt_TextFormatView::OnLineSpace)

	ON_COMMAND(ID_PANEL_THUBN_TEXTFONT, &CAmdEdt_TextFormatView::OnThumbFont)
	ON_COMMAND(ID_PANEL_THUBN_TEXTFONTSIZE, &CAmdEdt_TextFormatView::OnThumbFontsize)
	ON_COMMAND(ID_PANEL_THUBN_TEXTALIGN, &CAmdEdt_TextFormatView::OnThumbAlign)
	ON_COMMAND(ID_PANEL_THUBN_TEXTCOLOR, &CAmdEdt_TextFormatView::OnThumbFontClr)

	ON_COMMAND(ID_EDIT_UNDO, &CAmdEdt_TextFormatView::OnEditUndo)
	ON_COMMAND(ID_EDIT_REDO, &CAmdEdt_TextFormatView::OnEditRedo)
END_MESSAGE_MAP()
void CAmdEdt_TextFormatView::InitHoveringData()
{
	m_iCurHoveringFontSizeItem = -1;
	m_iCurHoveringFontItem = -1;
	m_bCurHoveringUnderline = FALSE;
	m_bCurHoveringStrikeout = FALSE;
	m_clrCurHovering = m_clrText;
	m_bHoveringBold = FALSE;
	m_bHoveringItalic = FALSE;
}
CAmdEdt_TextFormatView::CAmdEdt_TextFormatView()
{
	m_pThmbnGroup = NULL;
	




	m_pTextPropertiesGroup = NULL;
	m_pAlignGroup = NULL;
	m_pClrGroup = NULL;
	m_pCurHoveringBtn = NULL;
	m_pCurSelBtn = NULL;
	m_pCurFont = NULL;

	m_fFontSize = 12.f;
	m_clrText = RGB(0, 0, 0);
	m_bBold = FALSE;
	m_bItalic = FALSE;
	m_bUnderline = FALSE;
	m_bStrikeout = FALSE;
	m_nScript = SCRIPT_NORMAL;
	m_nAlign = PARA_ALIGN_NONE;
	m_fCharSpace = 0.f;
	m_fLineSpace = 0.f;
	InitHoveringData();
	
}
CAmdEdt_TextFormatView::~CAmdEdt_TextFormatView()
{
	if (m_pThmbnGroup) {
		delete m_pThmbnGroup;
	}
	










	if (m_pTextPropertiesGroup) {
		delete m_pTextPropertiesGroup;
	}
	if (m_pAlignGroup) {
		delete m_pAlignGroup;
	}
	if(m_pClrGroup){
		delete m_pClrGroup;
	}

}
void CAmdEdt_TextFormatView::CalcLayoutSize(int& width, int& height)
{


	float scale = 1.0f;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	int nLeftMargin = 4 * scale;

	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		m_pThmbnGroup->SetStartPos(CPoint(nLeftMargin, 0), TRUE);
		CRect rcThumbs = m_pThmbnGroup->GetRect();
		width = rcThumbs.Width();
		height = rcThumbs.Height();
		return;
	}
	int nDemoHeight = 60 * scale;
	m_rcDemoArea = rcClient;
	m_rcDemoArea.bottom = rcClient.top + nDemoHeight;

	
	int nBlockSpace = 40 * scale;
	int nLineSpace = 40 * scale;
	int nLineHeight = 20 * scale;
	m_rcFontLable = rcClient;
	m_rcFontLable.left += nLeftMargin;
	m_rcFontLable.top = m_rcDemoArea.bottom + nBlockSpace;
	m_rcFontLable.bottom = m_rcFontLable.top + 20 * scale;


	m_rcFontLine = rcClient;
	m_rcFontLine.left += nLeftMargin;
	m_rcFontLine.top = m_rcFontLable.bottom + nLineHeight;
	m_rcFontLine.bottom = m_rcFontLine.top + nLineHeight;

	int left = rcClient.left + nLeftMargin;
	CPoint ptStart(left, m_rcFontLine.bottom + nLineSpace);
	









	m_pTextPropertiesGroup->SetStartPos(ptStart, TRUE);
	CRect rc = m_pTextPropertiesGroup->GetRect();
	width = rc.Width();

	
	ptStart.x = left;
	ptStart.y = rc.bottom + nLineSpace;
	m_pAlignGroup->SetStartPos(ptStart, TRUE);
	rc = m_pAlignGroup->GetRect();

	m_rcClrLable = rcClient;
	m_rcClrLable.left = left;
	m_rcClrLable.top = rc.bottom + nBlockSpace;
	m_rcClrLable.bottom = m_rcClrLable.top + 20*scale;
	
	ptStart.x = left;
	ptStart.y = m_rcClrLable.bottom + nLineHeight;
	m_pClrGroup->SetStartPos(ptStart, TRUE);
	rc = m_pClrGroup->GetRect();
	width = max(width, rc.Width());
	width += 12 * scale + 0.5f;
	height  = rc.bottom + 12 * scale + 0.5f;
}
void CAmdEdt_TextFormatView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	
}
void CAmdEdt_TextFormatView::OnDraw(CDC* pDC)
{

	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, RGB(255, 255, 255));
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());

	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		m_pThmbnGroup->DrawBtns(g, &memDC, pWinDC);
	}
	else {
		if (!m_rcDemoArea.IsRectEmpty()){
			CFont* pFont = NULL;
			CFont font;
			pFont = m_pCurFont;
			int logy = memDC.GetDeviceCaps(LOGPIXELSY);
			float font_size = 12.f;
			int iFont = m_iCurHoveringFontItem;
			if (iFont < 0) {
				int nItem = m_cmbFonts.GetCurSel();
				if (nItem >= 0) {
					iFont = m_cmbFonts.GetItemData(nItem);
				}
				else {

				}
			}
			int iFontSize = m_iCurHoveringFontSizeItem;
			if (iFontSize >= 0) {
				int nItem = m_cmbFontSize.GetCurSel();
				if (nItem >= 0) {
					iFontSize = m_cmbFontSize.GetItemData(nItem);
					int nSizes = sizeof(_gFontSize) / sizeof(float);
					if (iFontSize < nSizes) {
						int nSizes = sizeof(_gFontSize) / sizeof(float);
						font_size = _gFontSize[iFontSize] / 72.f * logy + 0.5f;

					}
				}
				
			}
			else {
				CString csSize;
				m_cmbFontSize.GetWindowText(csSize);
				font_size = wcstof(csSize, NULL) / 72.f * logy + 0.5f;
			}
			
			
			if(iFont >= 0){
				iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
				if (pFontMapper) {
					int nFonts = pFontMapper->GetFontCount();
					if(iFont < nFonts){
						const LOGFONTW* pLogFont = pFontMapper->GetFontInfo(iFont);
						if (pLogFont) {
							LOGFONTW logFont = *pLogFont;
							logFont.lfHeight = font_size;
						
							logFont.lfUnderline = m_bCurHoveringUnderline;
							logFont.lfStrikeOut = m_bCurHoveringStrikeout;
							logFont.lfItalic = m_bHoveringItalic;
							logFont.lfWeight = m_bHoveringBold ? FW_BOLD : FW_NORMAL;
							font.CreateFontIndirect(&logFont);
							pFont = &font;
						}
					}
				}
			}
			if (pFont) {
				CFont* pOldFont = memDC.SelectObject(pFont);
				
				COLORREF clr = 0;
				if (m_clrCurHovering != (unsigned int)-1) {
					clr = memDC.SetTextColor(m_clrCurHovering);
				}
				else {
					clr = memDC.SetTextColor(m_clrText);
				}
				memDC.DrawText(m_csSample, m_rcDemoArea, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
				memDC.SelectObject(pOldFont);
				memDC.SetTextColor(clr);
			}
			if (font.GetSafeHandle()) {
				font.DeleteObject();
			}
			
		}
		


		
		
		
		CAmdEdt_ToolBtnGroup* pGroups[] = { m_pTextPropertiesGroup, m_pAlignGroup, m_pClrGroup};
		int nGroups = sizeof(pGroups) / sizeof(CAmdEdt_ToolBtnGroup*);
		for (int i = 0; i < nGroups; i++) {
			CAmdEdt_ToolBtnGroup* p = pGroups[i];
			if (p) {
				p->DrawBtns(g, &memDC, pWinDC);
			}
		}
		
		

		if (m_fontLabel.GetSafeHandle()) {
			CFont* pOldFont = memDC.SelectObject(&m_fontLabel);
			CString csColor = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LABLE_COLOR);
			memDC.DrawText(csColor, m_rcClrLable, DT_LEFT | DT_SINGLELINE);
			CString csFont = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_LABLE_FONT);
			memDC.DrawText(csFont, m_rcFontLable, DT_LEFT | DT_SINGLELINE);
			memDC.SelectObject(pOldFont);
		}

	}
	
	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();


}

BOOL CAmdEdt_TextFormatView::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN ||
		pMsg->message == WM_LBUTTONUP ||
		pMsg->message == WM_MOUSEMOVE) {
		if (m_TipCtrl.GetSafeHwnd()) {
			m_TipCtrl.RelayEvent(pMsg);
		}
	}

	return CView::PreTranslateMessage(pMsg);
}
BOOL CAmdEdt_TextFormatView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

struct _FormatBtn {
	int uCmdID;
	UINT uTipID;
	LPCWSTR pszIcon;
};
static _FormatBtn g_ThumbBtns[] = {
	{ID_PANEL_THUBN_TEXTFONT, IDS_TIP_PANEL_THUBN_TEXTFONT, L"TextFormat\\ThumbFont.pdf"},
	{ID_PANEL_THUBN_TEXTFONTSIZE, IDS_TIP_PANEL_THUBN_TEXTFONTSIZE, L"TextFormat\\ThumbFontsize.pdf"},
	{ID_PANEL_THUBN_TEXTALIGN, IDS_TIP_PANEL_THUBN_TEXTALIGN, L"TextFormat\\ThumbAlign.pdf"},
	{ID_PANEL_THUBN_TEXTCOLOR, IDS_TIP_PANEL_THUBN_TEXTCOLOR, L""}
};














static _FormatBtn g_ProptiesBtns[] = {
	{ID_FORMAT_BOLD, IDS_FORMAT_BOLD, L"TextFormat\\Bold.pdf"},
	{ID_FORMAT_ITALIC, IDS_FORMAT_ITALIC, L"TextFormat\\Italic.pdf"},
	{ID_FORMAT_UNDERLINE, IDS_FORMAT_UNDERLINE, L"TextFormat\\Underline.pdf"},
	{ID_FORMAT_STRIKEOUT, IDS_FORMAT_STRIKEOUT, L"TextFormat\\Strikeout.pdf"},
	{ID_FORMAT_SUPSCRIPT, IDS_FORMAT_SUPSCRIPT, L"TextFormat\\SupperScript.pdf"},
	{ID_FORMAT_SUBSCRIPT, IDS_FORMAT_SUBSCRIPT, L"TextFormat\\SubScript.pdf"}
};
static _FormatBtn g_AlignBtns[] = {
	{ID_FORMAT_ALIGN_LEFT, IDS_FORMAT_ALIGN_LEFT, L"TextFormat\\AlignLeft.pdf"},
	{ID_FORMAT_ALIGN_CENTER, IDS_FORMAT_ALIGN_CENTER, L"TextFormat\\AlignCenter.pdf"},
	{ID_FORMAT_ALIGN_RIGHT, IDS_FORMAT_ALIGN_RIGHT, L"TextFormat\\AlignRight.pdf"},
	{ID_FORMAT_ALIGN_ADJUST, IDS_FORMAT_ALIGN_ADJUST, L"TextFormat\\AlignJusty.pdf"}
};
static _FormatBtn g_ColorBtns[] = {
	{ID_FORMAT_TEXTCOLOR, IDS_FORMAT_TEXTCOLOR, NULL},
	{ID_RP_TEXT_CORLOR1, IDS_TIP_RP_TEXT_CORLOR1, NULL},
	{ID_RP_TEXT_CORLOR2, IDS_TIP_RP_TEXT_CORLOR2, NULL},
	{ID_RP_TEXT_CORLOR3, IDS_TIP_RP_TEXT_CORLOR3, NULL},
	{ID_RP_TEXT_CORLOR4, IDS_TIP_RP_TEXT_CORLOR4, NULL},
	{ID_RP_TEXT_CORLOR5, IDS_TIP_RP_TEXT_CORLOR5, NULL}
};

#define ID_COMB_FONTNAME 1111
#define ID_COMB_FONTSIZE 1112
int CAmdEdt_TextFormatView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	EnableToolTips(TRUE);
	m_TipCtrl.Create(this);
	m_TipCtrl.Activate(TRUE);

	m_csSample = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SAMPLE_TEXT);
	m_pCurFont = new CFont;
	NONCLIENTMETRICS ncm;
	_GetCaptionLogFont(ncm);
	float xScale = 1.f; float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = 1.0f;
	

	ncm.lfCaptionFont.lfWeight = FW_NORMAL;
	m_pCurFont->CreateFontIndirect(&ncm.lfCaptionFont);

	ncm.lfCaptionFont.lfWeight = FW_BOLD;
	m_fontLabel.CreateFontIndirect(&ncm.lfCaptionFont);

	
	m_pThmbnGroup = new CAmdEdt_ToolBtnGroup(this, TRUE);
	m_pThmbnGroup->SetBtnSpace(12 * scale);
	int nThums = sizeof(g_ThumbBtns) / sizeof(_FormatBtn);
	for (int i = 0; i < nThums; i++) {
		BOOL bClrBtn = g_ThumbBtns[i].uCmdID == ID_PANEL_THUBN_TEXTCOLOR;
		CAmdEdt_TitleBtn* pBtn = bClrBtn ? new CAmdEdt_ColorBtn : new CAmdEdt_TitleBtn;
		pBtn->SetIgnorCheck();
		CString csTip;
		if (g_ThumbBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ThumbBtns[i].uTipID);
		}
		pBtn->SetBmpWidth(24, 24);
		CString csIcon = bClrBtn ? L"" : CSkinManager::GetInstance()->GetSkinPath() + g_ThumbBtns[i].pszIcon;
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, csIcon, g_ThumbBtns[i].uCmdID);
		if (bClrBtn) {
			CAmdEdt_ColorBtn* pClrBtn = (CAmdEdt_ColorBtn*)pBtn;
			pClrBtn->SetClr(RGB(0, 0, 0));
		}
		m_pThmbnGroup->AddBtn(pBtn, g_ThumbBtns[i].uCmdID);
	}

	
	if (!m_cmbFonts.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		CRect(0, 0, 0, 0), this, ID_COMB_FONTNAME)) {
		return -1;
	}
	m_cmbFonts.SetDroppedWidth(300);
	m_cmbFonts.SetHooks();
	m_cmbFonts.ShowWindow(SW_SHOW);
	m_cmbFonts.SetBackGroundBmp(NULL, 0);
	InitFonts();

	if (!m_cmbFontSize.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS,
		CRect(0, 0, 0, 0), this, ID_COMB_FONTSIZE)) {
		return -1;
	}
	m_cmbFontSize.SetHooks();
	m_cmbFonts.SetDroppedWidth(300);
	m_cmbFontSize.ShowWindow(SW_SHOW);
	m_cmbFontSize.SetBackGroundBmp(NULL, 0);
	InitFontSize();

	
	m_pTextPropertiesGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pTextPropertiesGroup->SetBtnSpace(16);
	int nBtns = sizeof(g_ProptiesBtns) / sizeof(_FormatBtn);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TitleBtn* pBtn = new CAmdEdt_TitleBtn;
		CString csTip;
		if (g_ProptiesBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ProptiesBtns[i].uTipID);
		}
		pBtn->SetBmpWidth(24, 24);
		pBtn->SetMarginH(2);
		CString csIcon = CSkinManager::GetInstance()->GetSkinPath() + g_ProptiesBtns[i].pszIcon;
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, csIcon, g_ProptiesBtns[i].uCmdID);

		m_pTextPropertiesGroup->AddBtn(pBtn, g_ProptiesBtns[i].uCmdID);
	}
	m_pAlignGroup = new CAmdEdt_TextFormatGroup(this, FALSE);
	m_pAlignGroup->SetBtnSpace(2);
	
	nBtns = sizeof(g_AlignBtns) / sizeof(_FormatBtn);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_TextFormatBtn* pBtn = new CAmdEdt_TextFormatBtn;
		CString csTip;
		if (g_AlignBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_AlignBtns[i].uTipID);
		}
		pBtn->SetBmpWidth(20, 20);
		pBtn->SetMarginH(22);
		CString csIcon = CSkinManager::GetInstance()->GetSkinPath() + g_AlignBtns[i].pszIcon;
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, csIcon, g_AlignBtns[i].uCmdID);
		m_pAlignGroup->AddBtn(pBtn, g_AlignBtns[i].uCmdID);
	}
	m_pAlignGroup->SetBkClr(RGB(41, 165, 255), RGB(231, 235, 239), RGB(238,238,238));

	COLORREF clrs[] = { 0x000000, 0x903cf0, 0x377e47, 0x3f8ff4, 0xffc300, 0x894747 };
	m_pClrGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	m_pClrGroup->SetBtnSpace(2);
	nBtns = sizeof(g_ColorBtns) / sizeof(_FormatBtn);
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_ColorBtn* pBtn = i == 0 ? new CAmdEdt_ColorSelBtn : new CAmdEdt_ColorBtn;
		CString csTip;
		if (g_ColorBtns[i].uTipID > 0) {
			csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", g_ColorBtns[i].uTipID);
		}
		pBtn->SetClr(clrs[i]);
		
		pBtn->SetBmpWidth(32, 32);
		pBtn->CreateButton(NULL, csTip, CRect(0, 0, 0, 0), this, this, L"", g_ColorBtns[i].uCmdID);
		m_pClrGroup->AddBtn(pBtn, g_ColorBtns[i].uCmdID);
	}

	return 0;
}
void CAmdEdt_TextFormatView::OnClose()
{
	CView::OnClose();
}
void CAmdEdt_TextFormatView::OnDestroy()
{
	if (m_pCurFont) {
		m_pCurFont->DeleteObject();
		delete m_pCurFont;
		m_pCurFont = NULL;
	}
	if (m_fontLabel.GetSafeHandle()) {
		m_fontLabel.DeleteObject();
	}
	if (m_TipCtrl.GetSafeHwnd()) {
		m_TipCtrl.DestroyWindow();
	}
	CView::OnDestroy();
}
void CAmdEdt_TextFormatView::OnEditRedo()
{
	m_pAmdEdtDoc->GetUndo()->Redo();
}



void CAmdEdt_TextFormatView::OnEditUndo()
{
	m_pAmdEdtDoc->GetUndo()->Undo();
}
void CAmdEdt_TextFormatView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	int width = 0;
	int height = 0;
	CalcLayoutSize(width, height);
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent) {
		BOOL bVis = !pParent->IsExpand();
		m_pThmbnGroup->SetVisible(bVis);
		




		m_pTextPropertiesGroup->SetVisible(!bVis);

		m_pClrGroup->SetVisible(!bVis);
		m_pAlignGroup->SetVisible(!bVis);
		m_cmbFonts.ShowWindow(bVis ? SW_HIDE : SW_SHOW);
		m_cmbFontSize.ShowWindow(bVis ? SW_HIDE : SW_SHOW);

		
		int nBtns = m_pThmbnGroup->GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtn(i);
			if (pBtn) {
				CRect rcBtn;
				pBtn->GetRect(rcBtn);
				m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
			}
		}

		if (bVis) {
			return;
		}
	}

	
	float xScale = 0.f; float yScale = 0.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = 1.0f;
	CRect rcClient;
	this->GetClientRect(&rcClient);
	
	int fontcmb_width = width * 2 / 3;
	int fontsize_width = width / 3;
	CRect rcAlign = m_pAlignGroup->GetRect();
	




	CRect rcProp = m_pTextPropertiesGroup->GetRect();

	CRect rcFontCombo = m_rcFontLine;
	CRect rcFontSize = m_rcFontLine;
	rcFontCombo.right = rcProp.right - (rcProp.Width() / 3);
	rcFontCombo.bottom = rcFontCombo.top + 550;
	rcFontSize.left = rcProp.right - (rcProp.Width() / 3) + 16;
	
	rcFontSize.right = rcAlign.right;
	rcFontSize.bottom = rcFontCombo.top + 550;
	m_cmbFonts.MoveWindow(rcFontCombo);
	m_cmbFontSize.MoveWindow(rcFontSize);

	int nBtns = m_pTextPropertiesGroup->GetBtnCount();
	for (int j = 0; j < nBtns; j++) {
		CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtn(j);
		if (pBtn) {
			CRect rcBtn;
			pBtn->GetRect(rcBtn);
			m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
		}
	}

	nBtns = m_pAlignGroup->GetBtnCount();
	for (int j = 0; j < nBtns; j++) {
		CAmdEdt_TitleBtn* pBtn = m_pAlignGroup->GetBtn(j);
		if (pBtn) {
			CRect rcBtn;
			pBtn->GetRect(rcBtn);
			m_TipCtrl.AddTool(this, pBtn->GetTip(), rcBtn, pBtn->GetCmdID());
		}
	}
}


void CAmdEdt_TextFormatView::InitFonts()
{
	
	
	CString csDefaultFont = L"Arial";
	iAmdEdt_FontMapper* pDefaultMapper = theApp.GetFontMapper();
	if (pDefaultMapper) {
		csDefaultFont = pDefaultMapper->GetDefualtFontName();
	}

	
	
	



	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		int iFindFont = pFontMapper->FindFont(csDefaultFont);
		if (iFindFont >= 0) {
			LOGFONTW* p = pFontMapper->GetFontInfo(iFindFont);
			csDefaultFont = p->lfFaceName;
		}
		int nFonts = pFontMapper->GetFontCount();
		for (int i = 0; i < nFonts; i++) {
			const LOGFONTW* pLogFont = pFontMapper->GetFontInfo(i);
			if (pLogFont) {
				CString csFontName(pLogFont->lfFaceName);
				int iItem = m_cmbFonts.AddString(csFontName);
				m_cmbFonts.SetItemData(iItem, i);
				if (0 == csFontName.CompareNoCase(csDefaultFont)) {
					m_cmbFonts.SetCurSel(iItem);
					theApp.OnFontChanged(i);
				}
			}
			
		}
	}
}
void CAmdEdt_TextFormatView::InitFontSize()
{
	int nSizes = sizeof(_gFontSize) / sizeof(float);
	for (int i = 0; i < nSizes; i++) {
		float size = _gFontSize[i];
		CString cs;
		cs.Format(L"%.1f", size);
		int n = cs.GetLength();
		wchar_t c = cs.GetAt(n - 1);
		if (c == L'0') {
			int nSize = size;
			cs.Format(L"%d", nSize);
		}
		int iItem = m_cmbFontSize.AddString(cs);
		m_cmbFontSize.SetItemData(iItem, i);
		if (m_fFontSize == size) {
			m_cmbFontSize.SetCurSel(iItem);
			theApp.OnFontSizeChanged(i);
		}
	}
}
static UINT _CanCancelSelBtns[] = {ID_FORMAT_BOLD,ID_FORMAT_ITALIC, ID_FORMAT_UNDERLINE, 
ID_FORMAT_STRIKEOUT, ID_FORMAT_SUPSCRIPT, ID_FORMAT_SUBSCRIPT,ID_FORMAT_TEXTCOLOR
};
static BOOL _CanCacelSelState(UINT uID) {
	int nBtns = sizeof(_CanCancelSelBtns) / sizeof(UINT);
	for (int i = 0; i < nBtns; i++) {
		if (_CanCancelSelBtns[i] == uID) {
			return TRUE;
		}
	}
	return FALSE;
}
void CAmdEdt_TextFormatView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_ToolBtnGroup* pHiTestGroup = NULL;
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pHiTestGroup);
	if (pBtn) {
		pBtn->LButtonDown(point);
		
		return;
	}

	CWnd::OnLButtonDown(nFlags, point);
}

BOOL CAmdEdt_TextFormatView::IsGroup(CAmdEdt_TitleBtn* pBtn1, CAmdEdt_TitleBtn* pBtn2)
{
	if (NULL == pBtn1 || NULL == pBtn2) {
		return FALSE;
	}
	
	CAmdEdt_TextFormatGroup* pGroups[] = { m_pAlignGroup };
	int nGroups = sizeof(pGroups) / sizeof(CAmdEdt_TextFormatGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_TextFormatGroup* p = pGroups[i];
		if (p) {
			BOOL bExist1 = FALSE;
			BOOL bExist2 = FALSE;
			int nBtns = p->GetBtnCount();
			for (int j = 0; j < nBtns; j++) {
				CAmdEdt_TitleBtn* pBtn = p->GetBtn(j);
				if (pBtn == pBtn1) {
					bExist1 = TRUE;
				}
				if (pBtn == pBtn2) {
					bExist2 = TRUE;
				}
			}
			if (bExist1 && bExist2) {
				return TRUE;
			}
		}
		
	}
	return FALSE;
}
static int _GetCharsetFromCodePage() {
	int char_set = PDSDK_FONT_ANSI_CHARSET;
	int acp = GetACP();
	switch (acp)
	{
	case 932:
		char_set = PDSDK_FONT_SHIFTJIS_CHARSET;
		break;
	case 936:
		char_set = PDSDK_FONT_GB2312_CHARSET;
		break;
	case 949:
		char_set = PDSDK_FONT_HANGEUL_CHARSET;
		break;
	case 950:
		char_set = PDSDK_FONT_CHINESEBIG5_CHARSET;
		break;
	default:
		break;
	}
	return char_set;
}
void CAmdEdt_TextFormatView::UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
	float char_space, float word_space, float line_space)
{
	
	
	iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
	if (pFontMapper) {
		int iFont = -1;
		if (NULL == pFont) {
			int char_set = _GetCharsetFromCodePage();
			iFont = pFontMapper->FindFont(char_set);
		}
		else {
			iFont = pFontMapper->FindFont(pFont, -1, 0, bItalic, bBold, FALSE, FALSE);
		}

		if (iFont == -1) {
			
			const wchar_t* pszFontName = pFont->GetFamilyName();
			CString csFontName(pszFontName);
			if (csFontName.IsEmpty()) {
				pszFontName = pFont->GetBaseFont();
				csFontName = pszFontName;
			}
			if (csFontName.IsEmpty()) {
				pszFontName = pFont->GetFaceName();
				csFontName = pszFontName;
			}
			if (pszFontName) {
				if (pFont->IsEmbbedded()) {
					int nPos = csFontName.Find(L'+');
					if (nPos >= 0) {
						csFontName = csFontName.Right(csFontName.GetLength() - nPos - 1);
					}
					





					csFontName = pFontMapper->GetAltFaceName(csFontName);
				}
			}
			else {

			}
			m_cmbFonts.SetCurSel(iFont);
			if (-1 == iFont) {
				m_cmbFonts.m_csTitle = csFontName;
				m_cmbFonts.SetWindowText(csFontName);
				m_csFont = csFontName;
			}
			
			
			
		}
		else {
			int nItems = m_cmbFonts.GetCount();
			for (int i = 0; i < nItems; i++) {
				long n = m_cmbFonts.GetItemData(i);
				if (n == iFont) {
					m_cmbFonts.SetCurSel(i);
					
					break;
				}
			}

		}
	}
	SetFontSize(font_size);
	SetAlign(align);
	SetItalic(bItalic);
	SetBold(bBold);
	SetUnerline(bUnderline);
	SetStrikeout(bStrikeout);
	SetScript(nScript);
	SetCharSpace(char_space);
	
	SetLineSpace(line_space);
	
	int a, r, g, b;
	a = COLOR_ARGB_A(clrText);
	r = COLOR_ARGB_R(clrText);
	g = COLOR_ARGB_G(clrText);
	b = COLOR_ARGB_B(clrText);
	COLORREF clr = COLOR_MAKERGB(r, g, b);
	SetTextColor(clr);
}
void CAmdEdt_TextFormatView::OnThumbFontChange(int iFont)
{
	m_cmbFonts.SetCurSel(iFont);
}
void CAmdEdt_TextFormatView::OnThumbFontSizeChange(int iFontSize)
{
	m_cmbFontSize.SetCurSel(iFontSize);
}
void CAmdEdt_TextFormatView::OnThumbAlignChange(int nAlign)
{
	SetAlign(nAlign);
}
void CAmdEdt_TextFormatView::OnThumbTextClrChange(COLORREF clr)
{
	SetTextColor(clr);

	
	int r, g, b;
	r = COLOR_GetRValue(clr);
	g = COLOR_GetGValue(clr);
	b = COLOR_GetBValue(clr);
	unsigned int color = COLOR_ARGB_MAKE(255, r, g, b);
	theApp.OnFontClrChanged(color);
}

void CAmdEdt_TextFormatView::OnLButtonUp(UINT nFlags, CPoint point)
{
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	CAmdEdt_ToolBtnGroup* pFindGroup = NULL;
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pFindGroup);
	if (pBtn) {
		if (pFindGroup == m_pAlignGroup) {
			if (pBtn != m_pCurSelBtn) {
				int nAlignBtns = m_pAlignGroup->GetBtnCount();
				
				for (int i = 0; i < nAlignBtns; i++) {
					CAmdEdt_TitleBtn* p = m_pAlignGroup->GetBtn(i);
					if (p->IsCheck()) {
						p->SetCheck(FALSE);
					}
				}

				pBtn->SetCheck(TRUE);
				m_pCurSelBtn = pBtn;
			}
		}
		else if (pFindGroup == m_pClrGroup) {
			if (pBtn != m_pCurSelBtn) {
				int nClrBtns = m_pClrGroup->GetBtnCount();
				
				for (int i = 0; i < nClrBtns; i++) {
					CAmdEdt_TitleBtn* p = m_pClrGroup->GetBtn(i);
					if (p->IsCheck()) {
						p->SetCheck(FALSE);
					}
				}

				pBtn->SetCheck(TRUE);
				m_pCurSelBtn = pBtn;
			}
		}
		else {
			
			
			if (pParent && pParent->IsExpand()) {
				pBtn->SetCheck(!pBtn->IsCheck());
			}
		}
		pBtn->LButtonUp(point);
		
		return;
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_TextFormatView::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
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
	


	CAmdEdt_ToolBtnGroup* pFindGroup = NULL;
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point, pFindGroup);
	if (pBtn != m_pCurHoveringBtn) {
		if (m_pCurHoveringBtn) {
			m_pCurHoveringBtn->MouseLeave();
			m_pCurHoveringBtn = NULL;
		}
		if (pBtn) {
			m_pCurHoveringBtn = pBtn;
			m_pCurHoveringBtn->MouseHover();
		}
		
		if (pBtn) {
			int iFont = m_iCurHoveringFontItem;
			int iFontSize = m_iCurHoveringFontSizeItem;
			InitHoveringData();
			int iSelFont = m_cmbFonts.GetCurSel();
			m_iCurHoveringFontItem = iSelFont >= 0 ? m_cmbFonts.GetItemData(iSelFont) : iFont;
			int iSelSize = m_cmbFontSize.GetCurSel();
			m_iCurHoveringFontSizeItem = iSelSize >= 0 ? m_cmbFontSize.GetItemData(iSelSize) : iFontSize;

			switch (pBtn->GetCmdID()) {
			case ID_RP_TEXT_CORLOR1:
			case ID_RP_TEXT_CORLOR2:
			case ID_RP_TEXT_CORLOR3:
			case ID_RP_TEXT_CORLOR4:
			case ID_RP_TEXT_CORLOR5:
			case ID_FORMAT_TEXTCOLOR:
			{
				CAmdEdt_ColorBtn* pClrBtn = (CAmdEdt_ColorBtn*)pBtn;
				m_clrCurHovering = pClrBtn->GetClr();
				break;
			}
			case ID_FORMAT_UNDERLINE:
				m_bCurHoveringUnderline = TRUE;
				break;
			case ID_FORMAT_STRIKEOUT:
				m_bCurHoveringStrikeout = TRUE;
				break;
			case ID_FORMAT_BOLD:
				m_bHoveringBold = TRUE;
				break;
			case ID_FORMAT_ITALIC:
				m_bHoveringItalic = TRUE;
				break;
			}
		}
		else {
		
		
			InitHoveringData();
		
		}
		
		
		Invalidate();
	}

}
CAmdEdt_TitleBtn* CAmdEdt_TextFormatView::HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pFindGroup)
{
	CAmdEdt_RightPanelView* pParent = (CAmdEdt_RightPanelView*)this->GetParent();
	if (pParent && !pParent->IsExpand()) {
		if (m_pThmbnGroup) {
			CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtn(point);
			if (pBtn) {
				pFindGroup = m_pThmbnGroup;
				return pBtn;
			}
		}
	}

	CAmdEdt_ToolBtnGroup* pGroups[] = { m_pTextPropertiesGroup, m_pAlignGroup, m_pClrGroup };
	int nGroups = sizeof(pGroups) / sizeof(CAmdEdt_ToolBtnGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_ToolBtnGroup* pGroup = pGroups[i];
		if (pGroup) {
			
			CAmdEdt_TitleBtn* pBtn = pGroup->GetBtn(point);
			if (pBtn) {
				pFindGroup = pGroup;
				return pBtn;
			}
		}
	}
	return NULL;
}
BOOL CAmdEdt_TextFormatView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{

	return TRUE;
}
void CAmdEdt_TextFormatView::OnRButtonDown(UINT nFlags, CPoint point)
{
	

}
void CAmdEdt_TextFormatView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	











}
LRESULT CAmdEdt_TextFormatView::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	if (m_pCurHoveringBtn) {
		m_pCurHoveringBtn->MouseLeave();
	}
	m_pCurHoveringBtn = NULL;

	if (!m_rcDemoArea.IsRectEmpty()) {
		InvalidateRect(m_rcDemoArea);
	}
	return 0;
}
LRESULT CAmdEdt_TextFormatView::OnMouseHover(WPARAM wParam, LPARAM lParam)
{

	CWnd::OnMouseLeave();
	return 0;
}

void CAmdEdt_TextFormatView::OnTimer(UINT_PTR nIDEvent)
{

	CView::OnTimer(nIDEvent);
}

void CAmdEdt_TextFormatView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	CAmdEdt_RightPanelView* pPanel = (CAmdEdt_RightPanelView*)this->GetParent();
	if (nChar == VK_F11 || nChar == VK_ESCAPE) {
		
		pPanel->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	if (nChar == L'P') {
		BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
		if (bC) {
			pPanel->m_pPDFView->OnFilePrint();
		}
	}
}
void CAmdEdt_TextFormatView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	SCROLLINFO scrollinfo;
	scrollinfo.cbSize = sizeof(SCROLLINFO);
	scrollinfo.fMask = SIF_ALL;
	GetScrollInfo(SB_VERT, &scrollinfo);
	


	CRect rc;
	GetClientRect(&rc);

	BOOL bUpdateView = TRUE;
	switch (nSBCode) {
	case SB_LINEDOWN:

		break;
	case SB_LINEUP:

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:

		break;

	case SB_TOP:

		break;
	case SB_THUMBTRACK:
	{

		break;
	}
	case SB_THUMBPOSITION:
	{
		break;
	}
	default:
		break;
	}


	








	
	
	
}


LRESULT CAmdEdt_TextFormatView::OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam) {
	int ctrlID = (int)wParam;
	
	if (ctrlID == ID_COMB_FONTNAME) {
		int iSel = m_cmbFonts.GetCurSel();
		if (iSel > 0) {
			int iFont = m_cmbFonts.GetItemData(iSel);
			theApp.OnFontChanged(iFont);
			m_iCurHoveringFontItem = iFont;
		}
		
	}
	else if (ctrlID == ID_COMB_FONTSIZE) {
		int iSel = m_cmbFontSize.GetCurSel();
		int n = m_cmbFontSize.GetItemData(iSel);
		int nSizes = sizeof(_gFontSize) / sizeof(float);
		if (n >= 0 && n < nSizes) {
			m_fFontSize = _gFontSize[n];
			theApp.OnFontSizeChanged(m_fFontSize);
			m_iCurHoveringFontSizeItem = n;
		}
		
	}
	return 0;
}
void CAmdEdt_TextFormatView::OnCbnKillfocusComboFontSize()
{
	CComboBox* pCmbFont = (CComboBox*)GetDlgItem(ID_COMB_FONTSIZE);
	if (pCmbFont) {
		CString csSize;
		pCmbFont->GetWindowText(csSize);
		m_fFontSize = _wtof((LPCWSTR)csSize);
		theApp.OnFontSizeChanged(m_fFontSize);
	}
}
LRESULT CAmdEdt_TextFormatView::OnUserMsgComboItemOvering(WPARAM wParam, LPARAM lParam)
{
	int nItem = lParam;
	int nID = wParam;

	if (nItem >= 0) {
		if (nID == ID_COMB_FONTSIZE) {
			if (m_iCurHoveringFontSizeItem != nItem) {
				CComboBox* pCmbFont = (CComboBox*)GetDlgItem(ID_COMB_FONTSIZE);
				if (pCmbFont) {
					int n = pCmbFont->GetItemData(nItem);
					int nSizes = sizeof(_gFontSize) / sizeof(float);
					if (n >= 0 && n < nSizes) {
					
						m_iCurHoveringFontSizeItem = nItem;
						if (!m_rcDemoArea.IsRectEmpty()) {
							this->InvalidateRect(m_rcDemoArea);
						}
						
					}

				}
			}
			
		}
		else if (nID == ID_COMB_FONTNAME) {
			if (m_iCurHoveringFontItem != nItem) {
				CComboBox* pCmbFont = (CComboBox*)GetDlgItem(ID_COMB_FONTNAME);
				if (pCmbFont) {
					int n = pCmbFont->GetItemData(nItem);
					iAmdEdt_FontMapper* pFontMapper = theApp.GetFontMapper();
					if (pFontMapper) {
						int nFonts = pFontMapper->GetFontCount();
						if (n >= 0 && n < nFonts) {
							m_iCurHoveringFontItem = nItem;
							if (!m_rcDemoArea.IsRectEmpty()) {
								this->InvalidateRect(m_rcDemoArea);
							}

						}
					}
				}
			}
		}
		
	}
	return 0;
}
void CAmdEdt_TextFormatView::OnFontSizeUp()
{
	
	int nSizes = sizeof(_gFontSize) / sizeof(float);
	for (int i = 0; i < nSizes; i++) {
		if (m_fFontSize == _gFontSize[i]) {
			if (i + 1 < nSizes) {
				m_fFontSize = _gFontSize[i + 1];
				break;
			}
		}
		else if (_gFontSize[i] > m_fFontSize) {
			m_fFontSize = _gFontSize[i];
			break;
		}
	}
	theApp.OnFontSizeChanged(m_fFontSize);
}
void CAmdEdt_TextFormatView::OnFontSizeDown()
{
	
	int nSizes = sizeof(_gFontSize) / sizeof(float);
	for (int i = 0; i < nSizes; i++) {
		if (m_fFontSize = _gFontSize[i]) {
			if (i - 1 >= 0) {
				m_fFontSize = _gFontSize[i - 1];
				break;
			}
		}
		else if (m_fFontSize < _gFontSize[i]) {
			m_fFontSize = _gFontSize[i];
			break;
		}
	}
	theApp.OnFontSizeChanged(m_fFontSize);
}
void CAmdEdt_TextFormatView::OnBold()
{
	
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_BOLD);
	if (pBtn) {
		m_bBold = pBtn->IsCheck();
	}
	theApp.OnBoldChanged(m_bBold);
}
void CAmdEdt_TextFormatView::OnItalic() {
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_ITALIC);
	if (pBtn) {
		m_bItalic = pBtn->IsCheck();
	}
	theApp.OnItalicChanged(m_bItalic);
}
void CAmdEdt_TextFormatView::OnUnderline() {
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_UNDERLINE);
	if (pBtn) {
		m_bUnderline = pBtn->IsCheck();
	}
	theApp.OnUnderlineChanged(m_bUnderline);
}
void CAmdEdt_TextFormatView::OnStrikeout() {
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_STRIKEOUT);
	if (pBtn) {
		m_bStrikeout = pBtn->IsCheck();
	}
	theApp.OnStrikeoutChanged(m_bStrikeout);
}
void CAmdEdt_TextFormatView::OnColor()
{
	CAmdEdt_ColorSelBtn* pBtn = (CAmdEdt_ColorSelBtn*)m_pClrGroup->GetBtnByCmdID(ID_FORMAT_TEXTCOLOR);
	if (pBtn) {
		m_clrText = pBtn->GetClr();
		
		int r, g, b;
		r = GetRValue(m_clrText);
		g = GetGValue(m_clrText);
		b = GetBValue(m_clrText);
		unsigned int clr = COLOR_ARGB_MAKE(255, r, g, b);
		theApp.OnFontClrChanged(clr);
	}
	
}
void CAmdEdt_TextFormatView::OnColorX(UINT uBtnID)
{
	CAmdEdt_ColorBtn* pBtn = (CAmdEdt_ColorBtn*)m_pClrGroup->GetBtnByCmdID(uBtnID);
	if (pBtn) {
		m_clrText = pBtn->GetClr();
		
		int r, g, b;
		r = COLOR_GetRValue(m_clrText);
		g = COLOR_GetGValue(m_clrText);
		b = COLOR_GetBValue(m_clrText);
		unsigned int clr = COLOR_ARGB_MAKE(255, r, g, b);
		theApp.OnFontClrChanged(clr);
	}
}
void CAmdEdt_TextFormatView::OnColor1()
{
	OnColorX(ID_RP_TEXT_CORLOR1);
}
void CAmdEdt_TextFormatView::OnColor2()
{
	OnColorX(ID_RP_TEXT_CORLOR2);
}
void CAmdEdt_TextFormatView::OnColor3()
{
	OnColorX(ID_RP_TEXT_CORLOR3);
}
void CAmdEdt_TextFormatView::OnColor4()
{
	OnColorX(ID_RP_TEXT_CORLOR4);
}
void CAmdEdt_TextFormatView::OnColor5()
{
	OnColorX(ID_RP_TEXT_CORLOR5);
}
void CAmdEdt_TextFormatView::OnAlignLeft()
{
	m_nAlign = PARA_ALIGN_LEFT;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_TextFormatView::OnAlignCenter() {
	m_nAlign = PARA_ALIGN_CENTER;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_TextFormatView::OnAlignRight() {
	m_nAlign = PARA_ALIGN_RIGHT;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_TextFormatView::OnAlignAdjusty() {
	m_nAlign = PARA_ALIGN_ADJUST;
	theApp.OnAlignChanged(m_nAlign);
}
void CAmdEdt_TextFormatView::OnSupperScript()
{
	int nScript = m_nScript == 1 ? 0 : 1;
	SetScript(nScript);
	theApp.OnScriptChanged(m_nScript);

}
void CAmdEdt_TextFormatView::OnSubScript()
{
	int nScript = m_nScript == 2 ? 0 : 2;
	SetScript(nScript);
	theApp.OnScriptChanged(m_nScript);
}
void CAmdEdt_TextFormatView::OnCharSpace() {}
void CAmdEdt_TextFormatView::OnLineSpace() {}

void CAmdEdt_TextFormatView::OnThumbFont()
{
	CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_TEXTFONT);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
		CThumbBaseDlg dlg(this, rcBtn, TRUE);
		dlg.m_iCurSelFont = m_cmbFonts.GetCurSel();
		dlg.m_csFont = m_csFont;
		dlg.m_pFormatWnd = this;
		dlg.m_nView = 0;
		dlg.SetChild(IDD_THUMBFONT);
	
		dlg.DoModal();
		
	}
	
}
void CAmdEdt_TextFormatView::OnThumbFontsize()
{
	CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_TEXTFONTSIZE);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
		CThumbBaseDlg dlg(this, rcBtn, TRUE);
		dlg.m_iCurSelFontSize = m_cmbFontSize.GetCurSel();
		dlg.m_csFontSize = m_csFontSize;
		m_cmbFontSize.GetWindowText(dlg.m_csFontSize);
		dlg.SetChild(IDD_THUMBFONTSIZE);
		dlg.m_pFormatWnd = this;
		dlg.m_nView = 0;
		
		dlg.DoModal();

	}
}
void CAmdEdt_TextFormatView::OnThumbAlign()
{
	CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_TEXTALIGN);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
		CThumbBaseDlg dlg(this, rcBtn, TRUE);
		dlg.m_nAlign = m_nAlign;
		dlg.SetChild(IDD_THUMBALIGN);
		dlg.m_pFormatWnd = this;
		dlg.m_nView = 0;
		
		dlg.DoModal();

	}
	
	
}
void CAmdEdt_TextFormatView::OnThumbFontClr()
{
	CAmdEdt_TitleBtn* pBtn = m_pThmbnGroup->GetBtnByCmdID(ID_PANEL_THUBN_TEXTCOLOR);
	if (pBtn) {
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		this->ClientToScreen(rcBtn);
		CThumbBaseDlg dlg(this, rcBtn, TRUE);
		dlg.m_Color = m_clrText;
		dlg.SetChild(IDD_THUMBCOLOR);
		dlg.m_pFormatWnd = this;
		dlg.m_nView = 0;
		
		dlg.DoModal();

	}
	
}


void CAmdEdt_TextFormatView::SetScript(int nScript)
{
	if (m_nScript == nScript) {
		return;
	}
	m_nScript = nScript;

	CAmdEdt_TitleBtn* pSupperBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_SUPSCRIPT);
	if (pSupperBtn) {
		pSupperBtn->SetCheck(m_nScript == SCRIPT_SUPPER);
	}
	CAmdEdt_TitleBtn* pSubBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_SUBSCRIPT);
	if (pSubBtn) {
		pSubBtn->SetCheck(m_nScript == SCRIPT_SUB);
	}
}
void CAmdEdt_TextFormatView::SetAlign(int nAlign)
{
	m_nAlign = nAlign;
	CAmdEdt_TitleBtn* pLeftBtn = m_pAlignGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_LEFT);
	if (pLeftBtn) {
		pLeftBtn->SetCheck(m_nAlign == PARA_ALIGN_LEFT);
	}
	CAmdEdt_TitleBtn* pCenterBtn = m_pAlignGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_CENTER);
	if (pCenterBtn) {
		pCenterBtn->SetCheck(m_nAlign == PARA_ALIGN_CENTER);
	}
	CAmdEdt_TitleBtn* pRightBtn = m_pAlignGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_RIGHT);
	if (pRightBtn) {
		pRightBtn->SetCheck(m_nAlign == PARA_ALIGN_RIGHT);
	}
	CAmdEdt_TitleBtn* pAdjustBtn = m_pAlignGroup->GetBtnByCmdID(ID_FORMAT_ALIGN_ADJUST);
	if (pAdjustBtn) {
		pAdjustBtn->SetCheck(m_nAlign == PARA_ALIGN_ADJUST);
	}
}
void CAmdEdt_TextFormatView::SetCharSpace(float space)
{
	m_fCharSpace = space;
}
void CAmdEdt_TextFormatView::SetLineSpace(float space)
{
	m_fLineSpace = space;
}
void CAmdEdt_TextFormatView::EnableBtn(UINT nCmdID, BOOL bEnable) {
	CAmdEdt_ToolBtnGroup* pGroups[] = { m_pTextPropertiesGroup, m_pAlignGroup, m_pClrGroup };
	int nGroups = sizeof(pGroups) / sizeof(CAmdEdt_ToolBtnGroup*);
	for (int i = 0; i < nGroups; i++) {
		CAmdEdt_ToolBtnGroup* pGroup = pGroups[i];
		if (pGroup) {
			CAmdEdt_TitleBtn* pBtn = pGroup->GetBtnByCmdID(nCmdID);
			if (pBtn) {
				pBtn->EnableButton(bEnable);
				return;
			}
		}
	}
}
void CAmdEdt_TextFormatView::SetBold(BOOL bBold)
{
	if (m_bBold == bBold) {
		return;
	}
	m_bBold = bBold;
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_BOLD);
	if (pBtn) {
		pBtn->SetCheck(m_bBold);
	}
}
void CAmdEdt_TextFormatView::SetItalic(BOOL bItalic)
{
	if (m_bItalic == bItalic) {
		return;
	}
	m_bItalic = bItalic;
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_ITALIC);
	if (pBtn) {
		pBtn->SetCheck(m_bItalic);
	}
}
void CAmdEdt_TextFormatView::SetTextColor(COLORREF clr)
{
	if (m_clrText == clr) {
		return;
	}
	m_clrText = clr;
	CAmdEdt_ColorSelBtn* pBtn = (CAmdEdt_ColorSelBtn*)m_pClrGroup->GetBtnByCmdID(ID_FORMAT_TEXTCOLOR);
	if (pBtn) {
		
		
		pBtn->SetClr(m_clrText);
		CRect rcBtn;
		pBtn->GetRect(rcBtn);
		rcBtn.InflateRect(4, 4);
		this->InvalidateRect(rcBtn);
	}
}
void CAmdEdt_TextFormatView::SetUnerline(BOOL bUnder)
{
	if (m_bUnderline == bUnder) {
		return;
	}
	m_bUnderline = bUnder;
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_UNDERLINE);
	if (pBtn) {
		pBtn->SetCheck(m_bUnderline);
	}
}
void CAmdEdt_TextFormatView::SetStrikeout(BOOL bStrikeout)
{
	if (m_bStrikeout == bStrikeout) {
		return;
	}
	m_bStrikeout = bStrikeout;
	CAmdEdt_TitleBtn* pBtn = m_pTextPropertiesGroup->GetBtnByCmdID(ID_FORMAT_STRIKEOUT);
	if (pBtn) {
		pBtn->SetCheck(m_bStrikeout);
	}
}
void CAmdEdt_TextFormatView::SetFont(const CString& csFontName)
{

}

void CAmdEdt_TextFormatView::SetFontSize(float size)
{
	m_fFontSize = size;
	BOOL bSetTextOnly = TRUE;
	int nItems = m_cmbFontSize.GetCount();
	for (int i = 0; i < nItems; i++) {
		int data = m_cmbFontSize.GetItemData(i);
		float font_size = _gFontSize[data];
		if (font_size == m_fFontSize) {
			m_cmbFontSize.SetCurSel(i);
			bSetTextOnly = FALSE;
			break;
		}
	}
	if (bSetTextOnly) {
		CString cs;
		cs.Format(L"%.1f", size);
		int n = cs.GetLength();
		wchar_t c = cs.GetAt(n - 1);
		if (c == L'0') {
			int nSize = size;
			cs.Format(L"%d", nSize);
		}
		m_cmbFontSize.SetCurSel(-1);
		m_cmbFontSize.m_csTitle = cs;
		m_cmbFontSize.SetWindowText(cs);
		m_csFontSize = cs;
	}
}
