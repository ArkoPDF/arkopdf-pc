#include "pch.h"
#include "redact_engine.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"
#include "../internalSDK/iAmdEdt_FontMapper.h"
#include "../PDSDK/include/ipdf_pageobject.h"
#include "../PDSDK/include/ipdf_attatchment.h"
#include "../PDSDK/include/ipdf_bookmark.h"
#include "../PDSDK/include/ipdf_document.h"

#include <vector>
#include <cwchar>

static const wchar_t* kRedactSubject = L"ArkoPDF-Redact";
static const wchar_t* kRedactedSubject = L"ArkoPDF-Redacted";

static unsigned int _ColorToArgb(COLORREF cr)
{
	return (GetRValue(cr) << 16) | (GetGValue(cr) << 8) | GetBValue(cr);
}

static IPDF_Font* _GetRedactFont(IPDF_Document* pDoc)
{
	if (NULL == pDoc) {
		return NULL;
	}
	iAmdEdt_FontMapper* pMapper = theApp.GetFontMapper();
	if (NULL == pMapper) {
		return NULL;
	}
	CString csFont = CAmdEdt_RedactEngine::Appearance().fontName;
	int iFont = pMapper->FindFont(csFont);
	if (iFont <= 0) {
		iFont = pMapper->FindFont(0);
	}
	if (iFont <= 0) {
		return NULL;
	}
	return pMapper->AddFontToPDF(pDoc, iFont);
}

static float _ApproxTextWidth(const CString& text, float fontSize)
{
	float width = 0.0f;
	for (int i = 0; i < text.GetLength(); i++) {
		wchar_t ch = text[i];
		width += (ch > 0x7f) ? fontSize : fontSize * 0.55f;
	}
	return width;
}


static bool _AddOverlayBlock(IPDF_Page* pPage, IPDF_Document* pPDoc,
	const PDSDK_FloatRect& rect, const CString& text)
{
	if (NULL == pPage) {
		return false;
	}
	RedactAppearance& app = CAmdEdt_RedactEngine::Appearance();

	float pts[8] = {
		rect.left, rect.bottom,
		rect.right, rect.bottom,
		rect.right, rect.top,
		rect.left, rect.top
	};
	int flags[4] = {
		PDF_PATHFLAG_MOVETO,
		PDF_PATHFLAG_LINETO,
		PDF_PATHFLAG_LINETO,
		PDF_PATHFLAG_LINETO | PDF_PATHFLAG_CLOSE
	};
	IPDF_PageObject* pBlock = pPage->AddPath(0, (unsigned int)-1,
		_ColorToArgb(app.fill), pts, flags, 4);
	if (NULL == pBlock) {
		return false;
	}

	if (text.IsEmpty()) {
		return true;
	}
	IPDF_Font* pFont = _GetRedactFont(pPDoc);
	if (NULL == pFont) {
		return true;
	}

	float fontSize = (float)(app.fontSize > 0 ? app.fontSize : 10);
	float textW = _ApproxTextWidth(text, fontSize);
	float x = rect.left + 3;
	if (app.align == 1) {
		x = (rect.left + rect.right - textW) / 2.0f;
	}
	else if (app.align == 2) {
		x = rect.right - textW - 3;
	}
	if (x < rect.left + 1) {
		x = rect.left + 1;
	}
	float y = (rect.bottom + rect.top) / 2.0f - fontSize * 0.35f;

	CString csText = text;
	pPage->AddText(csText, x, y, pFont, fontSize, _ColorToArgb(app.fontColor));
	return true;
}

RedactAppearance& CAmdEdt_RedactEngine::Appearance()
{
	static RedactAppearance s_app = {
		RGB(17, 19, 24),	
		FALSE,				
		L"",				
		L"",				
		10,					
		RGB(255, 255, 255),	
		1					
	};
	static bool s_bInit = false;
	if (!s_bInit) {
		s_app.overlayText = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REDACT_CHIP_DELETED);
		CSkinMgr* pSkin = CSkinMgr::Get();
		s_app.fontName = pSkin ? pSkin->m_csFontMain : CString(L"Segoe UI");
		s_bInit = true;
	}
	return s_app;
}

const wchar_t* CAmdEdt_RedactEngine::MarkSubject()
{
	return kRedactSubject;
}

const wchar_t* CAmdEdt_RedactEngine::AppliedSubject()
{
	return kRedactedSubject;
}

bool CAmdEdt_RedactEngine::IsMark(IPDF_Annot* pAnnot)
{
	if (NULL == pAnnot) {
		return false;
	}
	const wchar_t* csSubject = pAnnot->GetSubject();
	if (csSubject != NULL && 0 == wcscmp(csSubject, kRedactedSubject)) {
		return false;
	}
	if (pAnnot->GetType() == ANNOT_TYPE_REDACT) {
		return true;
	}
	
	return pAnnot->GetType() == ANNOT_TYPE_SQUARE
		&& csSubject != NULL && 0 == wcscmp(csSubject, kRedactSubject);
}

CString CAmdEdt_RedactEngine::GetMarkText(IPDF_Annot* pAnnot)
{
	if (NULL == pAnnot) {
		return CString();
	}
	const wchar_t* cs = pAnnot->GetContents();
	return cs != NULL ? CString(cs) : CString();
}

void CAmdEdt_RedactEngine::SetMarkText(IPDF_Annot* pAnnot, const CString& text)
{
	if (NULL == pAnnot) {
		return;
	}
	pAnnot->SetContents(text, FALSE);
	pAnnot->GenerateAppearance();
}

void CAmdEdt_RedactEngine::CollectMarks(iAmdEdt_Document* pDoc, std::vector<RedactMarkInfo>& marks)
{
	marks.clear();
	if (NULL == pDoc) {
		return;
	}
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (NULL == pView) {
			continue;
		}
		IPDF_AnnotList* pAnnots = pView->GetAnnotList();
		if (NULL == pAnnots) {
			continue;
		}
		int nAnnots = pAnnots->Count();
		for (int j = 0; j < nAnnots; j++) {
			IPDF_Annot* pAnnot = pAnnots->GetAnnot(j);
			if (!IsMark(pAnnot)) {
				continue;
			}
			RedactMarkInfo info;
			info.page = i;
			info.index = j;
			info.annot = pAnnot;
			info.rect = pAnnot->GetRect();
			info.rect.Normalize();
			info.text = GetMarkText(pAnnot);
			marks.push_back(info);
		}
	}
}

int CAmdEdt_RedactEngine::CountMarks(iAmdEdt_Document* pDoc)
{
	std::vector<RedactMarkInfo> marks;
	CollectMarks(pDoc, marks);
	return (int)marks.size();
}

IPDF_Annot* CAmdEdt_RedactEngine::CreateMark(iAmdEdt_PageView* pPageView, PDSDK_FloatRect rect)
{
	if (NULL == pPageView) {
		return NULL;
	}
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (NULL == pPage) {
		return NULL;
	}
	IPDF_AnnotList* pAnnots = pPage->LoadAnnotList();
	if (NULL == pAnnots) {
		return NULL;
	}

	rect.Normalize();
	IPDF_Annot* pAnnot = pAnnots->AddAnnot(ANNOT_TYPE_REDACT);
	if (NULL == pAnnot) {
		return NULL;
	}

	RedactAppearance& app = Appearance();
	pAnnot->SetFlags(ANNOT_FLAG_PRINT);
	pAnnot->SetColor(COLOR_MAKERGB(242, 105, 105));	
	pAnnot->SetFillColor(COLOR_MAKERGB(GetRValue(app.fill), GetGValue(app.fill), GetBValue(app.fill)));
	pAnnot->SetOpacity(0.62f);						
	pAnnot->SetBorderWidth(1);
	pAnnot->SetBorderStyle(0);
	pAnnot->SetSubject(kRedactSubject);
	pAnnot->SetContents(app.overlay ? app.overlayText : CString(), FALSE);
	pAnnot->SetAuthor(L"ArkoPDF");

	PDSDK_FloatPoint ptLB;
	ptLB.x = rect.left;
	ptLB.y = rect.bottom;
	PDSDK_FloatPoint ptRT;
	ptRT.x = rect.right;
	ptRT.y = rect.top;
	PDSDK_FloatPoint* pPoints[2] = { &ptLB, &ptRT };
	pAnnot->SetPoints(pPoints, 2);
	pAnnot->GenerateAppearance();

	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (pDoc) {
		pDoc->SetChanged(TRUE);
	}
	DWORD dwFlag = pPageView->GetModifyFlags();
	pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_ANNOTS);
	if (pPageView->GetContainView()) {
		pPageView->GetContainView()->InvalidateView();
	}
	return pAnnot;
}

RedactApplyResult CAmdEdt_RedactEngine::Apply(iAmdEdt_App* pApp, RedactProgressFn fn, void* user, int pageFrom, int pageTo)
{
	RedactApplyResult result = { 0, 0, 0, 0 };
	if (NULL == pApp) {
		result.error = -1;
		return result;
	}
	iAmdEdt_Document* pDoc = pApp->GetCurDoc();
	if (NULL == pDoc) {
		result.error = -1;
		return result;
	}

	BOOL bModify = FALSE, bInsertDelRotate = FALSE, bCommentSign = FALSE;
	BOOL bFillFormSign = FALSE, bCopyText = FALSE, bContentAccess = FALSE, bAnyExceptExtractPages = FALSE;
	pDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		bFillFormSign, bCopyText, bContentAccess, bAnyExceptExtractPages);
	if (!bModify) {
		result.error = -2;
		return result;
	}

	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		if (pageFrom >= 0 && (i < pageFrom || i > pageTo)) {
			continue;
		}
		if (fn) {
			fn((i + 1) * 100 / (nPages > 0 ? nPages : 1), user);
		}
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (NULL == pView) {
			continue;
		}
		IPDF_Page* pPage = pView->GetPDPage();
		IPDF_AnnotList* pAnnots = pView->GetAnnotList();
		if (NULL == pPage || NULL == pAnnots) {
			continue;
		}

		std::vector<IPDF_Annot*> pageMarks;
		std::vector<PDSDK_FloatRect> rects;
		std::vector<CString> texts;
		int nAnnots = pAnnots->Count();
		for (int j = 0; j < nAnnots; j++) {
			IPDF_Annot* pAnnot = pAnnots->GetAnnot(j);
			if (!IsMark(pAnnot)) {
				continue;
			}
			PDSDK_FloatRect rc = pAnnot->GetRect();
			rc.Normalize();
			rects.push_back(rc);
			texts.push_back(GetMarkText(pAnnot));
			pageMarks.push_back(pAnnot);
		}
		if (pageMarks.empty()) {
			continue;
		}

		pPage->ParseContent();
		int nDeleted = pPage->DeleteContentObjects(rects.data(), (int)rects.size());
		if (nDeleted > 0) {
			result.objects += nDeleted;
		}

		std::vector<IPDF_Annot*> removeAnnots;
		for (size_t k = 0; k < pageMarks.size(); k++) {
			if (_AddOverlayBlock(pPage, pDoc->GetPDDoc(), rects[k], texts[k])) {
				removeAnnots.push_back(pageMarks[k]);
			}
			else {
				
				pageMarks[k]->SetColor(COLOR_MAKERGB(0, 0, 0));
				pageMarks[k]->SetFillColor(COLOR_MAKERGB(0, 0, 0));
				pageMarks[k]->SetOpacity(1.0f);
				pageMarks[k]->SetSubject(kRedactedSubject);
				pageMarks[k]->GenerateAppearance();
			}
		}
		for (size_t k = 0; k < removeAnnots.size(); k++) {
			pAnnots->RemoveAnnot(removeAnnots[k]);
		}

		pView->ReLoadPageText();
		pPage->GenerateContent();
		pView->SetModifyFlags(pView->GetModifyFlags() | PAGE_MODIFY_PAGEOBJ | PAGE_MODIFY_ANNOTS);
		pDoc->AddModifyPage(pPage->GetHandler());
		if (pView->GetContainView()) {
			pView->GetContainView()->SetViewContentChanged();
			pView->GetContainView()->InvalidateView();
		}

		result.marks += (int)pageMarks.size();
		result.pages++;
	}

	if (result.marks == 0) {
		result.error = -3;
		return result;
	}

	pDoc->SetChanged(TRUE);
	pDoc->SetModifyModule(MODIFY_MODULE_ANNOT | MODIFY_MODULE_CONTENTEDIT);
	pDoc->GetUndo()->Reset();
	return result;
}

int CAmdEdt_RedactEngine::ClearMarks(iAmdEdt_App* pApp)
{
	if (NULL == pApp) {
		return 0;
	}
	iAmdEdt_Document* pDoc = pApp->GetCurDoc();
	if (NULL == pDoc) {
		return 0;
	}

	int nRemoved = 0;
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (NULL == pView) {
			continue;
		}
		IPDF_AnnotList* pAnnots = pView->GetAnnotList();
		if (NULL == pAnnots) {
			continue;
		}

		std::vector<IPDF_Annot*> marks;
		int nAnnots = pAnnots->Count();
		for (int j = 0; j < nAnnots; j++) {
			IPDF_Annot* pAnnot = pAnnots->GetAnnot(j);
			if (IsMark(pAnnot)) {
				marks.push_back(pAnnot);
			}
		}
		for (size_t k = 0; k < marks.size(); k++) {
			pAnnots->RemoveAnnot(marks[k]);
			nRemoved++;
		}
		if (!marks.empty()) {
			pView->SetModifyFlags(pView->GetModifyFlags() | PAGE_MODIFY_ANNOTS);
			if (pView->GetContainView()) {
				pView->GetContainView()->InvalidateView();
			}
		}
	}

	if (nRemoved > 0) {
		pDoc->SetChanged(TRUE);
		pDoc->SetModifyModule(MODIFY_MODULE_ANNOT);
		pDoc->GetUndo()->Reset();
	}
	return nRemoved;
}

bool CAmdEdt_RedactEngine::RemoveMark(iAmdEdt_App* pApp, IPDF_Annot* pAnnot)
{
	if (NULL == pApp || NULL == pAnnot) {
		return false;
	}
	iAmdEdt_Document* pDoc = pApp->GetCurDoc();
	if (NULL == pDoc) {
		return false;
	}
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (NULL == pView) {
			continue;
		}
		IPDF_AnnotList* pAnnots = pView->GetAnnotList();
		if (NULL == pAnnots) {
			continue;
		}
		int nAnnots = pAnnots->Count();
		for (int j = 0; j < nAnnots; j++) {
			if (pAnnots->GetAnnot(j) == pAnnot) {
				pAnnots->RemoveAnnot(pAnnot);
				pView->SetModifyFlags(pView->GetModifyFlags() | PAGE_MODIFY_ANNOTS);
				pDoc->SetChanged(TRUE);
				pDoc->SetModifyModule(MODIFY_MODULE_ANNOT);
				if (pView->GetContainView()) {
					pView->GetContainView()->InvalidateView();
				}
				return true;
			}
		}
	}
	return false;
}


int CAmdEdt_RedactEngine::RemoveAttachmentsAndBookmarks(iAmdEdt_Document* pDoc)
{
	if (NULL == pDoc || NULL == pDoc->GetPDDoc()) {
		return 0;
	}
	IPDF_Document* pdfDoc = pDoc->GetPDDoc();
	int nRemoved = 0;

	IPDF_AttachmentMgr* pMgr = PDSDK_CreateAttachmentMgr(pdfDoc);
	if (pMgr) {
		int nFiles = pMgr->BuildAttachmentList(1);
		for (int i = nFiles - 1; i >= 0; i--) {
			
			
			if (pMgr->IsDocLevel(i)) {
				if (pMgr->RemoveAttachment(i)) {
					nRemoved++;
				}
			} else {
				pMgr->RemoveAttachment(i);
			}
		}
		pMgr->Release();
	}

	
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pView = pDoc->GetPageView(i);
		if (NULL == pView) continue;
		IPDF_AnnotList* pAnnots = pView->GetAnnotList();
		if (NULL == pAnnots) continue;
		std::vector<IPDF_Annot*> attachAnnots;
		int nAnnots = pAnnots->Count();
		for (int j = 0; j < nAnnots; j++) {
			IPDF_Annot* pAnnot = pAnnots->GetAnnot(j);
			if (pAnnot && pAnnot->GetType() == ANNOT_TYPE_FILLATTACHMENT) {
				attachAnnots.push_back(pAnnot);
			}
		}
		for (size_t k = 0; k < attachAnnots.size(); k++) {
			pAnnots->RemoveAnnot(attachAnnots[k]);
			nRemoved++;
		}
		if (!attachAnnots.empty()) {
			pView->SetModifyFlags(pView->GetModifyFlags() | PAGE_MODIFY_ANNOTS);
			if (pView->GetContainView()) pView->GetContainView()->InvalidateView();
		}
	}

	IPDF_BookmarkTree* pTree = pdfDoc->GetBookmarks();
	if (pTree) {
		while (IPDF_Bookmark* pBookmark = pTree->GetFirstChild(NULL)) {
			pTree->RemoveBookmark(pBookmark);
			nRemoved++;
		}
		pTree->Release();
	}

	if (nRemoved > 0) {
		pDoc->SetChanged(TRUE);
		pDoc->SetModifyModule(MODIFY_MODULE_CATALOG);
	}
	return nRemoved;
}
