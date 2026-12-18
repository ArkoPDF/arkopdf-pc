#include "pch.h"
#include "CloudFileWnd.h"
#include "CloudFileList.h"
#include "../homepage.h"

#include "../titlebar/mainfrm_titlebtns.h"
#include "../ui_style.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "../AmindPDF.h"
#include "../FileMgr/FileDateMgr.h"

CAmdEdt_CloudFileWnd::CAmdEdt_CloudFileWnd()
{
	m_bHovringFileOpenBlock = FALSE;
	m_bClickFileOpenBlock = FALSE;
	m_pFileList = NULL;
	m_pUploadGroup = NULL;
	m_pUpBmp = NULL;
	m_pCurMouseOverBtn = NULL;
}
CAmdEdt_CloudFileWnd::~CAmdEdt_CloudFileWnd()
{
	
}
void CAmdEdt_CloudFileWnd::OnAfterLogout()
{
	if (m_pFileList) {
		m_pFileList->OnAfterLogout();
	}
}
BEGIN_MESSAGE_MAP(CAmdEdt_CloudFileWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	
	

ON_COMMAND(ID_FILE_OPEN, OnUploadFile)
	ON_WM_SHOWWINDOW()

END_MESSAGE_MAP()

struct _UpGroupBtn {
	int uCmdID;
	int uTitleID;
	UINT uTipID;
	LPCWSTR pszIcon;
};

static _UpGroupBtn g_upGroup[] = { {ID_FILE_OPEN, IDS_HOMEPAGE_SELECTFILE, 0, L"HomeTools\\OpenArrow.pdf"} };
static IPDF_DIBitmap* _LoadPDFPageBmp(const CString& csImg, int iPage, int width, int height)
{
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	IPDF_Page* pPage = pDoc->GetPage(iPage);
	pPage->ParseContent();

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
	pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(pPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	pRender->Render(pBmp, pCTM, &opt);

	pCTM->Release();
	pRender->Release();
	pPage->Release();
	
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
	return pBmp;
}
int CAmdEdt_CloudFileWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	LOGFONT lfFont;
	memset(&lfFont, 0, sizeof(lfFont));
	VERIFY(SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof(LOGFONT), &lfFont, 0));
	
	CString csFamily = FONT_MAIN_USED;
	int acp = GetACP();
	switch (acp) {
	case 874:
		csFamily = L"Leelawadee UI";
		break;
	case 932:
		csFamily = L"Meiryo";
		break;
	case 936:
		csFamily = L"Microsoft Yahei UI";
		break;
	case 949:
		csFamily = L"Malgun Gothic";
		break;
	case 950:
		csFamily = L"Microsoft JhenHei UI";
		break;
	default:
		break;
	}
	
	memset(lfFont.lfFaceName, 0, sizeof(lfFont.lfFaceName));
	memcpy(lfFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));

	if (lfFont.lfHeight < 0) {
		lfFont.lfHeight *= -1;
	}
	long weight = lfFont.lfHeight;
	lfFont.lfWeight = FW_NORMAL;
	
	lfFont.lfHeight = weight * 2;
	m_fontBlockTitle.CreateFontIndirect(&lfFont);
	lfFont.lfHeight -= 6;
	m_fontOpenTip.CreateFontIndirect(&lfFont);
	

	CString csUp = L"";
	m_pUpBmp = _LoadPDFPageBmp(csUp, 0, 64, 64);

	m_pUploadGroup = new CAmdEdt_ToolBtnGroup(this, FALSE);
	int nBtns = sizeof(g_upGroup) / sizeof(_UpGroupBtn);
	for (int i = 0; i < nBtns; i++) {
		CHomePageOpenBtn* pBtn = new CHomePageOpenBtn;
		pBtn->SetBmpWidth(24, 24);
		
		
		pBtn->SetTextClr(RGB(255, 255, 255));
		pBtn->SetTextHoverClr(RGB(255, 255, 255));
		pBtn->SetBgClr(RGB(235, 146, 219));
		
		pBtn->CreateButton(L"", NULL, CRect(0, 0, 0, 0), this, NULL, L"", g_upGroup[i].uCmdID);
		m_pUploadGroup->AddBtn(pBtn, g_upGroup[i].uCmdID);
	}

	m_pFileList = new CAmdEdt_CloudFileList();
	m_pFileList->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0);
	
	return 0;
}

BOOL CAmdEdt_CloudFileWnd::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_CloudFileWnd::OnDestroy()
{
	CWnd::OnDestroy();
	
	if (m_pUploadGroup) {
		delete m_pUploadGroup;
		m_pUploadGroup = NULL;
	}
	
	if (m_pUpBmp) {
		m_pUpBmp->Release();
		m_pUpBmp = NULL;
	}

	if (m_fontOpenTip.GetSafeHandle()) {
		m_fontOpenTip.DeleteObject();
	}
	
	if (m_fontBlockTitle.GetSafeHandle()) {
		m_fontBlockTitle.DeleteObject();
	}
	if (m_pFileList) {
		m_pFileList->DestroyWindow();
		delete m_pFileList;
		m_pFileList = NULL;
	}
}

static void _DrawRoundRectange(Gdiplus::Graphics& g, float x, float y, float Width, float Height, float arcSize, Color lineColor, float lineWidth, BOOL bBord, BOOL bDash, BOOL fillPath, Color fillColor)
{
	
	float hew = Width / arcSize / 2;
	float heh = Height / arcSize / 2;

	
	if (fabs(hew - heh) > 10) {
		hew = heh = hew > heh ? heh : hew;
	}

	
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);


	
	GraphicsPath roundRectPath;

	
	roundRectPath.AddLine(x + hew, y, x + Width - hew, y);  
	roundRectPath.AddArc(x + Width - 2 * hew, y, 2 * hew, 2 * heh, 270, 90); 

	roundRectPath.AddLine(x + Width, y + heh, x + Width, y + Height - heh);  
	roundRectPath.AddArc(x + Width - 2 * hew, y + Height - 2 * heh, 2 * hew, 2 * heh, 0, 90); 

	roundRectPath.AddLine(x + Width - hew, y + Height, x + hew, y + Height);  
	roundRectPath.AddArc(x, y + Height - 2 * heh, 2 * hew, 2 * heh, 90, 90); 

	roundRectPath.AddLine(x, y + Height - heh, x, y + heh);  
	roundRectPath.AddArc(x, y, 2 * hew, 2 * heh, 180, 90); 


	
	if (fillPath) {
		
		SolidBrush brush(fillColor);

		
		g.FillPath(&brush, &roundRectPath);

	}

	if (bBord) {
		
		Pen pen(lineColor, lineWidth);
		
		if (bDash) {
			pen.SetDashStyle(DashStyleDash);
		}


		
		g.DrawPath(&pen, &roundRectPath);
	}

}
void CAmdEdt_CloudFileWnd::OnPaint()
{
	float xScale = 1.f; float yScale = 1.f;
	
	theApp.GetScreenZoomFactor(xScale, yScale);
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top,
		rcClient.Width(), rcClient.Height(), RGB(255, 255, 255));
	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	


	
	Color clrHov;
	clrHov.SetFromCOLORREF(CLR_HOME_OPENBLOCK_BORDER_HOVER);
	Color clrN;
	clrN.SetFromCOLORREF(CLR_HOME_OPENBLOCK_BORDER_NORMAL);
	Color clrBg;
	clrBg.SetFromCOLORREF(CLR_HOME_OPENBLOCK_BG);
	_DrawRoundRectange(g, m_rcUploadBlock.left, m_rcUploadBlock.top, m_rcUploadBlock.Width(), m_rcUploadBlock.Height(),
		10.f*xScale+0.5f, m_bHovringFileOpenBlock ? clrHov : clrN, 2.f*xScale + 0.5f, TRUE, TRUE, TRUE, clrBg);


	
	
	int bmpH = 64.f*xScale + 0.5f;
	int x_text = m_rcUploadBlock.left + 32.f*xScale + 0.5f;
	int y_text = m_rcUploadBlock.top + (m_rcUploadBlock.Height() - m_pUpBmp->GetHeight()) / 2;
	if (m_pUpBmp) {
		pWinDC->SetDIBits(m_pUpBmp, m_rcUploadBlock.left + 32.f*xScale + 0.5f, y_text);
		x_text += m_pUpBmp->GetWidth();
		x_text += (12.f*xScale + 0.5f);
		bmpH = m_pUpBmp->GetHeight();
	}

	
	CFont* pOldFont = (CFont*)memDC.SelectObject(&m_fontBlockTitle);
	COLORREF clrOld = memDC.SetTextColor(RGB(51, 51, 51));
	CRect rcOpen;
	CRect rcCalc;
	CString csOpenBlockTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOME_UPLOADFILES);
	memDC.DrawText(csOpenBlockTitle, rcCalc, DT_CALCRECT);
	rcOpen.left = x_text;
	rcOpen.top = y_text;
	rcOpen.right = x_text + rcCalc.Width();
	rcOpen.bottom = y_text + rcCalc.Height();
	memDC.DrawText(csOpenBlockTitle, rcOpen, DT_LEFT | DT_SINGLELINE);
	memDC.SelectObject(&m_fontOpenTip);
	CRect rcTip = rcOpen;
	rcTip.top = rcOpen.bottom + 1;
	rcTip.bottom = y_text + bmpH;
	rcTip.right = m_rcUploadBlock.right;
	memDC.SetTextColor(RGB(151, 151, 151));
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOME_UPLOADFILE_DESC);
	memDC.DrawText(csTip, rcTip, DT_LEFT | DT_BOTTOM | DT_SINGLELINE);
	memDC.SetTextColor(clrOld);
	memDC.SelectObject(pOldFont);
	
	if (m_pUploadGroup) {
		CRect rcOpen = m_pUploadGroup->GetRect();
		CRect rcInflat = rcOpen;
		rcInflat.InflateRect(2.f*xScale + 0.5f, 2.f*xScale + 0.5f);

	}

	
	if (m_pUploadGroup) {
		m_pUploadGroup->DrawBtns(g, &memDC, pWinDC);
	}
	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CAmdEdt_CloudFileWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	CRect rcClient;
	this->GetClientRect(rcClient);

	float xScale = 0; float yScale = 0;
	theApp.GetCurDPIScale(xScale, yScale);
	int nOpenBlockHeight = 106.f*xScale + 0.5f;
	int nTopMargin = 40.f*xScale + 0.5f;
	int nSpaceWnd = 60.f*xScale + 0.5f;
	int nPaddingH = 60.f*xScale + 0.5f;
	int nBlockSpaceV = 60.f*xScale + 0.5f;
	int w = rcClient.Width() - nPaddingH * 2;
	m_rcUploadBlock = CRect(nPaddingH, nTopMargin, nPaddingH + w, nTopMargin + nOpenBlockHeight);
	if (m_pUploadGroup) {
		CPoint pt;
		pt.x = m_rcUploadBlock.right - (84.f*xScale + 0.5f);
		pt.y = m_rcUploadBlock.top + (m_rcUploadBlock.Height() - (24.f*xScale + 0.5f)) / 2;
		m_pUploadGroup->SetStartPos(pt, TRUE);
	}
	int y = m_rcUploadBlock.bottom + nBlockSpaceV;
	CRect rcList(nPaddingH, y, nPaddingH + w, rcClient.bottom - nSpaceWnd);
	if (m_pFileList) {
		m_pFileList->MoveWindow(rcList);
	}
	y = rcList.bottom + nBlockSpaceV;
}

CAmdEdt_TitleBtn* CAmdEdt_CloudFileWnd::HitTestBtns(const CPoint& point)
{
	if (m_pUploadGroup) {
		CAmdEdt_TitleBtn* pBtn = m_pUploadGroup->GetBtn(point);
		if (pBtn) {
			return pBtn;
		}
	}
	
	return NULL;
}
void CAmdEdt_CloudFileWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		pBtn->LButtonDown(point);
		
		return;
	}
	if (m_rcUploadBlock.PtInRect(point)) {
		m_bClickFileOpenBlock = TRUE;
	}
	CWnd::OnLButtonDown(nFlags, point);
}
void CAmdEdt_CloudFileWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcUploadBlock.PtInRect(point) && m_bClickFileOpenBlock) {
		OnUploadFile();
		CWnd::OnLButtonUp(nFlags, point);
		return;
	}
	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn) {
		pBtn->LButtonUp(point);
		return;
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CAmdEdt_CloudFileWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	
	if (m_rcUploadBlock.PtInRect(point)) {
		if (!m_bHovringFileOpenBlock) {
			m_bHovringFileOpenBlock = TRUE;
			if (m_pUploadGroup)m_pUploadGroup->Offset(10, 0);
			InvalidateRect(m_rcUploadBlock);
		}
	}
	else {
		if (m_bHovringFileOpenBlock) {
			m_bHovringFileOpenBlock = FALSE;
			if (m_pUploadGroup)m_pUploadGroup->Offset(-10, 0);
			InvalidateRect(m_rcUploadBlock);
		}
	}

	CAmdEdt_TitleBtn* pBtn = HitTestBtns(point);
	if (pBtn != m_pCurMouseOverBtn) {
		if (m_pCurMouseOverBtn) {
			m_pCurMouseOverBtn->MouseLeave();
			m_pCurMouseOverBtn = NULL;
		}
		if (pBtn) {
			m_pCurMouseOverBtn = pBtn;
			m_pCurMouseOverBtn->MouseHover();
		}
		Invalidate();
	}

}

LRESULT CAmdEdt_CloudFileWnd::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	return 0L;
}
void CAmdEdt_CloudFileWnd::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);
	if (m_pFileList) {
		if (bShow) {
			CheckStarredFiles();
		}
		m_pFileList->ShowWindow(bShow ? SW_SHOW : SW_HIDE);
	}
	
}
void CAmdEdt_CloudFileWnd::CheckStarredFiles()
{
	if (m_pFileList) {
		m_pFileList->CheckStarredFiles();
	}
}
void CAmdEdt_CloudFileWnd::OnUploadFile()
{
	if (m_pFileList) {
		m_pFileList->OnToolUpload();
	}
}