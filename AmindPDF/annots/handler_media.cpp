#include "pch.h"
#include "handler_media.h"

#include "media_util.h"
#include "media_player_wnd.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../PDSDK/include/ipdf_annots.h"

#ifdef _DEBUG
#include <cstdarg>
static void _MediaPlayLog(const char* pszFmt, ...)
{
	wchar_t szTmp[MAX_PATH] = {0};
	GetTempPathW(MAX_PATH, szTmp);
	wcscat_s(szTmp, L"arkomedia_player.log");
	FILE* fp = _wfopen(szTmp, L"a");
	if (NULL == fp) {
		return;
	}
	va_list args;
	va_start(args, pszFmt);
	vfprintf(fp, pszFmt, args);
	va_end(args);
	fclose(fp);
}
#else
#define _MediaPlayLog(...)	((void)0)
#endif

#define MEDIA_NOT_RICHMEDIA	L"This is not a rich-media annotation."
#define MEDIA_READ_FAILED	L"Failed to read the embedded media from the PDF."
#define MEDIA_OPEN_FAILED	L"Could not open the media player."

CAmdEdt_MediaAnnotHandler::CAmdEdt_MediaAnnotHandler(iAmdEdt_App* pApp)
	: CAmdEdt_RectAnnotHandler(pApp)
{
}

CAmdEdt_MediaAnnotHandler::~CAmdEdt_MediaAnnotHandler()
{
}

int CAmdEdt_MediaAnnotHandler::GetAnnotType()
{
	return ANNOT_TYPE_RICHMEDIA;
}

CStringA CAmdEdt_MediaAnnotHandler::GetName()
{
	return "Annot_Media";
}

BOOL CAmdEdt_MediaAnnotHandler::CanAnswer(IPDF_Annot* pAnnot)
{
	return (NULL != pAnnot && ANNOT_TYPE_RICHMEDIA == pAnnot->GetType()) ? TRUE : FALSE;
}

BOOL CAmdEdt_MediaAnnotHandler::Annot_OnLButtonDown(iAmdEdt_PageView* pPageView,
                                                    IPDF_Annot* pAnnot,
                                                    UINT nFlags, const CPoint& point)
{
	iAmdEdt_Tool* pCurTool = m_pApp ? m_pApp->GetCurTool() : NULL;
	if (NULL != pCurTool && 0 == CStringA(pCurTool->GetName()).CompareNoCase(TNAME_ERASER)) {
		return CAmdEdt_RectAnnotHandler::Annot_OnLButtonDown(pPageView, pAnnot, nFlags, point);
	}

	
	int nMovingType = ANNOT_MOVINGTYPE_NONE;
	BOOL bOnHandle = GetMovingType(pPageView, pAnnot, point, nMovingType)
		&& ANNOT_MOVINGTYPE_MOVING != nMovingType;

	BOOL bRet = CAmdEdt_RectAnnotHandler::Annot_OnLButtonDown(pPageView, pAnnot, nFlags, point);
	if (!bOnHandle) {
		PlayAnnot(pPageView, pAnnot);
	}
	return bRet;
}

BOOL CAmdEdt_MediaAnnotHandler::Annot_OnLButtonUp(iAmdEdt_PageView* pPageView,
                                                  IPDF_Annot* pAnnot,
                                                  UINT , const CPoint& )
{
	
	m_bLBtnDown = FALSE;
	m_ptLBtnDown = CPoint(0, 0);
	CleareCurMovingAnnot();
	return TRUE;
}

BOOL CAmdEdt_MediaAnnotHandler::Annot_OnLButtonDblClk(iAmdEdt_PageView* pPageView,
                                                      IPDF_Annot* pAnnot,
                                                      UINT , const CPoint& )
{
	PlayAnnot(pPageView, pAnnot);
	return TRUE;
}

void CAmdEdt_MediaAnnotHandler::OnAnnotRemoved(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	CAmdMediaPlayerWnd::NotifyAnnotRemoved(pPageView, pAnnot);
}

void CAmdEdt_MediaAnnotHandler::PlayAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	if (NULL == pPageView || NULL == pAnnot) {
		return;
	}
	_MediaPlayLog("PlayAnnot type=%d\n", (int)pAnnot->GetType());
	if (ANNOT_TYPE_RICHMEDIA != pAnnot->GetType()) {
		return;
	}

	
	CAmdMediaPlayerWnd* pActive = CAmdMediaPlayerWnd::GetActive();
	if (NULL != pActive && pActive->IsFor(pPageView, pAnnot)) {
		pActive->ShowWindow(SW_SHOW);
		pActive->SetForegroundWindow();
		return;
	}

	ANNNOT_HANDLER hAnnot = pAnnot->GetAnnotHandler();
	int bAudio = 0;
	char szExt[16] = {0};
	if (!PDSDK_GetRichMediaInfo(hAnnot, &bAudio, szExt, sizeof(szExt))) {
		_MediaPlayLog("info failed\n");
		AfxMessageBox(MEDIA_NOT_RICHMEDIA, MB_OK | MB_ICONWARNING);
		return;
	}
	_MediaPlayLog("info ok audio=%d ext=%s\n", bAudio, szExt);

	CString csPath;
	if (!AmdMediaExtractToTemp(hAnnot, szExt, bAudio ? TRUE : FALSE, csPath)) {
		_MediaPlayLog("extract failed\n");
		AfxMessageBox(MEDIA_READ_FAILED, MB_OK | MB_ICONWARNING);
		return;
	}
	_MediaPlayLog("extract ok\n");

	CString csTitle;
	const wchar_t* pszContents = pAnnot->GetContents();
	if (NULL != pszContents) {
		csTitle = pszContents;
	}

	if (!CAmdMediaPlayerWnd::OpenForAnnot(pPageView, pAnnot, csPath,
	                                      bAudio ? TRUE : FALSE, csTitle)) {
		AmdMediaDeleteTempFile(csPath);
		AfxMessageBox(MEDIA_OPEN_FAILED, MB_OK | MB_ICONWARNING);
	}
}
