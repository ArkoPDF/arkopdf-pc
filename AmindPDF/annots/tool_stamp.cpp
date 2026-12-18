#include "pch.h"
#include "tool_stamp.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_App.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_page.h"
#include "../resource.h"
#include "../Amd_Language.h"
#include "module_annots.h"
#include "annot_undo.h"



#define STAMP_HEIGHT	56.f
#define STAMP_MIN_WIDTH	150.f
#define STAMP_MAX_WIDTH	320.f



static float _StampLineWidth(const CString& cs, float fFontSize)
{
	float w = 0.f;
	for (int i = 0; i < cs.GetLength(); i++) {
		w += (cs[i] < 0x80) ? fFontSize * 0.55f : fFontSize * 1.0f;
	}
	return w;
}

static float _StampWidthForText(const CString& csText, const char* pszIcon, const CString* pDynamic)
{
	
	const BOOL bDyn = (pDynamic && !pDynamic->IsEmpty());
	const float fFontMain = STAMP_HEIGHT * (bDyn ? 0.38f : 0.46f);
	const float fFontDyn = STAMP_HEIGHT * 0.18f;	

	float fMainW = _StampLineWidth(csText, fFontMain);
	if (pszIcon && pszIcon[0]) {
		fMainW += fFontMain * 1.25f + fFontMain * 0.22f;	
	}
	float fDynW = bDyn ? _StampLineWidth(*pDynamic, fFontDyn) : 0.f;

	
	float fContent = (fMainW > fDynW) ? fMainW : fDynW;

	
	float w = fContent + STAMP_HEIGHT * 1.05f;
	if (w < STAMP_MIN_WIDTH) w = STAMP_MIN_WIDTH;
	if (w > STAMP_MAX_WIDTH) w = STAMP_MAX_WIDTH;
	return w;
}




struct _StampPresetDef {
	UINT			uLabelStrID;
	const char*		pszIcon;
	int				nShape;
	int				nFilled;
	unsigned int	clr;		
};

static const _StampPresetDef g_arrStampPreset[] = {
	{ IDS_STAMP_PRESET_APPROVED, "check", 0, 1, COLOR_MAKERGB(0x2E, 0x7D, 0x32) },
	{ IDS_STAMP_PRESET_EXPERIMENTAL, "", 1, 0, COLOR_MAKERGB(0xEF, 0x6C, 0x00) },
	{ IDS_STAMP_PRESET_NOT_APPROVED, "cross", 1, 0, COLOR_MAKERGB(0xC6, 0x28, 0x28) },
	{ IDS_STAMP_PRESET_AS_IS, "", 1, 0, COLOR_MAKERGB(0x61, 0x61, 0x61) },
	{ IDS_STAMP_PRESET_EXPIRED, "cross", 0, 1, COLOR_MAKERGB(0xC6, 0x28, 0x28) },
	{ IDS_STAMP_PRESET_NOT_FOR_PUBLIC_RELEASE, "", 1, 0, COLOR_MAKERGB(0xC6, 0x28, 0x28) },
	{ IDS_STAMP_PRESET_CONFIDENTIAL, "", 1, 0, COLOR_MAKERGB(0xEF, 0x6C, 0x00) },
	{ IDS_STAMP_PRESET_FINAL, "check", 0, 1, COLOR_MAKERGB(0x2E, 0x7D, 0x32) },
	{ IDS_STAMP_PRESET_SOLD, "", 1, 0, COLOR_MAKERGB(0x61, 0x61, 0x61) },
	{ IDS_STAMP_PRESET_DEPARTMENTAL, "", 1, 0, COLOR_MAKERGB(0x15, 0x65, 0xC0) },
	{ IDS_STAMP_PRESET_FOR_COMMENT, "", 1, 0, COLOR_MAKERGB(0x15, 0x65, 0xC0) },
	{ IDS_STAMP_PRESET_TOP_SECRET, "", 0, 1, COLOR_MAKERGB(0xC6, 0x28, 0x28) },
	{ IDS_STAMP_PRESET_DRAFT, "", 1, 0, COLOR_MAKERGB(0x61, 0x61, 0x61) },
	{ IDS_STAMP_PRESET_FOR_PUBLIC_RELEASE, "check", 1, 0, COLOR_MAKERGB(0x2E, 0x7D, 0x32) },
};

CString CAmdEdt_StampAnnotTool::MakeDynamicLine()
{
	SYSTEMTIME st;
	GetLocalTime(&st);
	CString csTime;
	csTime.Format(L"%04d-%02d-%02d %02d:%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);
	CString csAuthor;
	CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_STAMP);
	if (pSetting) {
		csAuthor = pSetting->m_csAuthor;
	}
	CString csDynamic;
	if (!csAuthor.IsEmpty()) {
		csDynamic.Format(L"%s \u00B7 %s", (LPCWSTR)csAuthor, (LPCWSTR)csTime);
	}
	else {
		csDynamic = csTime;
	}
	return csDynamic;
}

float CAmdEdt_StampAnnotTool::GetStampWidthForText(const CString& csText, const char* pszIcon,
                                                  const CString* pDynamic)
{
	return _StampWidthForText(csText, pszIcon, pDynamic);
}

int CAmdEdt_StampAnnotTool::GetPresetCount()
{
	return (int)(sizeof(g_arrStampPreset) / sizeof(g_arrStampPreset[0]));
}

void CAmdEdt_StampAnnotTool::GetPresetInfo(int nPreset, UINT& uLabelStrID, const char*& pszIcon,
                                            int& nShape, int& nFilled, unsigned int& clr)
{
	if (nPreset < 0 || nPreset >= GetPresetCount()) {
		nPreset = 0;
	}
	const _StampPresetDef& def = g_arrStampPreset[nPreset];
	uLabelStrID = def.uLabelStrID;
	pszIcon = def.pszIcon;
	nShape = def.nShape;
	nFilled = def.nFilled;
	clr = def.clr;
}

UINT CAmdEdt_StampAnnotTool::GetPresetLabelID(int nPreset)
{
	if (nPreset < 0 || nPreset >= GetPresetCount()) {
		return 0;
	}
	return g_arrStampPreset[nPreset].uLabelStrID;
}

CAmdEdt_StampAnnotTool::CAmdEdt_StampAnnotTool()
{
	m_pApp = NULL;
	m_nPreset = 0;
	m_pPreview = NULL;
	m_bHasCursor = FALSE;
}

CAmdEdt_StampAnnotTool::~CAmdEdt_StampAnnotTool()
{
	if (m_pPreview) {
		m_pPreview->Release();
		m_pPreview = NULL;
	}
}

void CAmdEdt_StampAnnotTool::SetPreviewBitmap(IPDF_DIBitmap* pBmp)
{
	if (m_pPreview) {
		m_pPreview->Release();
	}
	m_pPreview = pBmp;
}

void CAmdEdt_StampAnnotTool::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
}

const char* CAmdEdt_StampAnnotTool::GetName()
{
	return TNAME_STAMP;
}

void CAmdEdt_StampAnnotTool::OnActivate(int bPersistent)
{
	m_bHasCursor = FALSE;
	iAmdEdt_Document* pDoc = m_pApp ? m_pApp->GetCurDoc() : NULL;
	if (pDoc) {
		int nSel = pDoc->GetSelectionCount();
		pDoc->ClearSelection();
		if (nSel) {
			iAmdEdt_PageView* pPageView = pDoc->GetCurPageView();
			if (pPageView) {
				pPageView->GetContainView()->InvalidateView();
			}
		}
	}
}

void CAmdEdt_StampAnnotTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool)
{
}

int CAmdEdt_StampAnnotTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageView) {
		return FALSE;
	}
	
	if (PlaceStamp(pPageView, point)) {
		if (m_pApp) {
			m_pApp->SetCurTool(TNAME_HAND, TRUE);
		}
	}
	return TRUE;
}

int CAmdEdt_StampAnnotTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_StampAnnotTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_StampAnnotTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_CROSS));
	::SetCursor(hCursor);
	::DestroyCursor(hCursor);

	
	if (m_pPreview && pPageView) {
		m_ptCursor = point;
		m_bHasCursor = TRUE;
		if (pPageView->GetContainView()) {
			pPageView->GetContainView()->InvalidateView();
		}
	}
	return TRUE;
}
int CAmdEdt_StampAnnotTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_StampAnnotTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_StampAnnotTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_StampAnnotTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_StampAnnotTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (NULL == pPageView || NULL == hDC || NULL == m_pPreview || !m_bHasCursor) {
		return FALSE;
	}
	
	CString csText;
	csText.LoadString(GetPresetLabelID(m_nPreset));
	const char* pszIcon = NULL;
	{
		UINT uStrID = 0;
		int nShape = 0, nFilled = 0;
		unsigned int clr = 0;
		GetPresetInfo(m_nPreset, uStrID, pszIcon, nShape, nFilled, clr);
	}
	float fW = GetStampWidthForText(csText, pszIcon);

	PDSDK_FloatPoint ptPdf;
	pPageView->ViewToPDF(m_ptCursor, ptPdf);
	PDSDK_FloatRect rcPdf;
	rcPdf.left = ptPdf.x - fW * 0.5f;
	rcPdf.right = ptPdf.x + fW * 0.5f;
	rcPdf.bottom = ptPdf.y - STAMP_HEIGHT * 0.5f;
	rcPdf.top = ptPdf.y + STAMP_HEIGHT * 0.5f;

	CRect rcView;
	pPageView->PDFToView(rcPdf, rcView);
	if (rcView.Width() < 4 || rcView.Height() < 4) {
		return FALSE;
	}

	int nW = m_pPreview->GetWidth();
	int nH = m_pPreview->GetHeight();
	if (nW <= 0 || nH <= 0) {
		return FALSE;
	}
	int nStride = (int)m_pPreview->GetPitch();
	if (nStride <= 0 || nStride < nW * 4 || nStride > nW * 4 * 4) {
		nStride = nW * 4;
	}
	Gdiplus::Bitmap gb(nW, nH, nStride, PixelFormat32bppARGB, m_pPreview->GetPixels());
	Gdiplus::Graphics g(hDC);
	g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	Gdiplus::RectF rcDst((Gdiplus::REAL)rcView.left, (Gdiplus::REAL)rcView.top,
	                     (Gdiplus::REAL)rcView.Width(), (Gdiplus::REAL)rcView.Height());
	
	Gdiplus::ColorMatrix cm = {
		1, 0, 0, 0, 0,
		0, 1, 0, 0, 0,
		0, 0, 1, 0, 0,
		0, 0, 0, 0.55f, 0,
		0, 0, 0, 0, 1 };
	Gdiplus::ImageAttributes ia;
	ia.SetColorMatrix(&cm);
	g.DrawImage(&gb, rcDst, 0.f, 0.f, (Gdiplus::REAL)nW, (Gdiplus::REAL)nH,
		Gdiplus::UnitPixel, &ia);

	
	Gdiplus::Pen pen(Gdiplus::Color(160, 0, 0, 0), 1.f);
	pen.SetDashStyle(Gdiplus::DashStyleDash);
	pen.SetAlignment(Gdiplus::PenAlignmentInset);
	g.DrawRectangle(&pen, rcDst);
	return TRUE;
}

int CAmdEdt_StampAnnotTool::IsProcessing()
{
	return FALSE;
}

BOOL CAmdEdt_StampAnnotTool::PlaceStamp(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pPage) {
		return FALSE;
	}
	IPDF_AnnotList* pList = pPage->LoadAnnotList();
	if (NULL == pList) {
		return FALSE;
	}

	
	int nPreset = (m_nPreset >= 0 && m_nPreset < GetPresetCount()) ? m_nPreset : 0;
	const _StampPresetDef& def = g_arrStampPreset[nPreset];
	
	
	
	CString csStampText;
	csStampText.LoadString(def.uLabelStrID);
	CString csDynLine = MakeDynamicLine();
	float fStampWidth = _StampWidthForText(csStampText, def.pszIcon, &csDynLine);

	IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_STAMP);
	if (NULL == pAnnot) {
		return FALSE;
	}

	
	PDSDK_FloatPoint ptPdf;
	pPageView->ViewToPDF(point, ptPdf);
	PDSDK_FloatRect rcAnnot;
	rcAnnot.left = ptPdf.x - fStampWidth * 0.5f;
	rcAnnot.right = ptPdf.x + fStampWidth * 0.5f;
	rcAnnot.bottom = ptPdf.y - STAMP_HEIGHT * 0.5f;
	rcAnnot.top = ptPdf.y + STAMP_HEIGHT * 0.5f;
	pAnnot->SetRect(&rcAnnot);

	pAnnot->SetFlags(ANNOT_FLAG_PRINT);
	CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_STAMP);
	if (pSetting) {
		pAnnot->SetColor(pSetting->m_clrBorder);
		pAnnot->SetBorderWidth(pSetting->m_nBorderWidth > 0 ? pSetting->m_nBorderWidth : 1);
		pAnnot->SetBorderStyle(pSetting->m_nBorderEffect);
		pAnnot->SetOpacity(pSetting->m_fOpacity > 0.f ? pSetting->m_fOpacity : 1.f);
		pAnnot->SetAuthor(pSetting->m_csAuthor);
		pAnnot->SetSubject(pSetting->m_csSubject);
	}
	CStringA csName = Annot_GenerateName();
	pAnnot->SetAnnotName(csName);
	CStringA csDate = Annot_GenerateDateString();
	pAnnot->SetDate(csDate, 0);
	pAnnot->SetDate(csDate, 1);

	
	
	CT2A textUtf8(csStampText, CP_UTF8);

	
	CT2A dynamicUtf8(csDynLine, CP_UTF8);

	pAnnot->SetStampContent_UTF8(textUtf8, def.pszIcon, def.nShape, def.nFilled, def.clr, dynamicUtf8);
	





	pAnnot->SetContents((const char*)textUtf8, FALSE);

	int index = -1;
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (pDoc) {
		iAmdEdt_PageView* pCurView = pDoc->GetCurPageView(&index);
		if (pCurView == pPageView) {
			void* page_handler = pPage->GetHandler();
			CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pDoc, index,
				page_handler, pAnnot->GetAnnotHandler(), NULL);
			pDoc->GetUndo()->AddItem(pUndoItem);
		}
		pDoc->SetChanged(TRUE);
	}
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	pPageView->GetContainView()->OnAddAnnot(pPageView, pAnnot);
	pPageView->GetContainView()->InvalidateView();
	return TRUE;
}
