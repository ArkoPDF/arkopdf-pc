#include "pch.h"
#include "tool_freetext.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_App.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_FontMapper.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_page.h"
#include "../PDSDK/include/ipdf_document.h"
#include "../PDSDK/include/ipdf_paragraph.h"
#include "../resource.h"
#include "module_annots.h"
#include "annot_undo.h"
#include "handler_comments.h"
#include "../floatwnd/freetext_panes.h"
#include "../pdfview.h"			
#include "../SkinMgr/SkinMgr.h"	




static int _CharsetFromUnicode(UINT ch)
{
	if (ch < 0x80) {
		return ANSI_CHARSET;
	}
	if (ch >= 0x3040 && ch <= 0x30FF) {			
		return SHIFTJIS_CHARSET;
	}
	if (ch >= 0xAC00 && ch <= 0xD7AF) {			
		return HANGUL_CHARSET;
	}
	if ((ch >= 0x3400 && ch <= 0x4DBF)			
		|| (ch >= 0x4E00 && ch <= 0x9FFF)		
		|| (ch >= 0xF900 && ch <= 0xFAFF)		
		|| (ch >= 0x3000 && ch <= 0x303F)		
		|| (ch >= 0xFF00 && ch <= 0xFFEF))		
	{
		return GB2312_CHARSET;
	}
	return DEFAULT_CHARSET;
}

static BOOL _IsCJKCharset(int nCharset)
{
	return (nCharset == GB2312_CHARSET
		|| nCharset == SHIFTJIS_CHARSET
		|| nCharset == HANGUL_CHARSET
		|| nCharset == CHINESEBIG5_CHARSET) ? TRUE : FALSE;
}











static void _GetFreeTextDefaultSize(int nFreeTextType, float& fWidth, float& fHeight)
{
	if (1 == nFreeTextType) {
		fWidth = 155.75f;
		fHeight = 24.f;
	}
	else {
		fWidth = 120.f;
		fHeight = 30.f;
	}
}







static IPDF_Font* _AddSysFontForChar(iAmdEdt_FontMapper* pMapper, IPDF_Document* pPDDoc,
	int nCharset, UINT nChar)
{
	if (NULL == pMapper || NULL == pPDDoc) {
		return NULL;
	}
	
	int arrCand[2] = { -1, -1 };
	CString csDef = pMapper->GetDefualtFontName(nCharset);
	if (!csDef.IsEmpty()) {
		arrCand[0] = pMapper->FindFont(csDef);
	}
	arrCand[1] = pMapper->FindFont(nCharset);

	for (int i = 0; i < 2; i++) {
		if (arrCand[i] < 0) {
			continue;
		}
		if (i == 1 && arrCand[1] == arrCand[0]) {
			continue;
		}
		IPDF_Font* pFont = pMapper->AddFontToPDF(pPDDoc, arrCand[i]);
		if (pFont && pFont->IsCharExist((wchar_t)nChar)) {
			return pFont;
		}
	}
	return NULL;
}


static IPDF_Font* _FindFontForDefault(iAmdEdt_App* pApp, iAmdEdt_Document* pDoc,
	const CString& csName, UINT nChar)
{
	if (NULL == pApp || NULL == pDoc || NULL == pDoc->GetPDDoc()) {
		return NULL;
	}
	iAmdEdt_FontMapper* pMapper = pApp->GetFontMapper();
	if (NULL == pMapper) {
		return NULL;
	}
	int idx = pMapper->FindFont(csName);
	if (idx < 0) idx = pMapper->FindFont(_CharsetFromUnicode(nChar));
	if (idx < 0) return NULL;
	IPDF_Font* pFont = pMapper->AddFontToPDF(pDoc->GetPDDoc(), idx);
	if (pFont && !pFont->IsCharExist((wchar_t)nChar)) {
		return NULL;
	}
	return pFont;
}

CAmdEdt_FreeTextTool::CAmdEdt_FreeTextTool(int nFreeTextType, const char* pszToolName, UINT uBtnID)
{
	m_pApp = NULL;
	m_nFreeTextType = nFreeTextType;
	m_csToolName = pszToolName ? pszToolName : "";
	m_uBtnID = uBtnID;

	m_nState = FT_STATE_IDLE;
	m_bLbtnDown = FALSE;
	m_ptStart = CPoint(-1, -1);
	m_ptEnd = CPoint(-1, -1);
	m_ptAnchorPreview = CPoint(-1, -1);
	m_ptCalloutAnchorPdf.x = 0.f;
	m_ptCalloutAnchorPdf.y = 0.f;
	m_pCurPageView = NULL;
	m_pCurDoc = NULL;
	m_pAnnot = NULL;
	m_pAnnotDict = NULL;
	m_pPara = NULL;
	m_bNewAnnot = FALSE;
	m_nUndoDepthAtCreate = -1;
	m_iCaret = -1;
	m_iSelEnd = -1;
	m_iPendingCaret = -1;
	m_bCaretOn = TRUE;
	m_bSelDragging = FALSE;
	m_iSelAnchor = -1;
	m_bTypingStyle = FALSE;
	m_fTypingSize = 0.f;
	m_pPropPane = NULL;
}

CAmdEdt_FreeTextTool::~CAmdEdt_FreeTextTool()
{
}

void CAmdEdt_FreeTextTool::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
	
	
	if (m_pApp) {
		m_pApp->RegisterDocumentEvent(this);
	}
}

void CAmdEdt_FreeTextTool::Destroy()
{
	if (m_pPropPane) {
		m_pPropPane->DestroyWindow();
		delete m_pPropPane;
		m_pPropPane = NULL;
	}
}

const char* CAmdEdt_FreeTextTool::GetName()
{
	return (const char*)m_csToolName;
}

CAmdEdt_FreeTextTool* AmdEdt_AsFreeTextTool(iAmdEdt_Tool* pTool)
{
	if (NULL == pTool) {
		return NULL;
	}
	CStringA csName = pTool->GetName();
	if (0 == csName.Compare(TNAME_TEXTBOX)
		|| 0 == csName.Compare(TNAME_TYPEWRITER)
		|| 0 == csName.Compare(TNAME_CALLOUT)) {
		return static_cast<CAmdEdt_FreeTextTool*>(pTool);
	}
	return NULL;
}





void CAmdEdt_FreeTextTool::OnPropPaneChanged(const AmdFreeTextChange& ch)
{
	if (FT_STATE_EDITING != m_nState || NULL == m_pAnnot || NULL == m_pPara || NULL == m_pCurPageView) {
		return;
	}
	iAmdEdt_Document* pDoc = m_pCurPageView->GetDocument();
	if (NULL == pDoc) {
		return;
	}
	int nCaret = m_pPara->CountCarets();
	if (nCaret <= 0) {
		return;
	}
	int iEnd = nCaret - 1;			

	
	BOOL bHasSel = (m_iSelEnd >= 0 && m_iSelEnd != m_iCaret);
	int iSelA = bHasSel ? min(m_iSelEnd, m_iCaret) : 0;
	int iSelB = bHasSel ? max(m_iSelEnd, m_iCaret) : iEnd;
	if (iSelA < 0) iSelA = 0;
	if (iSelB > iEnd) iSelB = iEnd;

	BOOL bTextStyle = (ch.nProp == FT_STYLE_TEXT_COLOR
		|| ch.nProp == FT_STYLE_SIZE
		|| ch.nProp == FT_STYLE_FONT);
	if (bTextStyle) {
		
		
		if (!m_bTypingStyle) {
			
			
			int iC = bHasSel ? iSelA : (m_iCaret < 0 ? 0 : m_iCaret);
			if (!bHasSel) {
				if (iC >= nCaret) iC = nCaret - 1;
				if (iC < 0) iC = 0;
			}
			m_fTypingSize = m_pPara->GetFontSize(iC);
			if (m_fTypingSize <= 0.5f) {
				m_fTypingSize = 12.f;
			}
			m_clrTypingText = AmdFtColorrefFromRgb(m_pPara->GetFontColor(iC));
			IPDF_Font* pCur = m_pPara->GetFont(iC);
			if (pCur) {
				const wchar_t* pName = pCur->GetFamilyName();
				if (pName && pName[0]) {
					m_csTypingFont = pName;
				}
			}
		}

		
		m_bTypingStyle = TRUE;
		if (ch.nProp == FT_STYLE_TEXT_COLOR) m_clrTypingText = ch.clr;
		else if (ch.nProp == FT_STYLE_SIZE) m_fTypingSize = ch.fSize;
		else m_csTypingFont = ch.csFont;

		
		if (!bHasSel) {
			return;
		}
	}

	int iCaretBefore = -1;
	void* pStateBefore = CaptureTextOp(iCaretBefore);
	BOOL bOk = TRUE;

	switch (ch.nProp) {
	case FT_STYLE_TEXT_COLOR:
		m_pPara->SetTextColor(iSelA, iSelB, AmdFtRgbFromColorref(ch.clr), NULL);
		break;
	case FT_STYLE_SIZE:
		m_pPara->SetFontSize(iSelA, iSelB, ch.fSize, NULL);
		break;
	case FT_STYLE_FONT:
	{
		IPDF_Font* pFont = NULL;
		if (!ch.csFont.IsEmpty()) {
			pFont = _FindFontForDefault(m_pApp, pDoc, ch.csFont,
				(iSelA < nCaret) ? (UINT)m_pPara->GetCharUnicode(iSelA) : (UINT)L'A');
		}
		if (pFont) {
			m_pPara->SetFont(iSelA, iSelB, pFont, NULL);
		}
		else {
			bOk = FALSE;
		}
	}
	break;
	case FT_STYLE_ALIGN:
		
		m_pPara->SetAlign(0, iEnd, ch.nAlign, NULL);
		break;
	case FT_STYLE_BORDER_COLOR:
		m_pAnnot->SetColor(ch.clr);
		break;
	case FT_STYLE_FILL_COLOR:
		m_pAnnot->SetFillColor((ch.clr == CLR_INVALID) ? (unsigned int)-1 : (unsigned int)ch.clr);
		break;
	case FT_STYLE_OPACITY:
		m_pAnnot->SetOpacity(ch.fOpacity);
		break;
	case FT_STYLE_BORDER_WIDTH:
		m_pAnnot->SetBorderWidth((int)(ch.fSize + 0.5f));
		break;
	default:
		bOk = FALSE;
		break;
	}

	if (!bOk) {
		if (pStateBefore) PDSDK_ReleaseFreeTextState(pStateBefore);
		return;
	}
	AfterTextChanged();
	CommitTextOp(pStateBefore, iCaretBefore);
}

CAmdEdt_FreeTextAnnotHandler* CAmdEdt_FreeTextTool::GetFreeTextHandler()
{
	if (NULL == m_pApp) {
		return NULL;
	}
	iAmdEdt_AnnotHandler* pHandler = m_pApp->GetAnnotHandlerByAnnotType(ANNOT_TYPE_FREETEXT);
	return static_cast<CAmdEdt_FreeTextAnnotHandler*>(pHandler);
}

BOOL CAmdEdt_FreeTextTool::StopEditingForBar()
{
	
	BOOL bWillDelete = (m_bNewAnnot && IsCurrentTextEmpty());
	EndEdit(TRUE);
	return bWillDelete ? FALSE : TRUE;
}

void CAmdEdt_FreeTextTool::OnActivate(int bPersistent)
{
	
	ResetEditContext();
	m_nState = FT_STATE_IDLE;
	m_bLbtnDown = FALSE;

	
	if (m_pApp) {
		CWnd* pOwner = AfxGetMainWnd();
		if (NULL == m_pPropPane && pOwner) {
			m_pPropPane = new CFreeTextPropPane(pOwner);
			if (!m_pPropPane->Create(IDD_ANNOT_CONTEXT_PANE, pOwner)) {
				delete m_pPropPane;
				m_pPropPane = NULL;
			}
		}
		if (m_pPropPane) {
			m_pPropPane->SetOwnerTool(this);
			m_pPropPane->SetTool(m_nFreeTextType);
			m_pPropPane->HideNow();
			m_pApp->RegisterPopbarToMainBtn(ID_MBTN_ANNOT_FREETEXT_GRP, m_pPropPane);
		}
	}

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

void CAmdEdt_FreeTextTool::OnDeactivate(iAmdEdt_Tool* pWillActiveTool)
{
	if (m_pPropPane) {
		m_pPropPane->HideNow();
	}
	EndEdit(TRUE);
	m_nState = FT_STATE_IDLE;
	m_bLbtnDown = FALSE;
	m_pCurPageView = NULL;
	m_pCurDoc = NULL;
}

int CAmdEdt_FreeTextTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageView || NULL == m_pApp) {
		return FALSE;
	}

	




	if (FT_STATE_EDITING == m_nState) {
		PDSDK_FloatPoint ptPdf;
		pPageView->ViewToPDF(point, ptPdf);
		if (m_pAnnot && m_pAnnot->IsPointInEditArea(ptPdf.x, ptPdf.y)) {
			SetCaretFromPoint(pPageView, point);
			
			m_iSelAnchor = m_iCaret;
			m_bSelDragging = TRUE;
			pPageView->GetContainView()->InvalidateView();
			return TRUE;
		}
		





		EndEdit(FALSE);
		return TRUE;
	}

	
	





	if (2 == m_nFreeTextType) {
		if (FT_STATE_PICK_ANCHOR == m_nState) {
			PDSDK_FloatPoint ptCenter;
			pPageView->ViewToPDF(point, ptCenter);
			
			float fWidth = 0.f;
			float fHeight = 0.f;
			_GetFreeTextDefaultSize(2, fWidth, fHeight);
			PDSDK_FloatPoint ptA, ptB;
			ptA.x = ptCenter.x - fWidth * 0.5f; ptA.y = ptCenter.y - fHeight * 0.5f;
			ptB.x = ptCenter.x + fWidth * 0.5f; ptB.y = ptCenter.y + fHeight * 0.5f;
			CPoint ptAv, ptBv;
			pPageView->PDFToView(ptA, ptAv);
			pPageView->PDFToView(ptB, ptBv);
			m_ptStart = ptAv;			
			if (CreateAnnot(ptAv, ptBv) && m_pAnnot) {
				m_pAnnot->SetCalloutPoint(m_ptCalloutAnchorPdf.x, m_ptCalloutAnchorPdf.y);
				m_pAnnot->GenerateAppearance();
				m_nState = FT_STATE_IDLE;
				BeginEdit(m_pAnnot, pPageView);
			}
			else {
				m_nState = FT_STATE_IDLE;
			}
			return TRUE;
		}
		if (FT_STATE_IDLE != m_nState) {
			return TRUE;			
		}
		
		m_pCurPageView = pPageView;
		m_pCurDoc = pPageView->GetDocument();
		m_ptStart = point;
		m_ptAnchorPreview = point;
		pPageView->ViewToPDF(point, m_ptCalloutAnchorPdf);
		m_nState = FT_STATE_PICK_ANCHOR;
		pPageView->GetContainView()->InvalidateView();
		return TRUE;
	}

	
	m_pCurPageView = pPageView;
	m_pCurDoc = pPageView->GetDocument();
	m_ptStart = point;
	m_ptEnd = point;
	m_bLbtnDown = TRUE;
	m_nState = FT_STATE_CREATING;
	return TRUE;
}

int CAmdEdt_FreeTextTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	
	if (FT_STATE_EDITING == m_nState && m_bSelDragging && pPageView == m_pCurPageView) {
		if (m_pPara) {
			PDSDK_FloatPoint ptPdf;
			pPageView->ViewToPDF(point, ptPdf);
			int iCaret = m_pPara->GetCaretAt(&ptPdf);
			if (iCaret >= 0) {
				m_iCaret = iCaret;
				m_iSelEnd = (m_iSelAnchor >= 0 && m_iSelAnchor != m_iCaret) ? m_iSelAnchor : -1;
				m_bCaretOn = TRUE;
				pPageView->GetContainView()->InvalidateView();
			}
		}
		return TRUE;
	}

	
	if (FT_STATE_PICK_ANCHOR == m_nState) {
		if (pPageView != m_pCurPageView) {
			return FALSE;
		}
		m_ptAnchorPreview = point;
		if (pPageView) {
			pPageView->GetContainView()->InvalidateView();
		}
		return TRUE;
	}

	if (FT_STATE_CREATING != m_nState || !m_bLbtnDown || pPageView != m_pCurPageView) {
		return FALSE;
	}
	m_ptEnd = point;

	
	if (NULL == m_pAnnot) {
		int dx = abs(m_ptEnd.x - m_ptStart.x);
		int dy = abs(m_ptEnd.y - m_ptStart.y);
		if (dx < 8 && dy < 8) {
			return TRUE;
		}
		CreateAnnot(m_ptStart, m_ptEnd);
	}
	else {
		UpdateAnnotRect(m_ptEnd);
	}

	if (m_pCurPageView) {
		m_pCurPageView->GetContainView()->InvalidateView();
	}
	return TRUE;
}

int CAmdEdt_FreeTextTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	if (NULL == pPageView) {
		return FALSE;
	}
	if (FT_STATE_EDITING == m_nState) {
		m_bSelDragging = FALSE;
		return TRUE;
	}
	if (FT_STATE_CREATING != m_nState || !m_bLbtnDown) {
		return FALSE;
	}
	m_bLbtnDown = FALSE;
	m_nState = FT_STATE_IDLE;

	int dx = abs(point.x - m_ptStart.x);
	int dy = abs(point.y - m_ptStart.y);
	BOOL bClick = (dx < 8 && dy < 8);
	if (NULL == m_pAnnot) {
		if (bClick) {
			







			CreateAnnotDefault(m_ptStart);
		}
		else {
			CreateAnnot(m_ptStart, point);
		}
	}
	if (m_pAnnot) {
		if (!bClick) {
			UpdateAnnotRect(point);
		}
		
		if (2 != m_nFreeTextType) {
			BeginEdit(m_pAnnot, pPageView);
		}
	}
	return TRUE;
}

int CAmdEdt_FreeTextTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}

int CAmdEdt_FreeTextTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_FreeTextTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_FreeTextTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point)
{
	return FALSE;
}
int CAmdEdt_FreeTextTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point)
{
	return FALSE;
}

int CAmdEdt_FreeTextTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (pPageView != m_pCurPageView) {
		return FALSE;
	}
	if (FT_STATE_EDITING == m_nState) {
		
		DrawEditFrame(pPageView, hDC);
		DrawSelection(pPageView, hDC);
		DrawCaret(pPageView, hDC);
	}
	else if (FT_STATE_CREATING == m_nState) {
		DrawCreatingPreview(pPageView, hDC);
	}
	else if (FT_STATE_PICK_ANCHOR == m_nState) {
		DrawAnchorPreview(pPageView, hDC);
	}
	return TRUE;
}



BOOL CAmdEdt_FreeTextTool::CreateAnnot(const CPoint& ptStart, const CPoint& ptEnd)
{
	if (NULL == m_pCurPageView || NULL == m_pCurPageView->GetContainView()) {
		return FALSE;
	}
	IPDF_Page* pPage = m_pCurPageView->GetPDPage();
	if (NULL == pPage) {
		return FALSE;
	}
	IPDF_AnnotList* pList = pPage->LoadAnnotList();
	if (NULL == pList) {
		return FALSE;
	}

	IPDF_Annot* pAnnot = pList->AddAnnot(ANNOT_TYPE_FREETEXT);
	if (NULL == pAnnot) {
		return FALSE;
	}
	m_pAnnot = pAnnot;
	m_pAnnotDict = pAnnot->GetAnnotHandler();
	m_bNewAnnot = TRUE;		
	
	m_nUndoDepthAtCreate = -1;

	
	pAnnot->SetFreeTextType(m_nFreeTextType);

	pAnnot->SetFlags(ANNOT_FLAG_PRINT);
	
	AmdFreeTextStyle* pFtStyle = AmdFreeTextStyle_Get(m_nFreeTextType);
	pAnnot->SetColor(pFtStyle->clrBorder);
	pAnnot->SetBorderWidth(1);
	pAnnot->SetFillColor(pFtStyle->clrFill == CLR_INVALID ? (unsigned int)-1 : (unsigned int)pFtStyle->clrFill);
	pAnnot->SetOpacity(pFtStyle->nOpacity > 0 ? pFtStyle->nOpacity / 100.f : 1.f);
	CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(ANNOT_TYPE_FREETEXT);
	if (pSetting) {
		pAnnot->SetBorderStyle(pSetting->m_nBorderEffect);
		pAnnot->SetAuthor(pSetting->m_csAuthor);
		pAnnot->SetSubject(pSetting->m_csSubject);
	}
	CStringA csName = Annot_GenerateName();
	pAnnot->SetAnnotName(csName);
	CStringA csDate = Annot_GenerateDateString();
	pAnnot->SetDate(csDate, 0);
	pAnnot->SetDate(csDate, 1);

	UpdateAnnotRect(ptEnd);

	
	int index = -1;
	iAmdEdt_Document* pDoc = m_pCurPageView->GetDocument();
	if (pDoc) {
		iAmdEdt_Undo* pUndo = pDoc->GetUndo();
		iAmdEdt_PageView* pCurView = pDoc->GetCurPageView(&index);
		if (pCurView == m_pCurPageView && pUndo) {
			void* page_handler = pPage->GetHandler();
			CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pDoc, index,
				page_handler, pAnnot->GetAnnotHandler(), NULL);
			pUndo->AddItem(pUndoItem);
			
			
			m_nUndoDepthAtCreate = pUndo->GetCount() - 1;
		}
		pDoc->SetChanged(TRUE);
	}
	DWORD dwFlag = m_pCurPageView->GetModifyFlags();
	m_pCurPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	m_pCurPageView->GetContainView()->OnAddAnnot(m_pCurPageView, pAnnot);
	m_pCurPageView->GetContainView()->InvalidateView();
	return TRUE;
}










BOOL CAmdEdt_FreeTextTool::CreateAnnotDefault(const CPoint& ptStart)
{
	if (NULL == m_pCurPageView) {
		return FALSE;
	}
	float fWidth = 0.f;
	float fHeight = 0.f;
	_GetFreeTextDefaultSize(m_nFreeTextType, fWidth, fHeight);

	PDSDK_FloatPoint ptStartPdf, ptEndPdf;
	m_pCurPageView->ViewToPDF(ptStart, ptStartPdf);
	ptEndPdf.x = ptStartPdf.x + fWidth;
	ptEndPdf.y = ptStartPdf.y - fHeight;	
	CPoint ptEndView;
	m_pCurPageView->PDFToView(ptEndPdf, ptEndView);
	return CreateAnnot(ptStart, ptEndView);
}

void CAmdEdt_FreeTextTool::UpdateAnnotRect(const CPoint& ptEnd)
{
	if (NULL == m_pAnnot || NULL == m_pCurPageView) {
		return;
	}
	PDSDK_FloatPoint ptStart, ptEndPdf;
	m_pCurPageView->ViewToPDF(m_ptStart, ptStart);
	m_pCurPageView->ViewToPDF(ptEnd, ptEndPdf);

	
	float fWidth = 0.f;
	float fHeight = 0.f;
	_GetFreeTextDefaultSize(m_nFreeTextType, fWidth, fHeight);
	if (fabs(ptEndPdf.x - ptStart.x) < 8.f) {
		ptEndPdf.x = (ptEndPdf.x >= ptStart.x) ? (ptStart.x + fWidth) : (ptStart.x - fWidth);
	}
	if (fabs(ptEndPdf.y - ptStart.y) < 8.f) {
		ptEndPdf.y = (ptEndPdf.y > ptStart.y) ? (ptStart.y + fHeight) : (ptStart.y - fHeight);
	}

	PDSDK_FloatPoint* pPoints[2];
	pPoints[0] = &ptStart;
	pPoints[1] = &ptEndPdf;
	
	m_pAnnot->SetPoints(pPoints, 2);
}



void CAmdEdt_FreeTextTool::BeginEdit(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
{
	m_pAnnot = pAnnot;
	m_pAnnotDict = pAnnot ? pAnnot->GetAnnotHandler() : NULL;
	m_pCurPageView = pPageView;
	m_pCurDoc = pPageView ? pPageView->GetDocument() : NULL;
	m_iCaret = 0;
	m_iSelEnd = -1;
	m_iPendingCaret = -1;
	m_bCaretOn = TRUE;
	m_pPara = NULL;

	if (m_pAnnot) {
		
		m_pPara = m_pAnnot->StartEditText();
	}
	if (m_pPara) {
		int iCur = m_pPara->GetCurrentCaret();
		m_iCaret = (iCur >= 0) ? iCur : 0;
	}
	m_nState = FT_STATE_EDITING;
	m_bSelDragging = FALSE;
	m_iSelAnchor = -1;
	m_bTypingStyle = FALSE;
	m_fTypingSize = 0.f;
	m_csTypingFont.Empty();
	
	::SetCursor(::LoadCursor(NULL, IDC_IBEAM));
	StartCaretBlink(pPageView);
	if (pPageView && pPageView->GetContainView()) {
		pPageView->GetContainView()->InvalidateView();
	}
	
	if (m_pAnnot && pPageView) {
		CAmdEdt_FreeTextAnnotHandler* pHandler = GetFreeTextHandler();
		if (pHandler) {
			pHandler->ShowFreeTextBar(m_pAnnot, pPageView);
		}
	}
}

void CAmdEdt_FreeTextTool::EndEdit(BOOL bKeepTool)
{
	StopCaretBlink();
	m_iSelEnd = -1;
	m_bSelDragging = FALSE;
	m_iSelAnchor = -1;
	m_bTypingStyle = FALSE;
	{
		CAmdEdt_FreeTextAnnotHandler* pHandler = GetFreeTextHandler();
		if (pHandler) {
			pHandler->HideFreeTextBar();
		}
	}
	if (NULL == m_pAnnot) {
		m_nState = FT_STATE_IDLE;
		return;
	}
	





	if (m_bNewAnnot && IsCurrentTextEmpty()) {
		DeleteCurrentAnnot();
		m_pPara = NULL;
		m_pAnnot = NULL;
		m_pAnnotDict = NULL;
		m_iCaret = -1;
		m_iPendingCaret = -1;
		m_bNewAnnot = FALSE;
		m_nState = FT_STATE_IDLE;
		if (!bKeepTool && m_pApp) {
			m_pApp->SetCurTool(TNAME_HAND, TRUE);
		}
		return;
	}

	
	m_pAnnot->GenerateAppearance();
	




	if (m_pCurPageView && m_pCurPageView->GetContainView()) {
		m_pCurPageView->GetContainView()->OnUpdateAnnotContent(m_pCurPageView, m_pAnnot);
	}
	m_pPara = NULL;
	m_pAnnot = NULL;
	m_pAnnotDict = NULL;
	m_iCaret = -1;
	m_iPendingCaret = -1;
	m_bNewAnnot = FALSE;
	m_nState = FT_STATE_IDLE;
	if (m_pCurPageView) {
		m_pCurPageView->GetContainView()->InvalidateView();
	}
	if (!bKeepTool && m_pApp) {
		m_pApp->SetCurTool(TNAME_HAND, TRUE);
	}
}





void CAmdEdt_FreeTextTool::ResetEditContext()
{
	m_pPara = NULL;
	m_pAnnot = NULL;
	m_pAnnotDict = NULL;
	m_pCurPageView = NULL;
	m_pCurDoc = NULL;
	m_bNewAnnot = FALSE;
	m_nUndoDepthAtCreate = -1;
	m_iCaret = -1;
	m_iSelEnd = -1;
	m_iPendingCaret = -1;
	m_iSelAnchor = -1;
	m_bSelDragging = FALSE;
	m_bTypingStyle = FALSE;
	m_nState = FT_STATE_IDLE;
	m_bLbtnDown = FALSE;
}














void CAmdEdt_FreeTextTool::OnDocDidClose(iAmdEdt_Document* pDoc)
{
	
	CAmdEdt_FreeTextAnnotHandler* pHandler = GetFreeTextHandler();
	if (pHandler) {
		pHandler->OnDocumentClosed(pDoc);
	}

	
	if (NULL != pDoc && NULL != m_pCurDoc && m_pCurDoc != pDoc) {
		return;
	}

	if (FT_STATE_IDLE == m_nState && NULL == m_pCurPageView
		&& NULL == m_pAnnot && NULL == m_pPara) {
		return;
	}
	
	StopCaretBlink();
	ResetEditContext();
}






BOOL CAmdEdt_FreeTextTool::IsCurrentTextEmpty()
{
	if (m_pPara) {
		const wchar_t* psz = m_pPara->GetText(-1, -1);
		if (psz) {
			for (const wchar_t* p = psz; *p; p++) {
				if (*p != L' ' && *p != L'\t' && *p != L'\r' && *p != L'\n') {
					return FALSE;
				}
			}
			return TRUE;
		}
	}
	if (m_pAnnot) {
		const wchar_t* psz = m_pAnnot->GetContents();
		if (psz) {
			for (const wchar_t* p = psz; *p; p++) {
				if (*p != L' ' && *p != L'\t' && *p != L'\r' && *p != L'\n') {
					return FALSE;
				}
			}
		}
	}
	return TRUE;
}











void CAmdEdt_FreeTextTool::DeleteCurrentAnnot()
{
	if (NULL == m_pAnnot || NULL == m_pCurPageView) {
		return;
	}
	iAmdEdt_PageView* pPageView = m_pCurPageView;
	IPDF_Annot* pAnnot = m_pAnnot;
	iAmdEdt_Document* pDoc = pPageView->GetDocument();

	IPDF_Page* pPage = pPageView->GetPDPage();
	IPDF_AnnotList* pList = pPage ? pPage->LoadAnnotList() : NULL;
	if (NULL == pList) {
		return;
	}
	if (pPageView->GetContainView()) {
		pPageView->GetContainView()->OnDelAnnot(pPageView, pAnnot);
	}
	pList->RemoveAnnot(pAnnot);

	if (pDoc) {
		iAmdEdt_Undo* pUndo = pDoc->GetUndo();
		if (pUndo && m_nUndoDepthAtCreate >= 0) {
			
			pUndo->TruncateTo(m_nUndoDepthAtCreate);
		}
		pDoc->SetChanged(TRUE);
	}
	m_nUndoDepthAtCreate = -1;
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	if (pPageView->GetContainView()) {
		pPageView->GetContainView()->InvalidateView();
	}
}




void CAmdEdt_FreeTextTool::SelectAllText()
{
	m_iSelEnd = -1;
	if (NULL == m_pPara) {
		return;
	}
	int nCarets = m_pPara->CountCarets();
	if (nCarets <= 0) {
		return;
	}
	m_iCaret = nCarets - 1;		
	m_iSelEnd = 0;				
	m_bCaretOn = TRUE;
	StartCaretBlink(m_pCurPageView);
	if (m_pCurPageView && m_pCurPageView->GetContainView()) {
		m_pCurPageView->GetContainView()->InvalidateView();
	}
}


BOOL CAmdEdt_FreeTextTool::DeleteSelection()
{
	if (NULL == m_pPara || m_iSelEnd < 0 || m_iSelEnd == m_iCaret) {
		m_iSelEnd = -1;
		return FALSE;
	}
	int iA = (m_iSelEnd < m_iCaret) ? m_iSelEnd : m_iCaret;
	int iB = (m_iSelEnd < m_iCaret) ? m_iCaret : m_iSelEnd;
	BOOL bOk = m_pPara->DeleteText(iA, iB, NULL) ? TRUE : FALSE;
	if (bOk) {
		m_iCaret = iA;
	}
	m_iSelEnd = -1;
	return bOk;
}


void CAmdEdt_FreeTextTool::DrawSelection(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (NULL == m_pPara || NULL == pPageView || NULL == hDC) {
		return;
	}
	if (m_iSelEnd < 0 || m_iSelEnd == m_iCaret) {
		return;
	}
	int iA = (m_iSelEnd < m_iCaret) ? m_iSelEnd : m_iCaret;
	int iB = (m_iSelEnd < m_iCaret) ? m_iCaret : m_iSelEnd;
	int nBoxs = m_pPara->CountSelBox(iA, iB);
	if (nBoxs <= 0) {
		return;
	}
	






	Gdiplus::Graphics g(hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	const Gdiplus::Color cSel = CSkinMgr::Get()->GetAnnotSelectionColor();
	Gdiplus::SolidBrush brSel(Gdiplus::Color(100, cSel.GetR(), cSel.GetG(), cSel.GetB()));
	for (int i = 0; i < nBoxs; i++) {
		PDSDK_FloatBox box;
		if (!m_pPara->GetSelBox(i, &box)) {
			continue;
		}
		PDSDK_FloatPoint pts[4];
		pts[0].x = box.left_top_x;		pts[0].y = box.left_top_y;
		pts[1].x = box.right_top_x;		pts[1].y = box.right_top_y;
		pts[2].x = box.right_bottom_x;	pts[2].y = box.right_bottom_y;
		pts[3].x = box.left_bottom_x;	pts[3].y = box.left_bottom_y;
		Gdiplus::PointF gp[4];
		for (int k = 0; k < 4; k++) {
			CPoint pt;
			pPageView->PDFToView(pts[k], pt);
			gp[k].X = (Gdiplus::REAL)pt.x;
			gp[k].Y = (Gdiplus::REAL)pt.y;
		}
		Gdiplus::GraphicsPath path;
		path.AddPolygon(gp, 4);
		g.FillPath(&brSel, &path);
	}
}

void CAmdEdt_FreeTextTool::StartCaretBlink(iAmdEdt_PageView* pPageView)
{
	if (NULL == pPageView) {
		pPageView = m_pCurPageView;
	}
	CAmdEdt_PDFView* pView = pPageView ? (CAmdEdt_PDFView*)pPageView->GetContainView() : NULL;
	if (pView) {
		pView->SetTimer(TIMER_FT_CARET, 530, NULL);
	}
}

void CAmdEdt_FreeTextTool::StopCaretBlink()
{
	CAmdEdt_PDFView* pView = m_pCurPageView ? (CAmdEdt_PDFView*)m_pCurPageView->GetContainView() : NULL;
	if (pView) {
		pView->KillTimer(TIMER_FT_CARET);
	}
	m_bCaretOn = TRUE;
}


BOOL CAmdEdt_FreeTextTool::OnCaretTimer()
{
	if (FT_STATE_EDITING != m_nState || NULL == m_pCurPageView || NULL == m_pCurPageView->GetContainView()) {
		return FALSE;
	}
	m_bCaretOn = !m_bCaretOn;

	PDSDK_FloatPoint top, bottom;
	if (GetCaretPoints(top, bottom)) {
		CPoint ptTop, ptBottom;
		m_pCurPageView->PDFToView(top, ptTop);
		m_pCurPageView->PDFToView(bottom, ptBottom);
		CRect rc(ptTop, ptBottom);
		rc.NormalizeRect();
		rc.InflateRect(2, 2);
		if (rc.Width() < 2) {
			rc.right = rc.left + 2;
		}
		m_pCurPageView->GetContainView()->InvalidateViewRect(rc.left, rc.top, rc.right, rc.bottom);
	}
	return TRUE;
}

void CAmdEdt_FreeTextTool::SetCaretFromPoint(iAmdEdt_PageView* pPageView, const CPoint& point)
{
	if (NULL == m_pPara || NULL == pPageView) {
		return;
	}
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	int iCaret = m_pPara->GetCaretAt(&pt);
	if (iCaret >= 0) {
		m_iCaret = iCaret;
		
		
		
		int n = m_pPara->CountCarets();
		if (n > 0) {
			int iS = m_iCaret;
			if (iS >= n) iS = n - 1;
			if (iS < 0) iS = 0;
			float fs = m_pPara->GetFontSize(iS);
			m_fTypingSize = (fs > 0.5f) ? fs : 12.f;
			m_clrTypingText = AmdFtColorrefFromRgb(m_pPara->GetFontColor(iS));
			IPDF_Font* pf = m_pPara->GetFont(iS);
			if (pf) {
				const wchar_t* nm = pf->GetFamilyName();
				if (nm && nm[0]) {
					m_csTypingFont = nm;
				}
			}
			m_bTypingStyle = TRUE;
		}
		else {
			m_bTypingStyle = FALSE;
		}
	}
	else {
		m_bTypingStyle = FALSE;
	}
	m_iSelEnd = -1;			
	m_bCaretOn = TRUE;
	
	{
		CAmdEdt_FreeTextAnnotHandler* pHandler = GetFreeTextHandler();
		if (pHandler && m_pAnnot) {
			pHandler->RefreshFreeTextBar(m_pAnnot, pPageView);
		}
	}
	StartCaretBlink(pPageView);
}

void CAmdEdt_FreeTextTool::AfterTextChanged()
{
	if (NULL == m_pAnnot) {
		return;
	}
	
	PDSDK_FloatPoint ptCaret;
	ptCaret.x = ptCaret.y = 0.f;
	BOOL bHasPos = FALSE;
	if (m_pPara && m_iCaret >= 0) {
		PDSDK_FloatPoint top, bottom;
		top.x = top.y = bottom.x = bottom.y = 0.f;
		if (m_pPara->GetCaretPos(m_iCaret, &top, &bottom)) {
			ptCaret = top;
			bHasPos = TRUE;
		}
	}

	
	m_pAnnot->GenerateAppearance();
	m_pPara = m_pAnnot->StartEditText();
	m_bCaretOn = TRUE;						
	StartCaretBlink(m_pCurPageView);

	
	
	
	
	
	
	
	
	if (m_pPara) {
		int nCarets = m_pPara->CountCarets();
		if (m_iCaret < 0 || m_iCaret >= nCarets) {
			if (bHasPos) {
				int i = m_pPara->GetCaretAt(&ptCaret);
				if (i >= 0) {
					m_iCaret = i;
				}
			}
			if (m_iCaret < 0) {
				m_iCaret = 0;
			}
			else if (m_iCaret >= nCarets && nCarets > 0) {
				m_iCaret = nCarets - 1;
			}
		}
	}
	if (m_pCurPageView) {
		m_pCurPageView->GetDocument()->SetChanged(TRUE);
		DWORD dwFlag = m_pCurPageView->GetModifyFlags();
		m_pCurPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
		m_pCurPageView->GetContainView()->InvalidateView();
	}
}

IPDF_Font* CAmdEdt_FreeTextTool::GetFontForChar(UINT nChar)
{
	if (NULL == m_pCurPageView) {
		return NULL;
	}
	iAmdEdt_Document* pAmdDoc = m_pCurPageView->GetDocument();
	if (NULL == pAmdDoc) {
		return NULL;
	}
	IPDF_Document* pPDDoc = pAmdDoc->GetPDDoc();
	if (NULL == pPDDoc) {
		return NULL;
	}

	
	IPDF_Font* pCurFont = NULL;
	if (m_pPara && m_iCaret >= 0) {
		
		int n = m_pPara->CountCarets();
		int iF = m_iCaret;
		if (n > 0 && iF >= n) iF = n - 1;
		if (iF < 0) iF = 0;
		pCurFont = m_pPara->GetFont(iF);
	}
	if (pCurFont && pCurFont->IsCharExist(nChar)) {
		return pCurFont;
	}

	int nCharset = _CharsetFromUnicode(nChar);
	BOOL bCJK = _IsCJKCharset(nCharset);
	iAmdEdt_FontMapper* pMapper = m_pApp ? m_pApp->GetFontMapper() : NULL;

	
	if (bCJK) {
		IPDF_Font* pSysFont = _AddSysFontForChar(pMapper, pPDDoc, nCharset, nChar);
		if (pSysFont) {
			return pSysFont;
		}
		
		return NULL;
	}

	
	if (pCurFont && pMapper) {
		int iFont = pMapper->FindFont(pCurFont, nCharset,
			pCurFont->IsVertical(), pCurFont->IsItalic(), pCurFont->IsBold(), TRUE, TRUE);
		IPDF_Font* pMapped = pMapper->AddFontToPDF(pPDDoc, iFont);
		if (pMapped && pMapped->IsCharExist(nChar)) {
			return pMapped;
		}
	}

	
	return pPDDoc->AddStdFont("Helvetica", PDF_ENCODING_WINANSI);
}



int CAmdEdt_FreeTextTool::OnChar(UINT nChar, UINT nFlags)
{
	if (FT_STATE_EDITING != m_nState || NULL == m_pPara || m_iCaret < 0) {
		return FALSE;
	}
	if (nChar == VK_BACK || nChar == VK_RETURN || nChar == VK_ESCAPE) {
		return FALSE;	
	}

	
	int iCaretBefore = -1;
	void* pStateBefore = CaptureTextOp(iCaretBefore);
	BOOL bMutated = FALSE;

	
	if (m_iSelEnd >= 0 && m_iSelEnd != m_iCaret) {
		if (DeleteSelection()) {
			bMutated = TRUE;
		}
		else {
			m_iSelEnd = -1;
		}
	}

	
	AmdFreeTextStyle* pFtStyle = AmdFreeTextStyle_Get(m_nFreeTextType);
	IPDF_Font* pFont = NULL;
	
	if (m_bTypingStyle && !m_csTypingFont.IsEmpty()) {
		pFont = _FindFontForDefault(m_pApp, m_pCurPageView ? m_pCurPageView->GetDocument() : NULL,
			m_csTypingFont, nChar);
	}
	if (NULL == pFont && m_bNewAnnot && !pFtStyle->csFont.IsEmpty()) {
		pFont = _FindFontForDefault(m_pApp, m_pCurPageView ? m_pCurPageView->GetDocument() : NULL,
			pFtStyle->csFont, nChar);
	}
	if (NULL == pFont) {
		pFont = GetFontForChar(nChar);
	}
	if (NULL == pFont) {
		
		if (bMutated) {
			AfterTextChanged();
			CommitTextOp(pStateBefore, iCaretBefore);
		}
		else if (pStateBefore) {
			PDSDK_ReleaseFreeTextState(pStateBefore);
		}
		return FALSE;
	}

	unsigned int clr = RGB(0, 0, 0);
	float fFontSize = 12.f;
	if (m_bTypingStyle) {
		
		clr = AmdFtRgbFromColorref(m_clrTypingText);
		if (m_fTypingSize > 0.5f) {
			fFontSize = m_fTypingSize;
		}
	}
	else if (m_bNewAnnot) {
		clr = AmdFtRgbFromColorref(pFtStyle->clrText);	
		fFontSize = pFtStyle->fSize;
	}
	else {
		
		
		
		int iC = -1;
		if (m_pPara) {
			int n = m_pPara->CountCarets();
			if (n > 0) {
				
				
				iC = m_iCaret;
				if (iC >= n) iC = n - 1;
				if (iC < 0) iC = 0;
			}
		}
		if (iC >= 0) {
			clr = m_pPara->GetFontColor(iC);	
			float f = m_pPara->GetFontSize(iC);
			if (f > 0.5f) {
				fFontSize = f;
			}
		}
		else if (m_pAnnot) {
			m_pAnnot->GetColor(clr);					
			clr = AmdFtRgbFromColorref((COLORREF)clr);	
		}
	}

	wchar_t szText[2] = { 0, 0 };
	szText[0] = (wchar_t)nChar;

	int nRet = m_pPara->InsertText(m_iCaret, pFont, fFontSize, clr, szText, 0, 0, 0, NULL);
	if (nRet) {
		int iCur = m_pPara->GetCurrentCaret();
		if (iCur >= 0) {
			m_iCaret = iCur;
		}
		bMutated = TRUE;
	}
	if (bMutated) {
		AfterTextChanged();
		CommitTextOp(pStateBefore, iCaretBefore);
	}
	else if (pStateBefore) {
		PDSDK_ReleaseFreeTextState(pStateBefore);
	}
	return TRUE;
}

int CAmdEdt_FreeTextTool::OnKeyDown(UINT nKeyCode, UINT nFlags)
{
	
	if (FT_STATE_PICK_ANCHOR == m_nState) {
		if (nKeyCode == VK_ESCAPE) {
			m_nState = FT_STATE_IDLE;
			if (m_pCurPageView) {
				m_pCurPageView->GetContainView()->InvalidateView();
			}
			return TRUE;
		}
		return FALSE;
	}
	if (FT_STATE_EDITING != m_nState) {
		return FALSE;
	}
	if (nKeyCode == VK_ESCAPE) {
		EndEdit(FALSE);
		return TRUE;
	}
	if (NULL == m_pPara || m_iCaret < 0) {
		return FALSE;
	}

	
	if ((nKeyCode == VK_BACK || nKeyCode == VK_DELETE)
		&& m_iSelEnd >= 0 && m_iSelEnd != m_iCaret) {
		int iCaretBeforeSel = -1;
		void* pStateBeforeSel = CaptureTextOp(iCaretBeforeSel);
		if (DeleteSelection()) {
			AfterTextChanged();
			CommitTextOp(pStateBeforeSel, iCaretBeforeSel);
		}
		else if (pStateBeforeSel) {
			PDSDK_ReleaseFreeTextState(pStateBeforeSel);
		}
		return TRUE;
	}

	if (nKeyCode != VK_BACK && nKeyCode != VK_DELETE && nKeyCode != VK_RETURN) {
		return FALSE;
	}

	int iCaretBefore = -1;
	void* pStateBefore = CaptureTextOp(iCaretBefore);
	BOOL bChanged = FALSE;
	if (nKeyCode == VK_BACK) {
		if (m_pPara->BackSpaceAt(m_iCaret, NULL)) {
			int iCur = m_pPara->GetCurrentCaret();
			if (iCur >= 0) {
				m_iCaret = iCur;
			}
			bChanged = TRUE;
		}
	}
	else if (nKeyCode == VK_DELETE) {
		if (m_pPara->DeleteText(m_iCaret, m_iCaret + 1, NULL)) {
			bChanged = TRUE;
		}
	}
	else if (nKeyCode == VK_RETURN) {
		int nRet2 = m_pPara->InsertReturn(m_iCaret, NULL);
		if (nRet2) {
			int iCur = m_pPara->GetCurrentCaret();
			if (iCur >= 0) {
				m_iCaret = iCur;
			}
			bChanged = TRUE;
		}
	}

	if (bChanged) {
		AfterTextChanged();
		CommitTextOp(pStateBefore, iCaretBefore);
		return TRUE;
	}
	if (pStateBefore) {
		PDSDK_ReleaseFreeTextState(pStateBefore);
	}
	return FALSE;
}







void CAmdEdt_FreeTextTool::DrawEditFrame(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (NULL == m_pAnnot || NULL == pPageView || NULL == hDC) {
		return;
	}
	PDSDK_FloatRect rc = m_pAnnot->GetRect();
	CRect rcView;
	pPageView->PDFToView(rc, rcView);
	if (rcView.Width() < 2 || rcView.Height() < 2) {
		return;
	}
	CDC* pDC = CDC::FromHandle(hDC);
	if (NULL == pDC) {
		return;
	}
	CPen pen(PS_SOLID, 1, ANNOT_SEL_COLOR);
	CPen* pOldPen = pDC->SelectObject(&pen);
	CBrush* pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	pDC->Rectangle(rcView);
	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}









BOOL CAmdEdt_FreeTextTool::GetCaretPoints(PDSDK_FloatPoint& top, PDSDK_FloatPoint& bottom)
{
	if (NULL == m_pAnnot) {
		return FALSE;
	}
	top.x = top.y = bottom.x = bottom.y = 0.f;

	PDSDK_FloatRect rc = m_pAnnot->GetRect();
	rc.Normalize();
	float fBorder = (float)m_pAnnot->GetBorderWidth();
	float fPad = fBorder + 2.f;

	if (m_pPara && m_iCaret >= 0 && m_pPara->GetCaretPos(m_iCaret, &top, &bottom)) {
		BOOL bTopIn = (top.x >= rc.left - fPad && top.x <= rc.right + fPad
			&& top.y >= rc.bottom - fPad && top.y <= rc.top + fPad);
		BOOL bBottomIn = (bottom.x >= rc.left - fPad && bottom.x <= rc.right + fPad
			&& bottom.y >= rc.bottom - fPad && bottom.y <= rc.top + fPad);
		if (bTopIn && bBottomIn) {
			return TRUE;
		}
	}

	
	float fSize = 12.f;
	if (m_pPara && m_iCaret >= 0) {
		float f = m_pPara->GetFontSize(m_iCaret);
		if (f > 0.5f) {
			fSize = f;
		}
	}
	top.x = rc.left + fBorder + 1.f;
	bottom.x = top.x;
	top.y = rc.top - fBorder;
	bottom.y = top.y - fSize;
	if (bottom.y < rc.bottom) {
		bottom.y = rc.bottom;
	}
	return TRUE;
}

void CAmdEdt_FreeTextTool::DrawCaret(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (NULL == pPageView || NULL == hDC || !m_bCaretOn) {
		return;
	}
	PDSDK_FloatPoint top, bottom;
	if (!GetCaretPoints(top, bottom)) {
		return;
	}
	CPoint ptTop, ptBottom;
	pPageView->PDFToView(top, ptTop);
	pPageView->PDFToView(bottom, ptBottom);
	if (ptTop == ptBottom) {
		ptBottom.y = ptTop.y + 12;
	}

	
	CDC* pDC = CDC::FromHandle(hDC);
	if (NULL == pDC) {
		return;
	}
	int nOldRop = pDC->SetROP2(R2_NOTXORPEN);
	CPen pen(PS_SOLID, 1, RGB(0, 0, 0));
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(ptTop);
	pDC->LineTo(ptBottom);
	pDC->SelectObject(pOldPen);
	pDC->SetROP2(nOldRop);
}

void CAmdEdt_FreeTextTool::DrawCreatingPreview(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (NULL == pPageView || NULL == hDC || NULL == m_pCurPageView) {
		return;
	}
	CDC* pDC = CDC::FromHandle(hDC);
	if (NULL == pDC) {
		return;
	}
	int nOldRop = pDC->SetROP2(R2_NOTXORPEN);
	CBrush* pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	CPen pen(PS_DOT, 1, RGB(0, 0, 0));
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->Rectangle(CRect(m_ptStart, m_ptEnd));
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
	pDC->SetROP2(nOldRop);
}







void CAmdEdt_FreeTextTool::DrawAnchorPreview(iAmdEdt_PageView* pPageView, HDC hDC)
{
	if (NULL == pPageView || NULL == hDC || pPageView != m_pCurPageView) {
		return;
	}
	CDC* pDC = CDC::FromHandle(hDC);
	if (NULL == pDC) {
		return;
	}

	
	float fWidth = 0.f;
	float fHeight = 0.f;
	_GetFreeTextDefaultSize(2, fWidth, fHeight);
	PDSDK_FloatPoint ptMousePdf;
	pPageView->ViewToPDF(m_ptAnchorPreview, ptMousePdf);
	PDSDK_FloatRect rcPreview(ptMousePdf.x - fWidth * 0.5f, ptMousePdf.y - fHeight * 0.5f,
		ptMousePdf.x + fWidth * 0.5f, ptMousePdf.y + fHeight * 0.5f);
	CRect rcBox;
	pPageView->PDFToView(rcPreview, rcBox);

	
	CPoint ptStart = m_ptStart;			
	const int nKnee = 10;
	CPoint ptKnee, ptEnd;
	int midX = (rcBox.left + rcBox.right) / 2;
	int midY = (rcBox.top + rcBox.bottom) / 2;
	if (ptStart.x < rcBox.left - nKnee) {
		ptKnee = CPoint(rcBox.left - nKnee, midY);  ptEnd = CPoint(rcBox.left, midY);
	}
	else if (ptStart.x > rcBox.right + nKnee) {
		ptKnee = CPoint(rcBox.right + nKnee, midY); ptEnd = CPoint(rcBox.right, midY);
	}
	else if (ptStart.y < rcBox.bottom - nKnee) {
		ptKnee = CPoint(midX, rcBox.bottom - nKnee); ptEnd = CPoint(midX, rcBox.bottom);
	}
	else if (ptStart.y > rcBox.top + nKnee) {
		ptKnee = CPoint(midX, rcBox.top + nKnee);    ptEnd = CPoint(midX, rcBox.top);
	}
	else if (ptStart.x < midX) {
		ptKnee = CPoint(rcBox.left - nKnee, midY);   ptEnd = CPoint(rcBox.left, midY);
	}
	else {
		ptKnee = CPoint(rcBox.right + nKnee, midY);  ptEnd = CPoint(rcBox.right, midY);
	}

	int nOldRop = pDC->SetROP2(R2_NOTXORPEN);
	CBrush* pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	CPen pen(PS_DOT, 1, RGB(0, 0, 0));
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->Rectangle(rcBox);					
	pDC->MoveTo(ptStart);					
	pDC->LineTo(ptKnee);
	pDC->LineTo(ptEnd);
	pDC->MoveTo(ptStart.x - 5, ptStart.y);	
	pDC->LineTo(ptStart.x + 5, ptStart.y);
	pDC->MoveTo(ptStart.x, ptStart.y - 5);
	pDC->LineTo(ptStart.x, ptStart.y + 5);
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
	pDC->SetROP2(nOldRop);
}




void* CAmdEdt_FreeTextTool::CaptureTextOp(int& iCaretBefore)
{
	iCaretBefore = m_iCaret;
	if (NULL == m_pAnnot || NULL == m_pPara) {
		return NULL;
	}
	return m_pAnnot->SaveFreeTextState();
}







void CAmdEdt_FreeTextTool::CommitTextOp(void* pStateBefore, int iCaretBefore)
{
	if (NULL == pStateBefore) {
		return;
	}
	if (NULL == m_pAnnot || NULL == m_pPara || NULL == m_pCurPageView) {
		PDSDK_ReleaseFreeTextState(pStateBefore);
		return;
	}
	void* pStateAfter = m_pAnnot->SaveFreeTextState();
	iAmdEdt_Document* pDoc = m_pCurPageView->GetDocument();
	IPDF_Page* pPage = m_pCurPageView->GetPDPage();
	if (NULL == pStateAfter || NULL == pDoc || NULL == pPage || NULL == pDoc->GetUndo()) {
		PDSDK_ReleaseFreeTextState(pStateBefore);
		if (pStateAfter) {
			PDSDK_ReleaseFreeTextState(pStateAfter);
		}
		return;
	}

	CAmdEdt_AnnotUndo_FreeTextText* pItem = new CAmdEdt_AnnotUndo_FreeTextText(
		pDoc, m_pCurPageView->GetPageViewIndex(), pPage->GetHandler(),
		m_pAnnot->GetAnnotHandler(), pStateBefore, pStateAfter);
	pItem->m_iCaretBefore = iCaretBefore;
	int iCur = m_pPara->GetCurrentCaret();
	pItem->m_iCaretAfter = (iCur >= 0) ? iCur : m_iCaret;
	pDoc->GetUndo()->AddItem(pItem);

	pDoc->SetChanged(TRUE);
	DWORD dwFlag = m_pCurPageView->GetModifyFlags();
	m_pCurPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
}







void CAmdEdt_FreeTextTool::OnAfterUndoRedo()
{
	if (FT_STATE_EDITING != m_nState) {
		return;
	}
	IPDF_Annot* pAnnot = NULL;
	if (m_pCurPageView && m_pAnnotDict) {
		IPDF_Page* pPage = m_pCurPageView->GetPDPage();
		IPDF_AnnotList* pList = pPage ? pPage->LoadAnnotList() : NULL;
		pAnnot = pList ? pList->GetAnnotByAnnotHandler(m_pAnnotDict) : NULL;
	}

	if (NULL == pAnnot) {
		
		StopCaretBlink();
		m_pPara = NULL;
		m_pAnnot = NULL;
		m_pAnnotDict = NULL;
		m_iCaret = -1;
		m_iPendingCaret = -1;
		m_iSelEnd = -1;
		m_bNewAnnot = FALSE;
		m_nState = FT_STATE_IDLE;
		if (m_pCurPageView && m_pCurPageView->GetContainView()) {
			m_pCurPageView->GetContainView()->InvalidateView();
		}
		if (m_pApp) {
			m_pApp->SetCurTool(TNAME_HAND, TRUE);
		}
		return;
	}

	m_pAnnot = pAnnot;
	m_pPara = pAnnot->StartEditText();
	if (m_iPendingCaret >= 0) {
		m_iCaret = m_iPendingCaret;
	}
	m_iPendingCaret = -1;
	if (m_pPara) {
		int nCarets = m_pPara->CountCarets();
		if (m_iCaret < 0) {
			m_iCaret = 0;
		}
		if (nCarets > 0 && m_iCaret >= nCarets) {
			m_iCaret = nCarets - 1;
		}
	}
	else {
		m_iCaret = -1;
	}
	m_iSelEnd = -1;
	m_bCaretOn = TRUE;
	StartCaretBlink(m_pCurPageView);
	if (m_pCurPageView && m_pCurPageView->GetContainView()) {
		m_pCurPageView->GetContainView()->InvalidateView();
	}
}

int CAmdEdt_FreeTextTool::IsProcessing()
{
	return (FT_STATE_IDLE != m_nState) ? TRUE : FALSE;
}

