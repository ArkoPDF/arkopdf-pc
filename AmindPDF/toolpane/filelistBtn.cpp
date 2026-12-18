#include "pch.h"
#include "filelistBtn.h"

#include "../resource.h"
#include "../Amd_Language.h"
#include "../FileMgr/FileDateMgr.h"
#include "../AmindPDF.h"
#include "../SkinMgr/SkinMgr.h"
#include "../widgets/menu.h"


CAmdEdt_FileListItem::CAmdEdt_FileListItem() {
	m_bSimpleMode = TRUE;
	m_csFile = L"";
	








	m_csLastModifiedDate = L"";
	m_csFileSize = L"";
	
	m_bStarred = FALSE;
	m_bCloud = FALSE;




	m_MenuID = 0;


	m_clrText = RGB(47, 47, 47);
	m_bShowDate = TRUE;
	m_bShowFloatBtns = TRUE;
	m_bHoverignMoreBtn = FALSE;
	m_bHoverignStarBtn = FALSE;

	m_xProgLeft = 0;
	m_xProgRight = 0;
}

CAmdEdt_FileListItem::~CAmdEdt_FileListItem() {
	
}

void CAmdEdt_FileListItem::SetRect(LPCRECT lpRect)
{
	m_rect = *lpRect;
	Layout();
}
static void _ShortTitle(CString& cs, int width, CDC* pDC) {
	CString csDot = L"...";
	int nLen = cs.GetLength();
	for (int i = nLen - 1; i > 0; i--) {
		CString csShort = cs.Left(i);
		CRect rcCalc;
		pDC->DrawText(csShort, rcCalc, DT_CALCRECT);
		if (rcCalc.Width() <= width) {
			if (csShort.GetLength() >= 4) {
				csShort = csShort.Left(csShort.GetLength() - csDot.GetLength());
				csShort += csDot;
			}
			cs = csShort;
			return;
		}
	}
}
void CAmdEdt_FileListItem::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Color clrBorder = pSkinMgr->m_clrItemBorderNormal;
	Gdiplus::Color clrFill = pSkinMgr->m_clrItemFillNormal;
	if (m_bCheck) {
		clrBorder = pSkinMgr->m_clrItemBorderHover;
		clrFill = pSkinMgr->m_clrItemFillHover;
	}else if (m_bHovering) {
		clrBorder = pSkinMgr->m_clrItemBorderHover;
		clrFill = pSkinMgr->m_clrItemFillHover;
	}
	CSkinMgr::DrawRoundRect(graphics, m_rect, 8, 1, clrBorder, TRUE, clrFill);

	
	IPDF_DIBitmap* pBmp = pSkinMgr->GetHomeIcon(ICON_HOME_FL_FILE);
	int x = m_rect.left + pSkinMgr->m_nListItemMarginLeft;
	int bmpW = pBmp->GetWidth();
	int bmpH = pBmp->GetHeight();
	int bmpY = m_rect.top + (m_rect.Height() - bmpH) / 2;
	pWindDC->SetDIBits(pBmp, x, bmpY);
	


	
	pBmp = pSkinMgr->GetHomeIcon(ICON_HOME_FL_MORE);
	bmpW = pBmp->GetWidth();
	bmpH = pBmp->GetHeight();

	int right = m_rect.right - pSkinMgr->m_nListItemMoreBtnMarginRight;
	int left = right - pSkinMgr->m_nListItemInnerBtnWidth;
	int top = m_rect.top + (m_rect.Height() - pSkinMgr->m_nListItemInnerBtnWidth) / 2;
	int bottom = top + pSkinMgr->m_nListItemInnerBtnWidth;
	m_rcMoreBtn = CRect(left, top, right, bottom);
	if (m_bHoverignMoreBtn) {
		CSkinMgr::DrawRoundRect(graphics, m_rcMoreBtn, 8, 1, pSkinMgr->m_clrListIconHover, TRUE, pSkinMgr->m_clrListIconHover);
	}
	
	
	pWindDC->SetDIBits(pBmp, left, top);

	
	left -= pSkinMgr->m_nListItemInnerBtnSpace;
	left -= pSkinMgr->m_nListItemInnerBtnWidth;
	int xBtnStart = left;
	if (m_bHovering || m_bStarred) {
		pBmp = pSkinMgr->GetHomeIcon(!m_bStarred ? (m_bHoverignStarBtn ? ICON_HOME_FL_STAR_HOV : ICON_HOME_FL_STAR2): ICON_HOME_FL_STAR_HOV);
		bmpW = pBmp->GetWidth();
		bmpH = pBmp->GetHeight();
		top = m_rect.top + (m_rect.Height() - bmpH) / 2;
		pWindDC->SetDIBits(pBmp, left, top);
		m_rcStarBtn = CRect(xBtnStart, top, xBtnStart + bmpW, top + bmpH);
	}

	int wT, hT;
	
	right = xBtnStart - pSkinMgr->m_nListItemDateMarginInnerBtn;
	CSkinMgr::MeasureText(graphics, m_csLastModifiedDate,
		pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, Gdiplus::FontStyleRegular,
		wT, hT);
	left = right - wT; 
	int xTitleEnd = left;
	RectF rcDate;
	rcDate.X = left;
	rcDate.Y = m_rect.top;
	rcDate.Width = wT;
	rcDate.Height = m_rect.Height();
	CSkinMgr::DrawText(graphics, m_csLastModifiedDate, rcDate, TRUE, TRUE, TRUE,
		pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, Gdiplus::FontStyleRegular);

	m_xProgRight = left - 12;


	
	Gdiplus::Color clrSep = CSkinMgr::Get()->GetTitleBarSepClr();
	x = xBtnStart - pSkinMgr->m_nListItemSepBetweenDateAndSie;
	int y = m_rect.top + (m_rect.Height() - pSkinMgr->m_nListItemSepHeight) / 2;
	SolidBrush br(clrSep);
	graphics.FillRectangle(&br, x, y, 1, pSkinMgr->m_nListItemSepHeight);

	
	left = xBtnStart - pSkinMgr->m_nListItemSizeDataLeftMarginInnerBtn;
	CSkinMgr::MeasureText(graphics, m_csFileSize,
		pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, Gdiplus::FontStyleRegular,
		wT, hT);
	right = left + wT;
	
	RectF rcSize;
	rcSize.X = left;
	rcSize.Y = m_rect.top;
	rcSize.Width = wT;
	rcSize.Height = m_rect.Height();
	CSkinMgr::DrawText(graphics, m_csFileSize, rcSize, FALSE, TRUE, TRUE,
		pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, Gdiplus::FontStyleRegular);

	int nBtnIconSpace = 0;
	if (m_bCloud) {
		pBmp = pSkinMgr->GetHomeIcon(ICON_HOME_FL_CLOUD);
		if (pBmp) {
			xTitleEnd -= pBmp->GetWidth();
			nBtnIconSpace = 4;
		}
		xTitleEnd -= nBtnIconSpace;
	}
	int left_file = m_rect.left + pSkinMgr->m_nListItemTitleOffsetX;
	
	int nSpace = pSkinMgr->m_nListItemInnerBtnWidth;
	RectF rcFile;
	rcFile.X = left_file;
	rcFile.Y = m_rect.top;
	rcFile.Width = xTitleEnd - left_file - nSpace;
	rcFile.Height = m_rect.Height();
	
	int w = 0, h = 0;
	CSkinMgr::MeasureText(graphics, m_csText, pSkinMgr->m_csFontMain,
		pSkinMgr->m_fHomeBtnTitleFontSize4, Gdiplus::FontStyleRegular, w, h);
	if (m_bCloud) {
		pBmp = pSkinMgr->GetHomeIcon(ICON_HOME_FL_CLOUD);
		if (pBmp) {
			int x = xTitleEnd;
			if (w < rcFile.Width) {
				x = left_file + w + nBtnIconSpace;
			}
			int top = m_rect.top + (m_rect.Height() - pBmp->GetHeight()) / 2;
			pWindDC->SetDIBits(pBmp, x, top);
		}
	}
	m_xProgLeft = left_file + w;
	CSkinMgr::DrawText(graphics, m_csText, rcFile, FALSE, TRUE, TRUE,
		pSkinMgr->m_clrText36, pSkinMgr->m_csFontMain, pSkinMgr->m_fHomeBtnTitleFontSize4, Gdiplus::FontStyleRegular);

}



void CAmdEdt_FileListItem::MouseHover()
{
	CAmdEdt_TitleBtn::MouseHover();
}
void CAmdEdt_FileListItem::MouseLeave()
{
	CAmdEdt_TitleBtn::MouseLeave();
}
void CAmdEdt_FileListItem::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
	CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	SetFile(lpszCaption);
	m_pParent = pParent;
	m_pCmdTargetWnd = pTargetCmdWnd;

	
	m_nCmdID = -1;
	
	


























	
}





































































static void _GetTextSize(const CString& csText, CFont* pFont, CWnd* pWnd, int& width, int& height) {
	width = 0;
	height = 0;
	if (csText.IsEmpty()) {
		return;
	}
	CDC* pDC = pWnd->GetDC();
	if (pDC) {
		CFont* pOldFont = (CFont*)pDC->SelectObject(pFont);
		CRect rcText;
		pDC->DrawText(csText, rcText, DT_LEFT | DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
		width = rcText.Width();
		height = rcText.Height();
		pDC->SelectObject(pOldFont);
		pWnd->ReleaseDC(pDC);
	}

}
void CAmdEdt_FileListItem::Layout()
{

}
void CAmdEdt_FileListItem::SetFile(const CString& csFile) 
{ 
	if (csFile.IsEmpty()) {
		return;
	}
	m_csFile = csFile; 
	m_csText = csFile;
	int nPos = m_csFile.ReverseFind(L'\\');
	if (nPos > 0) {
		m_csText = m_csFile.Right(m_csFile.GetLength() - nPos - 1);
	}
	CFileStatus fs;
	if (CFile::GetStatus(m_csFile, fs)) {
		ULONGLONG size = fs.m_size;
		if ((size / (1024 * 1024)) > 0) {
			float f = ((float)size) / (1024.f * 1024.f);
			m_csFileSize.Format(L"%.2f MB", f);
		}
		else if ((size / 1024) > 0) {
			float f = ((float)size) / (1024.f);
			m_csFileSize.Format(L"%.2f KB", f);
		}
		else {
			m_csFileSize = L"1 KB";
		}
		m_csLastModifiedDate.Format(L"%.2d/%.2d", fs.m_mtime.GetMonth(), fs.m_mtime.GetDay());
	}
	
}
















void CAmdEdt_FileListItem::Invalidate()
{
	CRect rc = m_rect;
	rc.InflateRect(1, 1);
	m_pParent->InvalidateRect(rc);
}


CAmdEdt_FileListIcon::CAmdEdt_FileListIcon()
{
	m_pPageThumbBmp = NULL;
	m_pBmpIconMoreBtn = NULL;
}
CAmdEdt_FileListIcon::~CAmdEdt_FileListIcon()
{
	if (m_pPageThumbBmp) {
		m_pPageThumbBmp->Release();
	}
}


void CAmdEdt_FileListIcon::LoadThumbBmp()
{
	int width = 140;
	int height = 187;
	if (!m_pPageThumbBmp && !m_csFile.IsEmpty()) {
		IPDF_Document* pDoc = PDSDK_NewDocument();
		int n = pDoc->Open(m_csFile);
		if (n != 0) {
			if (n == PDF_OPEN_ERROR_PASSWORD) {
				
				
					
				m_pPageThumbBmp = CSkinMgr::LoadPDFPage(IDR_PDF_PROTECTIONPANE, 0, width / 2, height / 2);
				PDSDK_ReleaseDocument(pDoc);
				return;
			}
			else {
				PDSDK_ReleaseDocument(pDoc);

			}
		}

		IPDF_Page* pPage = pDoc->GetPage(0);
		pPage->ParseContent();

		IPDF_Matrix* pCTM = PDSDK_NewMatrix();
		pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
		m_pPageThumbBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
		m_pPageThumbBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
		IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
		pRender->Create(pPage, pCTM);
		RENDER_OPTION opt;
		opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
		opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		pRender->Render(m_pPageThumbBmp, pCTM, &opt);

		pCTM->Release();
		pRender->Release();
		pPage->Release();
		
		pDoc->Close();
		PDSDK_ReleaseDocument(pDoc);
	}
	
	
}
void CAmdEdt_FileListIcon::SetRect(LPCRECT lpRect)
{
	m_rect = *lpRect;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	if (NULL == m_pPageThumbBmp) {
		LoadThumbBmp();
	}
	int margin_top = 20;

	int margin_bottom = 10;
	int bmpW = m_pPageThumbBmp ? m_pPageThumbBmp->GetWidth() : 32 ;
	int bmpH = m_pPageThumbBmp ? m_pPageThumbBmp->GetHeight() : 32;
	int y = m_rect.bottom - margin_bottom;
	if (m_bCloud) {
		IPDF_DIBitmap* pBmp = pSkinMgr->GetHomeIcon(ICON_HOME_FL_CLOUD);
		if (pBmp) {
			m_rcCloudIcon = m_rect;
			m_rcCloudIcon.left = m_rcCloudIcon.right - pBmp->GetWidth() - 2;
			m_rcCloudIcon.right -= 2;
			m_rcCloudIcon.top = m_rect.top + 2;
			m_rcCloudIcon.bottom = m_rcCloudIcon.top + pBmp->GetHeight();
		}
		
	}
	int margin_h = 12;
	CDC* pDC = m_pParent->GetDC();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, m_csLastModifiedDate, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, w, h);
	m_rcDate.left = m_rect.left + margin_h;
	m_rcDate.right = m_rcDate.left + w;
	m_rcDate.top = y - h;
	m_rcDate.bottom = y;

	
	CSkinMgr::MeasureText(g, m_csFileSize, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular, w, h);
	m_rcFileSize.left = m_rcDate.right + 2;
	m_rcFileSize.right = m_rcFileSize.left + w;
	m_rcFileSize.top = m_rcDate.top;
	m_rcFileSize.bottom = m_rcDate.bottom;
	
	m_pParent->ReleaseDC(pDC);

	m_rcTitle = m_rect;
	m_rcTitle.left += margin_h;
	m_rcTitle.right -= margin_h;
	m_rcTitle.top += bmpH + margin_top + 12;
	m_rcTitle.bottom = m_rcDate.top - 10;



		
		
	{
		int bmpW = pSkinMgr->m_nListThumbModeMoreBtnWidth;
		int bmpH = pSkinMgr->m_nListThumbModeMoreBtnWidth;
		m_rcMoreBtn.right = m_rect.right - margin_h;
		m_rcMoreBtn.left = m_rcMoreBtn.right - bmpW;
		m_rcMoreBtn.bottom = y;
		m_rcMoreBtn.top = y - bmpH;
	}

	
	IPDF_DIBitmap* pStarBmp = pSkinMgr->GetHomeIcon(ICON_HOME_FL_STAR2);
	if (pStarBmp) {
		int bmpW = pStarBmp->GetWidth();
		int bmpH = pStarBmp->GetHeight();
		m_rcStarBtn.right = m_rcMoreBtn.left - 4;
		m_rcStarBtn.left = m_rcStarBtn.right - bmpW;
		m_rcStarBtn.bottom = y;
		m_rcStarBtn.top = y - bmpH;
	}
	
}
void CAmdEdt_FileListIcon::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	



















	Color clrBg = (m_bCheck || m_bHovering) ? pSkinMgr->m_clrListThumbFillHover : pSkinMgr->m_clrListThumbFillNormal;
	Color clrBorder = (m_bCheck || m_bHovering) ? pSkinMgr->m_clrListThumbBorderHover : pSkinMgr->m_clrListThumbBorderNormal;
	CSkinMgr::DrawRoundRect(graphics, m_rect, 6, 1, clrBorder, TRUE, clrBg);

	int margin_top = 20;
	int margin_h = 20;

	if (m_pPageThumbBmp) {
		int bmpW = m_pPageThumbBmp->GetWidth();
		int bmpH = m_pPageThumbBmp->GetHeight();
		int x = m_rect.left + margin_h;
		int y = m_rect.top + margin_top;
		CRect rcBmp(x, y, x + bmpW, y + bmpH);
		if(rcBmp.Width() < m_rect.Width()){
			int xOffset = (m_rect.Width() - rcBmp.Width()) / 2;
			x = m_rect.left + xOffset;
			rcBmp = CRect(x, y, x + bmpW, y + bmpH);
		}
		pWindDC->SetDIBits(m_pPageThumbBmp, x, y);
		
		











		CSkinMgr::DrawLine(graphics, clrBorder, 1, rcBmp.left, rcBmp.top, rcBmp.right, rcBmp.top);
		CSkinMgr::DrawLine(graphics, clrBorder, 1, rcBmp.right, rcBmp.top, rcBmp.right, rcBmp.bottom);
		CSkinMgr::DrawLine(graphics, clrBorder, 1, rcBmp.right, rcBmp.bottom, rcBmp.left, rcBmp.bottom);
		CSkinMgr::DrawLine(graphics, clrBorder, 1, rcBmp.left, rcBmp.bottom, rcBmp.left, rcBmp.top);

	}
	
	if (m_bCloud) {
		IPDF_DIBitmap* pBmp = pSkinMgr->GetHomeIcon(ICON_HOME_FL_CLOUD);
		if (pBmp) {
			pWindDC->SetDIBits(pBmp, m_rcCloudIcon.left, m_rcCloudIcon.top);
		}
	}

	
	RectF rf;
	rf.X = m_rcTitle.left; rf.Width = m_rcTitle.Width(); rf.Y = m_rcTitle.top; rf.Height = m_rcTitle.Height();
	CSkinMgr::DrawText(graphics, m_csText, rf, TRUE, TRUE, TRUE, pSkinMgr->m_clrListThumbTextNormal, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	rf.X = m_rcDate.left; rf.Width = m_rcDate.Width(); rf.Y = m_rcDate.top+2; rf.Height = m_rcDate.Height();
	CSkinMgr::DrawText(graphics, m_csLastModifiedDate, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrListThumbTextNormal, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	
	CRect rc = m_rcDate;
	rc.left = m_rcDate.right;
	rc.right = m_rcFileSize.left;
	int x = rc.left + rc.Width() / 2;
	CSkinMgr::DrawLine(graphics, pSkinMgr->m_clrListThumbTextNormal, 1, x, rc.top+6, x, rc.bottom-2);

	rf.X = m_rcFileSize.left+10; rf.Width = m_rcFileSize.Width(); rf.Y = m_rcFileSize.top+2; rf.Height = m_rcFileSize.Height();
	CSkinMgr::DrawText(graphics, m_csFileSize, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrListThumbTextNormal, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);

	
	IPDF_DIBitmap* pMoreBmp = m_pBmpIconMoreBtn;
	if (pMoreBmp) {
		if (m_bHoverignMoreBtn) {
			CSkinMgr::DrawRoundRect(graphics, m_rcMoreBtn, 8, 1, pSkinMgr->m_clrListIconHover, TRUE, pSkinMgr->m_clrListIconHover);
		}
		pWindDC->SetDIBits(pMoreBmp, m_rcMoreBtn.left, m_rcMoreBtn.top);
	}
	IPDF_DIBitmap* pStarBmp = pSkinMgr->GetHomeIcon(m_bStarred ? ICON_HOME_FL_STAR_HOV : (m_bHoverignStarBtn ? ICON_HOME_FL_STAR_HOV : ICON_HOME_FL_STAR2));
	if (pStarBmp) {
		if (m_bHoverignStarBtn) {
			CSkinMgr::DrawRoundRect(graphics, m_rcStarBtn, 8, 1, pSkinMgr->m_clrListIconHover, TRUE, pSkinMgr->m_clrListIconHover);
		}
		pWindDC->SetDIBits(pStarBmp, m_rcStarBtn.left, m_rcStarBtn.top);
	}

}

void CAmdEdt_FileListIcon::MouseHover()
{
	CAmdEdt_TitleBtn::MouseHover();
}
void CAmdEdt_FileListIcon::MouseLeave()
{
	CAmdEdt_TitleBtn::MouseLeave();
}
void CAmdEdt_FileListIcon::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	SetFile(lpszCaption);
	m_pParent = pParent;
	m_pCmdTargetWnd = pTargetCmdWnd;
	
	
	m_nCmdID = -1;
	
	
}



void CAmdEdt_FileClassicBtn::DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC)
{
	COLORREF clrBg = RGB(255, 255, 255);
	if (m_bCheck) {
		clrBg = RGB(234, 234, 234);
	}
	else if (m_bHovering) {
		clrBg = RGB(244, 244, 244);
	}
	pDC->FillSolidRect(m_rect, clrBg);

	int top = m_rect.top + m_nMarginV;
	int left = m_rect.left + (m_rect.Width() - m_pBmp->GetWidth()) / 2;
	top += (m_rect.Height() - m_pBmp->GetHeight()) / 2;
	top -= 24;
	pWindDC->SetDIBits(m_pBmp, left, top);

	CRect rcClassic = m_rect;
	rcClassic.top = rcClassic.bottom - 24;
	CFont* pOldFont = pDC->SelectObject(m_pFont);
	CRect rcCalc;
	pDC->DrawText(m_csText, rcCalc, DT_CALCRECT);
	rcClassic.top = top + m_pBmp->GetHeight() + m_nMarginV;
	if (rcCalc.Width() > rcClassic.Width()) {
		rcClassic.bottom = m_rect.bottom + rcCalc.Height() * 3;
	}
	pDC->DrawText(m_csText, rcClassic, DT_CENTER|DT_TOP| DT_WORDBREAK);
	pDC->SelectObject(pOldFont);
}
void CAmdEdt_FileClassicBtn::MouseHover()
{
	CAmdEdt_TitleBtn::MouseHover();
}
void CAmdEdt_FileClassicBtn::MouseLeave()
{
	CAmdEdt_TitleBtn::MouseLeave();
}
void CAmdEdt_FileClassicBtn::CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID)
{
	CAmdEdt_TitleBtn::CreateButton(lpszCaption, lpszTip, lpRect, pParent, pTargetCmdWnd, csIconFile, nID);
}



CAmdEdt_FileListGroup::CAmdEdt_FileListGroup(CWnd* pParent, BOOL bVert) :CAmdEdt_ToolBtnGroup(pParent, bVert)
{
	float xScale = 1.f; float yScale = 1.f;

	m_nListMode = FILE_LIST_MODE_ITEM;
	m_nItemHeight = 48.f*yScale+0.5f;


	m_btnWidth = 180.f*xScale + 0.5f;
	m_btnHeight = 240.f*yScale + 0.5f;
	m_nSpaceV = 2.f*yScale + 0.5f; 
	m_clrBg = m_clrBgSel = m_clrBgHover = RGB(245, 245, 245);
}
CAmdEdt_FileListGroup::~CAmdEdt_FileListGroup()
{
	int nItems = m_arrBtns.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_FileListItem* pItem = (CAmdEdt_FileListItem*)m_arrBtns[i];
		if (pItem) {
			delete pItem;
		}
	}
	m_arrBtns.RemoveAll();
}

void CAmdEdt_FileListGroup::SetListMode(int nMode, BOOL bReLayout)
{
	m_nListMode = nMode;
	if (bReLayout) {
		LayoutBtns();
		
	}
}
int CAmdEdt_FileListGroup::CountTotalItemHeight()
{
	int h = 0;
	int nBtns = GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_FileListItem* pItem = (CAmdEdt_FileListItem*)m_arrBtns[i];
		if (pItem) {
			CRect rcItem;
			pItem->GetRect(rcItem);
			h += rcItem.Height();
			if (i < nBtns - 1) {
				h += m_nBtnSpace;
			}
		}
	}
	return h;
}
void CAmdEdt_FileListGroup::LayoutBtns()
{
	int margin_h = 4;
	if (m_nListMode == FILE_LIST_MODE_ITEM) {
		int top = m_rect.top;
		int left = m_rect.left;
		int nBtns = GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_FileListItem* pItem = (CAmdEdt_FileListItem*)m_arrBtns[i];
			if (pItem) {
				CRect rcItem(left, top, m_rect.right, top+m_nItemHeight);
				pItem->SetRect(rcItem);
				top = rcItem.bottom + m_nSpaceV;
				m_rect.bottom = rcItem.bottom;
			}
		}
	}
	else if (m_nListMode == FILE_LIST_MODE_ICON) {
		int top = m_rect.top+margin_h;
		int left = m_rect.left+margin_h;
		int nBtns = GetBtnCount();
		for (int i = 0; i < nBtns; i++) {
			CAmdEdt_FileListIcon* pItem = (CAmdEdt_FileListIcon*)m_arrBtns[i];
			if (pItem) {
				CRect rcItem(left, top, left + m_btnWidth, top + m_btnHeight);
				if ((rcItem.left + m_btnWidth) > m_rect.right) {
					top = rcItem.bottom + m_nBtnSpace;
					left = m_rect.left + margin_h;
					rcItem = CRect(left, top, left + m_btnWidth, top + m_btnHeight);
				}
				pItem->SetRect(rcItem);
				left += rcItem.Width();
				left += m_nBtnSpace;
				if (left > m_rect.right) {
					top = rcItem.bottom + m_nBtnSpace;
					left = m_rect.left + margin_h;
				}
				m_rect.bottom = rcItem.bottom;
			}
		}
	}
	else {

	}
	
}


void CAmdEdt_FileListGroup::SetRect(CRect& rect, BOOL bVCenterBtns)
{
	m_rect = rect;
}
void CAmdEdt_FileListGroup::DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC)
{
	int nBtns = GetBtnCount();
	for (int i = 0; i < nBtns; i++) {
		CAmdEdt_FileListItem* pItem = (CAmdEdt_FileListItem*)m_arrBtns[i];
		if (pItem) {
			
			pItem->DrawButton(graphics, pDC, pWinDC);
		}
	}
}
void CAmdEdt_FileListGroup::GetColumnPos(int& x_name, int& x_date, int& x_size)
{
	
}

void CAmdEdt_FileListGroup::MoveUp(CAmdEdt_FileListItem* pItem)
{
	int iItem = -1;
	int iPrvItem = -1;
	int nItems = m_arrBtns.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (pItem == (CAmdEdt_FileListItem*)m_arrBtns[i]) {
			iItem = i;
			iPrvItem = i - 1;
			break;
		}
	}
	if (iItem >= 0 && iPrvItem >= 0) {
		CRect rcItem;
		pItem->GetRect(rcItem);
		
		CAmdEdt_FileListItem* pPrevItem = (CAmdEdt_FileListItem*)m_arrBtns[iPrvItem];
		CRect rcPrevItem;
		pPrevItem->GetRect(rcPrevItem);
		pItem->SetRect(rcPrevItem);
		pPrevItem->SetRect(rcItem);

		m_arrBtns[iPrvItem] = pItem;
		m_arrBtns[iItem] = pPrevItem;
		
		pItem->GetRect(rcItem);
		
		rcItem.top = rcPrevItem.top - 1;
		m_pParent->InvalidateRect(rcItem);
	}
	
}
void CAmdEdt_FileListGroup::MoveDown(CAmdEdt_FileListItem* pItem)
{
	int iItem = -1;
	int iNext = -1;
	int nItems = m_arrBtns.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (pItem == (CAmdEdt_FileListItem*)m_arrBtns[i]) {
			iItem = i;
			iNext = i + 1;
			if (iNext >= nItems) {
				iNext = -1;
			}
			break;
		}
	}
	if (iItem >= 0 && iNext >= 0) {
		CRect rcItem;
		pItem->GetRect(rcItem);
		CAmdEdt_FileListItem* pNextItem = (CAmdEdt_FileListItem*)m_arrBtns[iNext];
		m_arrBtns[iNext] = pItem;
		m_arrBtns[iItem] = pNextItem;
		CRect rcNextItem;
		pNextItem->GetRect(rcNextItem);
		pItem->SetRect(rcNextItem);
		pNextItem->SetRect(rcItem);

		
		rcItem.bottom = rcNextItem.bottom + 1;
		m_pParent->InvalidateRect(rcItem);
	}
}
void CAmdEdt_FileListGroup::MoveTop(CAmdEdt_FileListItem* pItem)
{
	int iItem = -1;
	int nItems = m_arrBtns.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (pItem == (CAmdEdt_FileListItem*)m_arrBtns[i]) {
			iItem = i;
			break;
		}
	}
	if (iItem > 0) {
		CRect rcItem;
		pItem->GetRect(rcItem);

		CAmdEdt_FileListItem* pTopItem = (CAmdEdt_FileListItem*)m_arrBtns[0];
		m_arrBtns[0] = pItem;
		m_arrBtns[iItem] = pTopItem;
		CRect rcTopItem;
		pTopItem->GetRect(rcTopItem);
		pItem->SetRect(rcTopItem);
		pTopItem->SetRect(rcItem);
		
		rcTopItem.bottom = rcItem.bottom + 1;
		m_pParent->InvalidateRect(rcTopItem);
	}
}
void CAmdEdt_FileListGroup::DeleteItem(CAmdEdt_FileListItem* pItem)
{
	int iItem = -1;
	int nItems = m_arrBtns.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (pItem == (CAmdEdt_FileListItem*)m_arrBtns[i]) {
			iItem = i;
			break;
		}
	}
	if (iItem >= 0) {
		m_arrBtns.RemoveAt(iItem);
		delete pItem;
		m_pParent->Invalidate();
	}

}


CAmdEdt_FileListToolMoreBtn::CAmdEdt_FileListToolMoreBtn()
{
	m_bShowStarItem = TRUE;
	m_nCloudFileState = CLOUD_FILE_CHANGED_UNCHANG;
}
CAmdEdt_FileListToolMoreBtn::~CAmdEdt_FileListToolMoreBtn()
{

}

void CAmdEdt_FileListToolMoreBtn::LButtonDown(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled)
	{
		m_bPressed = TRUE;
		CRect rcInv = m_rect;
		rcInv.InflateRect(2, 2);
		m_pParent->InvalidateRect(rcInv);
	}
}
void CAmdEdt_FileListToolMoreBtn::LButtonUp(const CPoint& pt)
{
	if (!m_bVisible) {
		return;
	}
	if (!m_bDisabled)
	{
		m_bPressed = FALSE;
		CRect rcInv = m_rect;
		rcInv.InflateRect(2, 2);
		m_pParent->InvalidateRect(rcInv);

		if (m_MenuID > 0) {
			CRect rcScreen = m_rect;
			CWnd* pWnd = m_pParent;
			pWnd->ClientToScreen(rcScreen);
			
			CAmdEdt_Menu m(pWnd, m_MenuID);
			m.SetMinWidth(200);
			
			m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
			
			









			if (m_bShowStarItem) {
				m.DeleteMenu(ID_FILEITEMMENU_UNSTAR);
			}
			else {
				m.DeleteMenu(ID_FILEITEMMENU_STAR);
			}
			UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
				pt.x, pt.y, pWnd);

			if (uCmd > 0) {
				pWnd->SendMessage(WM_COMMAND, uCmd);
			}
			
		}

	}
}



void CAmdEdt_CloudFileListItem::SetFile(const CString& csFile)
{
	m_csText = csFile;
}



void CAmdEdt_CloudFileListIcon::SetFile(const CString& csFile)
{
	m_csText = csFile;
}
