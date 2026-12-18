#include "pch.h"
#include "sign_annot_handler.h"

#include "sign_crypto.h"
#include "sign_dialogs.h"

#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../dlgs_prompt.h"
#include "../SkinMgr/SkinMgr.h"
#include "../internalSDK/iAmdEdt_App.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_document.h"

#include <vector>

static void SigPrompt(const CString& text)
{
	CString title;
	CAmdEdt_PromptDlg dlg(title, text, AfxGetMainWnd());
	dlg.DoModal();
}

CSignatureAnnotHandler::CSignatureAnnotHandler(iAmdEdt_App* pApp)
	: m_pApp(pApp)
{
}

int CSignatureAnnotHandler::GetAnnotType()
{
	return ANNOT_TYPE_WIDGET;
}

CStringA CSignatureAnnotHandler::GetName()
{
	return "SignatureWidget";
}

BOOL CSignatureAnnotHandler::CanAnswer(IPDF_Annot* annot)
{
	return annot && annot->IsSignatureWidget();
}

bool CSignatureAnnotHandler::IsReadMode() const
{
	iAmdEdt_Tool* pTool = m_pApp ? m_pApp->GetCurTool() : NULL;
	if (NULL == pTool) return true;
	CStringA name = pTool->GetName();
	return name.CompareNoCase(TNAME_HAND) == 0 || name.CompareNoCase(TNAME_SELECTTEXT) == 0;
}

void CSignatureAnnotHandler::Annot_OnDraw(IPDF_Annot* annot, iAmdEdt_PageView* pPageView, CDC* pDC)
{
	if (NULL == annot || NULL == pPageView || NULL == pDC) return;
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPageView->GetCTM(pCTM);
	IPDF_WindowsDevice* pDevice = PDSDK_CreateWindowsDevice();
	pDevice->Attach(pDC->GetSafeHdc());

	RENDER_OPTION opt;
	ZeroMemory(&opt, sizeof(opt));
	opt.m_BackColor = RGB(255, 255, 255);
	opt.m_ForeColor = RGB(0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	annot->DrawAnnot(pPageView->GetPDPage(), pDevice, pCTM, ANNOT_APPEARANCE_NORMAL, &opt);

	pDevice->Release();
	pCTM->Release();

	
	
	
	if (!annot->IsSignatureWidget() || IsFieldSigned(pPageView, annot))
		return;

	PDSDK_FloatRect rcPdf = annot->GetRect();
	CRect rc;
	pPageView->PDFToView(rcPdf, rc);
	if (rc.IsRectEmpty())
		return;

	
	CSkinMgr* pSkin = CSkinMgr::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	Gdiplus::Color clrLine = pSkin ? pSkin->m_clrAccent : Gdiplus::Color(255, 116, 121, 255);
	Gdiplus::Pen pen(clrLine, 1);
	pen.SetDashStyle(Gdiplus::DashStyleDash);
	g.DrawRectangle(&pen, rc.left, rc.top, rc.Width(), rc.Height());

	
	CRect rcTag(rc.left, rc.top, rc.left + 36, rc.top + 14);
	Gdiplus::Color clrTag = pSkin ? pSkin->m_clrDlgBtnOk : Gdiplus::Color(255, 116, 121, 255);
	Gdiplus::Color clrTagText = pSkin ? pSkin->m_clrDlgBtnOkText : Gdiplus::Color(255, 255, 255, 255);
	CSkinMgr::FilleRect(g, rcTag, clrTag, FALSE);
	Gdiplus::RectF rf((Gdiplus::REAL)rcTag.left, (Gdiplus::REAL)rcTag.top,
		(Gdiplus::REAL)rcTag.Width(), (Gdiplus::REAL)rcTag.Height());
	CSkinMgr::DrawText(g, L"SIGN", rf, TRUE, FALSE, TRUE, clrTagText,
		pSkin ? pSkin->m_csFontMain : CString(L"Segoe UI"), 7.5f, Gdiplus::FontStyleBold);
}

bool CSignatureAnnotHandler::IsFieldSigned(iAmdEdt_PageView* pPageView, IPDF_Annot* annot)
{
	if (NULL == pPageView || NULL == annot) return false;
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (NULL == pDoc || NULL == pDoc->GetPDDoc()) return false;

	CString field = annot->GetFieldName();
	int page = pPageView->GetPageViewIndex();
	std::vector<DigitalSignatureItem> items;
	CollectDocumentSignatures(pDoc->GetPDDoc(), items);
	for (size_t i = 0; i < items.size(); i++) {
		if (items[i].field == std::wstring(field) &&
			(items[i].page < 0 || items[i].page == page)) {
			return true;
		}
	}
	return false;
}

BOOL CSignatureAnnotHandler::IsPointInAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, const CPoint& point)
{
	if (NULL == pPageView || NULL == annot || !IsReadMode()) return FALSE;
	PDSDK_FloatPoint pt;
	pPageView->ViewToPDF(point, pt);
	return annot->IsPointInAnnot(pt.x, pt.y);
}

BOOL CSignatureAnnotHandler::Annot_OnMouseMove(iAmdEdt_PageView*, IPDF_Annot*, UINT, const CPoint&)
{
	if (!IsReadMode()) return FALSE;
	::SetCursor(::LoadCursor(NULL, IDC_HAND));
	return TRUE;
}

BOOL CSignatureAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView*, IPDF_Annot*, UINT, const CPoint&)
{
	if (!IsReadMode()) return FALSE;
	
	return TRUE;
}

BOOL CSignatureAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, UINT, const CPoint&)
{
	if (!IsReadMode()) return FALSE;
	ShowStatus(pPageView, annot);
	return TRUE;
}

BOOL CSignatureAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView, IPDF_Annot* annot, UINT, const CPoint&)
{
	if (!IsReadMode()) return FALSE;
	ShowProps(pPageView, annot);
	return TRUE;
}

void CSignatureAnnotHandler::ShowStatus(iAmdEdt_PageView* pPageView, IPDF_Annot* annot)
{
	if (NULL == pPageView || NULL == annot) return;
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (NULL == pDoc || NULL == pDoc->GetPDDoc()) return;

	CString field = annot->GetFieldName();
	int page = pPageView->GetPageViewIndex();
	std::vector<DigitalSignatureItem> items;
	CollectDocumentSignatures(pDoc->GetPDDoc(), items);

	const DigitalSignatureItem* found = NULL;
	for (size_t i = 0; i < items.size(); i++) {
		if (items[i].field == std::wstring(field) &&
			(items[i].page < 0 || items[i].page == page)) {
			found = &items[i];
			break;
		}
	}
	if (NULL == found) {
		SigPrompt(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SIG_FIELD_UNSIGNED));
		return;
	}

	CDigitalCertStore store;
	store.LoadMyStore(FALSE);
	CSignatureStatusDlg dlg(*found, &store, AfxGetMainWnd());
	dlg.DoModal();
}

void CSignatureAnnotHandler::ShowProps(iAmdEdt_PageView* pPageView, IPDF_Annot* annot)
{
	if (NULL == pPageView || NULL == annot) return;
	iAmdEdt_Document* pDoc = pPageView->GetDocument();
	if (NULL == pDoc || NULL == pDoc->GetPDDoc()) return;

	CString field = annot->GetFieldName();
	int page = pPageView->GetPageViewIndex();
	std::vector<DigitalSignatureItem> items;
	CollectDocumentSignatures(pDoc->GetPDDoc(), items);

	const DigitalSignatureItem* found = NULL;
	for (size_t i = 0; i < items.size(); i++) {
		if (items[i].field == std::wstring(field) &&
			(items[i].page < 0 || items[i].page == page)) {
			found = &items[i];
			break;
		}
	}
	if (NULL == found) {
		SigPrompt(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SIG_FIELD_UNSIGNED));
		return;
	}

	CDigitalCertStore store;
	store.LoadMyStore(FALSE);
	CSignaturePropsDlg dlg(*found, &store, AfxGetMainWnd());
	dlg.DoModal();
}
