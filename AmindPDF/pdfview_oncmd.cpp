#include "pch.h"
#include "pdfview.h"
#include "toolpane/customtoolbar.h"
#include "toolpane/maintoolpane_btns.h"
#include "ChildFrm.h"

#include "pch.h"
#include "framework.h"


#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#endif

#include "AmindPDFDoc.h"
#include "AmindPDFView.h"
#include "MainFrm.h"
#include "Amd_PageViewImpl.h"
#include "Amd_Caret.h"
#include "internalSDK/iAmdEdt_Tool.h"
#include "annots/tool_stamp.h"
#include "annots/tool_media.h"
#include "annots/media_util.h"
#include "annots/dlg_media_insert.h"
#include "annots/dlg_media_progress.h"
#include "annots/annot_undo.h"
#include "PDSDK/include/ipdf_annots.h"
#include "PDSDK/include/ipdf_page.h"
#include "PDSDK/include/ipdf_document.h"
#include "PDSDK/include/ipdf_render.h"
#include "showview.h"
#include "rightpanel.h"

#include "Printer/prt_define.h"
#include "Amd_PrintProvider.h"
#include "internalSDK/iAmdEdt_Handlers.h"

#include "titlebar/mainfrm_titletabbar.h"
#include "Amd_Language.h"
#include "annots/popup_wnd.h"
#include "editcontent/editcontent_undo.h"
#include "editcontent/module_editconten.h"

#include "Amd_Register.h"

#include "online/online.h"
#include "AmdEdt_OCRProgressDlg.h"
#include "SelectLanDlg.h"
#include "SelectFolderDlg.h"
#include "PDF2ImgDlg.h"
#include "PasswordProtectionDlg.h"
#include "PasswordSaveHintDlg.h"
#include "Properties_DocumentPropertiesDlg.h"
#include "sign/sign_place_dlg.h"
#include "floatwnd/SecurityPane.h"

#include "floatwnd/SelTextPane.h"
#include "floatwnd/TranslatePane.h"
#include "Translator.h"
#include "Properties_DocumentPropertiesDlg.h"

#include "toolpane/floattoolbar.h"

#include "annots/annot_undo.h"
#include "dlgWelcome.h"
#include "FindTextDlg.h"
#include "dlg_crossreading.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "TransPromptDlg.h"

#include "dlg_pdfagent.h"

#include "ExternalModule/json/include/json/json.h"
#include "SkinMgr/SkinMgr.h"
#include "widgets/scrollbar.h"
#include "toolpane/maintoolbar.h"
#include "MultipleDlg.h"
#include "BlankPageSettingDlg.h"
#include "widgets/menu.h"


#include "watermarksettinDlg.h"
#include "pagedesign/pd_bg_dlg.h"
#include "pagedesign/hf_dlg.h"
#include "pagedesign/bates_dlg.h"
#include "pagedesign/pagecrop_dlg.h"
#include "sign/sign_place_dlg.h"
#include "PPO_Undo.h"


BOOL CAmdEdt_PDFView::CheckCommentPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bCommentSign) {
		m_pAmdEdtDoc->GetPermissionPwd();
		if (!m_pAmdEdtDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}
BOOL CAmdEdt_PDFView::CheckModifyPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bModify) {
		m_pAmdEdtDoc->GetPermissionPwd();
		if (!m_pAmdEdtDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}
BOOL CAmdEdt_PDFView::CheckPagesPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate) {
		m_pAmdEdtDoc->GetPermissionPwd();
		if (!m_pAmdEdtDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}
BOOL CAmdEdt_PDFView::CheckCopyTextPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bCopyText || !bContentAccess) {
		m_pAmdEdtDoc->GetPermissionPwd();
		if (!m_pAmdEdtDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}

void CAmdEdt_PDFView::ShowToolBarDisplayModeMenu(int x_screen, int y_screen)
{
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_DISPLAY_MODE);
	
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(TRUE);
	m.SetCheckClrs(CSkinMgr::Get()->m_clrShowModeMenuCheck, CSkinMgr::Get()->m_clrShowModeMenuTextSel);

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	CSkinMgr::Get()->GetContextMenuIcons(ls);

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> lsSel;
	CSkinMgr::Get()->LoadReadBarSelIcons();


	UINT arrIDs[5] = { ID_VIEWCONTEXT_SINGLEPAGE,ID_VIEWCONTEXT_SINGLESCROLLING,
	ID_VIEWCONTEXT_TWOPAGE,ID_VIEWCONTEXT_TWOPAGESCROLLING,ID_VIEWCONTEXT_COVERPAGE };
	UINT arrBmps[5] = { ICON_MAINTOOLS_READ_SINGLEPAGE,ICON_MAINTOOLS_READ_CONTINUE,
	ICON_MAINTOOLS_READ_TWOPAGE,ICON_MAINTOOLS_READ_TWOPAGECONTINUE,ICON_MAINTOOLS_READ_COVERPAGE };
	for (int i = 0; i < 5; i++) {
		IPDF_DIBitmap* p = (arrBmps[i] > 0) ? ls[arrBmps[i] - 1] : NULL;
		m.SetItemIcon(arrIDs[i], p, TRUE);
		IPDF_DIBitmap* pSel = CSkinMgr::Get()->GetReadBarSelIcon(i + 1);
		m.SetItemIconSel(arrIDs[i], pSel, FALSE);
	}


	
	if (m_pViewer) {
		int mode = 0; int facing_count = 0;
		m_pViewer->GetShowMode(&mode, &facing_count);
		if (PDF_SHOWMODE_SINGLE == mode) {
			m.SetItemCheck(ID_VIEWCONTEXT_SINGLEPAGE, TRUE);
		}
		else if (PDF_SHOWMODE_CONTINUOUS == mode) {
			m.SetItemCheck(ID_VIEWCONTEXT_SINGLESCROLLING, TRUE);
		}
		else if (PDF_SHOWMODE_SINGLE_FACING == mode) {
			m.SetItemCheck(ID_VIEWCONTEXT_TWOPAGE, TRUE);
		}
		else if (PDF_SHOWMODE_CONTINUOUS_FACING == mode && !m_pViewer->IsCoverPage()) {
			m.SetItemCheck(ID_VIEWCONTEXT_TWOPAGESCROLLING, TRUE);
		}
		else if (m_pViewer->IsCoverPage()) {
			m.SetItemCheck(ID_VIEWCONTEXT_COVERPAGE, TRUE);
		}

	}
	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		SetCoverPage(FALSE);
		int iMBtnIcon = -1;
		switch (uCmd)
		{
		case ID_VIEWCONTEXT_SINGLEPAGE:
		{
			ChangeShowMode(PDF_SHOWMODE_SINGLE, 1);
			iMBtnIcon = ICON_MAINTOOLS_READ_SINGLEPAGE;
			break;
		}
		case ID_VIEWCONTEXT_SINGLESCROLLING:
		{
			ChangeShowMode(PDF_SHOWMODE_CONTINUOUS, 1);
			iMBtnIcon = ICON_MAINTOOLS_READ_CONTINUE;
			break;
		}
		case ID_VIEWCONTEXT_TWOPAGE:
		{
			ChangeShowMode(PDF_SHOWMODE_SINGLE_FACING, 2);
			iMBtnIcon = ICON_MAINTOOLS_READ_TWOPAGE;
			break;
		}
		case ID_VIEWCONTEXT_TWOPAGESCROLLING:
		{

			ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
			iMBtnIcon = ICON_MAINTOOLS_READ_TWOPAGECONTINUE;
			break;
		}
		case ID_VIEWCONTEXT_COVERPAGE:
		{
			SetCoverPage(TRUE);
			ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
			iMBtnIcon = ICON_MAINTOOLS_READ_COVERPAGE;
			break;
		}

		default:
			break;
		}
		if (iMBtnIcon > 0 && m_pMainToolBar) {
			m_pMainToolBar->SetBtnBmp(ID_MBTN_VIEW_SHOWMODE,
				CSkinMgr::Get()->GetReadBarIcon(iMBtnIcon));
		}
	}
	m_pMainToolBar->UpdateBtn(ID_MBTN_VIEW_SHOWMODE, FALSE, FALSE);

}
void CAmdEdt_PDFView::ShowToolBarMenu_WM(int x_screen, int y_screen)
{
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_PD_WM);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(TRUE);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	CSkinMgr::Get()->GetWartermarkMenuIcons(ls);
	UINT arrIDs[3] = { ID_WM_ADD,ID_WM_REMOVE,ID_WM_UPDATE };
	UINT arrBmps[3] = { ICON_WM_MENU_ADD,ICON_WM_MENU_REMOVE,ICON_WM_MENU_UPDATE };
	for (int i = 0; i < 3; i++) {
		IPDF_DIBitmap* p = (arrBmps[i] > 0) ? ls[arrBmps[i] - 1] : NULL;
		m.SetItemIcon(arrIDs[i], p, TRUE);
	}
	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_WM_ADD:
		{
			OnAddWatermark();
			break;
		}
		case ID_WM_REMOVE:
		{
			OnRemoveWatermark();
			break;
		}
		case ID_WM_UPDATE:
		{
			OnUpdateWatermark();
			break;
		}
		default:
			break;
		}

	}
	m_pMainToolBar->UpdateBtn(ID_MBTN_EDIT_WATERMARK, FALSE, FALSE);
}
void CAmdEdt_PDFView::ShowToolBareMenu_BG(int x_screen, int y_screen)
{
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_PD_BG);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(TRUE);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	CSkinMgr::Get()->GetBackgroundMenuIcons(ls);
	UINT arrIDs[3] = { ID_BG_ADD,ID_BG_REMOVE,ID_BG_UPDATE };
	UINT arrBmps[3] = { ICON_BG_MENU_ADD,ICON_BG_MENU_REMOVE,ICON_BG_MENU_UPDATE };
	for (int i = 0; i < 3; i++) {
		IPDF_DIBitmap* p = (arrBmps[i] > 0) ? ls[arrBmps[i] - 1] : NULL;
		m.SetItemIcon(arrIDs[i], p, TRUE);
	}
	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_BG_ADD:
		{
			OnAddBackground();
			break;
		}
		case ID_BG_REMOVE:
		{
			OnRemoveBackground();
			break;
		}
		case ID_BG_UPDATE:
		{
			OnUpdateBackground();
			break;
		}
		default:
			break;
		}

	}
	m_pMainToolBar->UpdateBtn(ID_MBTN_PAGES_BACKGROUND, FALSE, FALSE);
}
void CAmdEdt_PDFView::ShowToolBarMenu_HF(int x_screen, int y_screen)
{
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_PD_HF);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(TRUE);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	CSkinMgr::Get()->GetHFMenuIcons(ls);
	UINT arrIDs[3] = { ID_HF_ADD,ID_HF_REMOVE,ID_HF_UPDATE };
	UINT arrBmps[3] = { ICON_HF_MENU_ADD,ICON_HF_MENU_REMOVE,ICON_HF_MENU_UPDATE };
	for (int i = 0; i < 3; i++) {
		IPDF_DIBitmap* p = (arrBmps[i] > 0) ? ls[arrBmps[i] - 1] : NULL;
		m.SetItemIcon(arrIDs[i], p, TRUE);
	}
	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_HF_ADD:
		{
			OnAddHeaderFooter();
			break;
		}
		case ID_HF_REMOVE:
		{
			OnRemoveHeaderFooter();
			break;
		}
		case ID_HF_UPDATE:
		{
			OnUpdateHeaderFooter();
			break;
		}
		default:
			break;
		}

	}
	m_pMainToolBar->UpdateBtn(ID_MBTN_EDIT_HEADERFOOTER, FALSE, FALSE);
}
void CAmdEdt_PDFView::ShowToolBarMenu_BatesN(int x_screen, int y_screen)
{
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_PD_BATES);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(TRUE);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	CSkinMgr::Get()->GetBatesNMenuIcons(ls);
	UINT arrIDs[3] = { ID_BATES_ADD,ID_BATES_REMOVE,ID_BATES_UPDATE };
	UINT arrBmps[3] = { ICON_BATES_MENU_ADD,ICON_BATES_MENU_REMOVE,ICON_BATES_MENU_UPDATE };
	for (int i = 0; i < 3; i++) {
		IPDF_DIBitmap* p = (arrBmps[i] > 0) ? ls[arrBmps[i] - 1] : NULL;
		m.SetItemIcon(arrIDs[i], p, TRUE);
	}
	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_BATES_ADD:
		{
			OnAddBates();
			break;
		}
		case ID_BATES_REMOVE:
		{
			OnRemoveBates();
			break;
		}
		case ID_BATES_UPDATE:
		{
			OnUpdateBates();
			break;
		}
		default:
			break;
		}

	}
	m_pMainToolBar->UpdateBtn(ID_MBTN_PAGES_BATSECODE, FALSE, FALSE);
}

void CAmdEdt_PDFView::ShowToolBarMenu_CreatePDF(int x_screen, int y_screen) {
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_CREATPDF);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);

	









	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case IDR_MENU_CREATPDF_BLANK:
		{
			OnCreateBlankDoc();
			break;
		}
		case IDR_MENU_CREATPDF_FROMFILE:
		{
			OnCreateFromFile();
			break;
		}
		
		default:
			break;
		}

	}
	m_pMainToolBar->UpdateBtn(ID_HOMEPAGE_CREATEPDF, FALSE, FALSE);
}

void CAmdEdt_PDFView::ShowToolBarMenu_ToImages(int x_screen, int y_screen) {
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_PDF2IMAGS);
	m.SetMinWidth(200);
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(FALSE);
	









	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_TOIMAGES_TOJPEG:
		{
			OnPDF2Jpeg();
			break;
		}
		case ID_TOIMAGES_TOPNG:
		{
			OnPDF2Png();
			break;
		}
		case ID_TOIMAGES_TOBITMAP:
		{
			OnPDF2Bmp();
			break;
		}
		case ID_TOIMAGES_TOTIFF:
		{
			OnPDF2Tiff();
			break;
		}
		case ID_TOIMAGES_TOGIF:
		{
			OnPDF2Gif();
			break;
		}
		default:
			break;
		}

	}
	m_pMainToolBar->UpdateBtn(ID_MBTN_CONVERT_IMAGE, FALSE, FALSE);
}
void CAmdEdt_PDFView::ShowToolBarMenu_AI(int x_screen, int y_screen)
{
	CPoint pt = CPoint(x_screen, y_screen);
	CAmdEdt_Menu m(this, IDR_MENU_READ_AI);
	
	
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(TRUE);

	
	UINT arrIDs[4] = { ID_READAI_AISUMMERIZE,ID_READAI_TALKPDF,ID_READAI_DOCMINDMAP,ID_READAI_AIPDFASSISTANT};
	UINT arrBmps[4] = { ICON_AI_MENU_SUMMARIZE,ICON_AI_MENU_TALKPDF,ICON_AI_MENU_DOCMINDMAP,ICON_AI_MENU_AI_AGENT};
	int nItems = sizeof(arrBmps) / sizeof(UINT);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	int w = CSkinMgr::Get()->GetMenuItemIconWidth();
	CSkinMgr::Get()->LoadPDFPagesWithFixedSize(ls, IDR_PDF_AI_MENU_ICONS, -1, -1, w, w);
	if (ls.GetSize() < nItems) {
		return;
	}
	for (int i = 0; i < nItems; i++) {
		m.SetItemIcon(arrIDs[i], ls[arrBmps[i]], TRUE);
	}


	
	

	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);

	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_READAI_AISUMMERIZE:
		{
			DoAiJob(AI_ACTION_SUMMARIZE);
			break;
		}
		case ID_READAI_TALKPDF:
		{
			DoAiJob(AI_ACTION_TALKPDF);
			break;
		}
		case ID_READAI_DOCMINDMAP:
		{
			DoAiJob(AI_ACTION_DOCMINDMAP);
			break;
		}
		case ID_READAI_AIPDFASSISTANT:
		{
			DoAiJob(AI_ACTION_AGENT);
			break;
		}
		default:
			break;
		}
	}
	
	m_pMainToolBar->UpdateBtn(ID_MBTN_VIEW_AI_ASSISTANT, FALSE, FALSE);
}























struct _AnnotDrawItem {
	UINT   uCmdID;
	UINT   uLabelStrID;   
	UINT   uIcon;         
	UINT   uSelIcon;      
	LPCSTR pszToolName;   
};



static const _AnnotDrawItem g_arrAnnotDraw[] = {
	{ ID_MBTN_ANNOT_PENCIL,   IDS_MBTN_ANNOT_PENCIL,       ICON_MAINTOOLS_ANNOT_PENCIL,   ICON_MAINTOOLS_ANNOT_PENCIL_SEL,   TNAME_INK       },
	{ ID_MBTN_ANNOT_RUBBER,   IDS_MBTN_ANNOT_RUBBER,       ICON_MAINTOOLS_ANNOT_EREASER,  0,                                 TNAME_ERASER    },
	{ ID_MBTN_ANNOT_LINE,     IDS_MBTN_ANNOT_LINE_TIP,     ICON_MAINTOOLS_ANNOT_LINE,     ICON_MAINTOOLS_ANNOT_LINE_SEL,     TNAME_LINE      },
	{ ID_MBTN_ANNOT_RECT,     IDS_MBTN_ANNOT_RECT_TIP,     ICON_MAINTOOLS_ANNOT_RECT,     ICON_MAINTOOLS_ANNOT_RECT_SEL,     TNAME_RECTANGLE },
	{ ID_MBTN_ANNOT_ECLLIPSE, IDS_MBTN_ANNOT_ECLLIPSE_TIP, ICON_MAINTOOLS_ANNOT_OVAL,     ICON_MAINTOOLS_ANNOT_OVAL_SEL,     TNAME_ELLIPSE   },
	{ ID_MBTN_ANNOT_POLYLINE, IDS_MBTN_ANNOT_POLYLINE_TIP, ICON_MAINTOOLS_ANNOT_POLYLINE, ICON_MAINTOOLS_ANNOT_POLYLINE_SEL, TNAME_POLYLINE  },
	{ ID_MBTN_ANNOT_POLYGON,  IDS_MBTN_ANNOT_POLYGON_TIP,  ICON_MAINTOOLS_ANNOT_POLYGON,  ICON_MAINTOOLS_ANNOT_POLYGON_SEL,  TNAME_POLYGON   },
};


static const _AnnotDrawItem g_arrFreeText[] = {
	{ ID_MBTN_ANNOT_TYPEWRITER, IDS_MBTN_ANNOT_TYPEWRITER_TIP, ICON_MAINTOOLS_ANNOT_TYPEWRITER, ICON_MAINTOOLS_ANNOT_TYPEWRITER_SEL, TNAME_TYPEWRITER },
	{ ID_MBTN_ANNOT_TEXTBOX,    IDS_MBTN_ANNOT_TEXTBOX,        ICON_MAINTOOLS_ANNOT_TEXTBOX,    ICON_MAINTOOLS_ANNOT_TEXTBOX_SEL,    TNAME_TEXTBOX    },
	{ ID_MBTN_ANNOT_CALLOUT,    IDS_MBTN_ANNOT_CALLOUT_TIP,    ICON_MAINTOOLS_ANNOT_CALLOUT,    ICON_MAINTOOLS_ANNOT_CALLOUT_SEL,    TNAME_CALLOUT    },
};


static const _AnnotDrawItem g_arrMeasure[] = {
	{ ID_MBTN_ANNOT_DISTANCE,  IDS_MBTN_ANNOT_DISTANCE_TIP,  ICON_MAINTOOLS_ANNOT_DISTANCE,  ICON_MAINTOOLS_ANNOT_DISTANCE_SEL,  TNAME_DISTANCE  },
	{ ID_MBTN_ANNOT_PERIMETER, IDS_MBTN_ANNOT_PERIMETER_TIP, ICON_MAINTOOLS_ANNOT_PERIMETER, ICON_MAINTOOLS_ANNOT_PERIMETER_SEL, TNAME_PERIMETER },
	{ ID_MBTN_ANNOT_AREA,      IDS_MBTN_ANNOT_AREA_TIP,      ICON_MAINTOOLS_ANNOT_AREA,      ICON_MAINTOOLS_ANNOT_AREA_SEL,      TNAME_AREA      },
};


static const _AnnotDrawItem g_arrMedia[] = {
	{ ID_MBTN_ANNOT_SOUND, IDS_MBTN_ANNOT_SOUND_TIP, ICON_MAINTOOLS_ANNOT_SOUND, ICON_MAINTOOLS_ANNOT_SOUND_SEL, TNAME_SOUND },
	{ ID_MBTN_ANNOT_MOVIE, IDS_MBTN_ANNOT_MOVIE_TIP, ICON_MAINTOOLS_ANNOT_MOVIE, ICON_MAINTOOLS_ANNOT_MOVIE_SEL, TNAME_MOVIE },
};










CAmdEdt_MainToolBtn* AmdMakeAnnotSubButton(UINT uCmd, CMainToolbar* pToolbar)
{
	if (pToolbar == NULL) {
		return NULL;
	}

	struct _SubTable {
		const _AnnotDrawItem* pArr;
		int n;
	};
	static const _SubTable kTables[] = {
		{ g_arrAnnotDraw, _countof(g_arrAnnotDraw) },
		{ g_arrFreeText,  _countof(g_arrFreeText)  },
		{ g_arrMeasure,   _countof(g_arrMeasure)   },
		{ g_arrMedia,     _countof(g_arrMedia)     },
	};

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	if (pSkinMgr == NULL) {
		return NULL;
	}
	pSkinMgr->LoadCommentBarIcons();

	for (int t = 0; t < _countof(kTables); ++t) {
		for (int i = 0; i < kTables[t].n; ++i) {
			const _AnnotDrawItem& e = kTables[t].pArr[i];
			if (e.uCmdID != uCmd) {
				continue;
			}
			CAmdEdt_MainToolBtn* pBtn = new CAmdEdt_MainToolBtn;
			pBtn->SetBmps(pSkinMgr->GetCommentBarIcon(e.uIcon),
			              NULL,
			              (e.uSelIcon > 0) ? pSkinMgr->GetCommentBarSelIcon(e.uSelIcon) : NULL);
			pBtn->SetBmpWidth(pSkinMgr->GetMainToolIconWidth(),
			                  pSkinMgr->GetMainToolIconWidth());
			pBtn->UseBkg(TRUE, TRUE);
			





			pBtn->SetHoveringBg(pSkinMgr->m_clrMainToolbarBtnHovering);
			pBtn->SetSelBgClr(pSkinMgr->m_clrMainToolbarBtnChecked);
			pBtn->SetTextClr(pSkinMgr->m_clrMainToolbarBtnText);
			pBtn->SetTextHoverClr(pSkinMgr->m_clrMainToolbarBtnTextHovering);
			pBtn->SetTextSelClr(pSkinMgr->m_clrMainToolbarBtnTextChecked);
			CString csTip;
			if (e.uLabelStrID > 0) {
				csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", e.uLabelStrID);
			}
			pBtn->CreateButton(_T(""), csTip, CRect(0, 0, 0, 0), pToolbar,
			                   pToolbar->GetParent(), _T(""), e.uCmdID);
			pBtn->ShowTitle(FALSE);
			return pBtn;
		}
	}
	return NULL;
}








BOOL AmdAnnotSubMenuInfo(UINT uCmd, CString& csLabel, int* pnIcon)
{
	csLabel.Empty();
	if (pnIcon != NULL) *pnIcon = 0;

	struct _SubTable {
		const _AnnotDrawItem* pArr;
		int n;
	};
	static const _SubTable kTables[] = {
		{ g_arrAnnotDraw, _countof(g_arrAnnotDraw) },
		{ g_arrFreeText,  _countof(g_arrFreeText)  },
		{ g_arrMeasure,   _countof(g_arrMeasure)   },
		{ g_arrMedia,     _countof(g_arrMedia)     },
	};
	for (int t = 0; t < _countof(kTables); ++t) {
		for (int i = 0; i < kTables[t].n; ++i) {
			const _AnnotDrawItem& e = kTables[t].pArr[i];
			if (e.uCmdID != uCmd) {
				continue;
			}
			if (e.uLabelStrID > 0) {
				csLabel = CAmdEdt_LanguageMgr::LoadString("AmindPDF", e.uLabelStrID);
			}
			if (pnIcon != NULL) *pnIcon = (int)e.uIcon;
			return !csLabel.IsEmpty();
		}
	}
	return FALSE;
}


static int _GroupIndexOfCurTool(const _AnnotDrawItem* pArr, int n)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (NULL == pTool || NULL == pArr) {
		return -1;
	}
	CStringA csName = pTool->GetName();
	for (int i = 0; i < n; i++) {
		if (0 == csName.Compare(pArr[i].pszToolName)) {
			return i;
		}
	}
	return -1;
}

static int _GroupIndexOfCmd(const _AnnotDrawItem* pArr, int n, UINT uCmdID)
{
	for (int i = 0; i < n && pArr; i++) {
		if (uCmdID == pArr[i].uCmdID) {
			return i;
		}
	}
	return -1;
}



UINT CAmdEdt_PDFView::ShowGroupMenuImpl(int x_screen, int y_screen,
                                        const void* pArrRaw, int nItems,
                                        UINT uGroupCmdID, BOOL bAllDisabled)
{
	if (NULL == m_pMainToolBar || NULL == pArrRaw || nItems <= 0) {
		return 0;
	}
	const _AnnotDrawItem* pArr = (const _AnnotDrawItem*)pArrRaw;
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	
	CAmdEdt_Menu m(this, 0);
	m.SetItemHeight(pSkinMgr->m_nMenuItemHeight);
	m.SetMinWidth(pSkinMgr->m_nContextMenuMinWidth / 2);

	const int iCur = _GroupIndexOfCurTool(pArr, nItems);
	for (int i = 0; i < nItems; i++) {
		
		m.AppendMenuItem(CAmdEdt_LanguageMgr::LoadString("AmindPDF", pArr[i].uLabelStrID),
		                 pArr[i].uCmdID);
		if (pArr[i].uIcon) {
			m.SetItemIcon(pArr[i].uCmdID, pSkinMgr->GetCommentBarIcon(pArr[i].uIcon), FALSE);
		}
		if (bAllDisabled) {
			m.EnableMenuItem(pArr[i].uCmdID, MF_GRAYED);
		}
		if (i == iCur) {
			m.SetItemCheck(pArr[i].uCmdID, TRUE);
		}
	}

	UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
	                             x_screen, y_screen, this);
	BOOL bPicked = FALSE;
	if (!bAllDisabled && uCmd > 0 && _GroupIndexOfCmd(pArr, nItems, uCmd) >= 0) {
		
		SendMessage(WM_COMMAND, uCmd);
		bPicked = TRUE;
	}

	m_pMainToolBar->UpdateBtn(uGroupCmdID, FALSE, FALSE);
	return bPicked ? uCmd : 0;
}























static UINT g_uAnnotDrawLastCmd = ID_MBTN_ANNOT_LINE;
static UINT g_uFreeTextLastCmd = ID_MBTN_ANNOT_TYPEWRITER;
static UINT g_uMeasureLastCmd  = ID_MBTN_ANNOT_DISTANCE;

static UINT _GroupCmdToActivate(const _AnnotDrawItem* pArr, int n, UINT uLastCmd)
{
	if (NULL == pArr || n <= 0) {
		return 0;
	}
	
	int i = _GroupIndexOfCurTool(pArr, n);
	if (i >= 0) {
		return pArr[i].uCmdID;
	}
	
	if (_GroupIndexOfCmd(pArr, n, uLastCmd) >= 0) {
		return uLastCmd;
	}
	return pArr[0].uCmdID;
}

void CAmdEdt_PDFView::OnMBtnAnnotDrawIcon()
{
	
	UINT uCmd = _GroupCmdToActivate(g_arrAnnotDraw, _countof(g_arrAnnotDraw),
	                                g_uAnnotDrawLastCmd);
	if (uCmd) {
		SendMessage(WM_COMMAND, uCmd);
	}
}
void CAmdEdt_PDFView::OnMBtnFreeTextIcon()
{
	UINT uCmd = _GroupCmdToActivate(g_arrFreeText, _countof(g_arrFreeText),
	                                g_uFreeTextLastCmd);
	if (uCmd) {
		SendMessage(WM_COMMAND, uCmd);
	}
}
void CAmdEdt_PDFView::OnMBtnMeasureIcon()
{
	UINT uCmd = _GroupCmdToActivate(g_arrMeasure, _countof(g_arrMeasure),
	                                g_uMeasureLastCmd);
	if (uCmd) {
		SendMessage(WM_COMMAND, uCmd);
	}
}

void CAmdEdt_PDFView::ShowToolBarMenu_AnnotDraw(int x_screen, int y_screen)
{
	UINT uCmd = ShowGroupMenuImpl(x_screen, y_screen, g_arrAnnotDraw, _countof(g_arrAnnotDraw),
	                  ID_MBTN_ANNOT_DRAW, FALSE);
	
	if (uCmd > 0) {
		g_uAnnotDrawLastCmd = uCmd;
	}
}
void CAmdEdt_PDFView::ShowToolBarMenu_FreeText(int x_screen, int y_screen)
{
	UINT uCmd = ShowGroupMenuImpl(x_screen, y_screen, g_arrFreeText, _countof(g_arrFreeText),
	                  ID_MBTN_ANNOT_FREETEXT_GRP, FALSE);
	
	if (uCmd > 0) {
		g_uFreeTextLastCmd = uCmd;
	}
}
void CAmdEdt_PDFView::ShowToolBarMenu_Measure(int x_screen, int y_screen)
{
	UINT uCmd = ShowGroupMenuImpl(x_screen, y_screen, g_arrMeasure, _countof(g_arrMeasure),
	                  ID_MBTN_ANNOT_MEASURE_GRP, FALSE);
	if (uCmd > 0) {
		g_uMeasureLastCmd = uCmd;
	}
}







static IPDF_DIBitmap* _RenderStampPreview(const CString& csText, const char* pszIcon,
                                          int nShape, int nFilled, unsigned int clr)
{
	const float fH = 56.f;                 
	CString csDyn = CAmdEdt_StampAnnotTool::MakeDynamicLine();
	const float fW = CAmdEdt_StampAnnotTool::GetStampWidthForText(csText, pszIcon, &csDyn);

	
	
	const int nPxW = 200;
	
	const int nPadY = 7;
	const int nAlignPad = 24;              
	int nPxH = (int)((float)nPxW * fH / fW + 0.5f);
	if (nPxH < 26) nPxH = 26;

	IPDF_Document* pDoc = PDSDK_NewDocument();
	if (NULL == pDoc) {
		return NULL;
	}
	
	if (0 == pDoc->NewBlankDoc(fW, fH, 1)) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}
	IPDF_Page* pPage = pDoc->GetPage(0);
	if (NULL == pPage) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}
	pPage->ParseContent();

	IPDF_AnnotList* pList = pPage->LoadAnnotList();
	IPDF_Annot* pAnnot = pList ? pList->AddAnnot(ANNOT_TYPE_STAMP) : NULL;
	if (NULL == pAnnot) {
		pPage->Release();
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}

	PDSDK_FloatRect rcAnnot;
	rcAnnot.left = 0.f;
	rcAnnot.bottom = 0.f;
	rcAnnot.right = fW;
	rcAnnot.top = fH;
	pAnnot->SetRect(&rcAnnot);

	CT2A textUtf8(csText, CP_UTF8);
	
	CT2A dynamicUtf8(csDyn, CP_UTF8);
	pAnnot->SetStampContent_UTF8(textUtf8, pszIcon, nShape, nFilled, clr, dynamicUtf8);

	
	
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, nPxW + nAlignPad, nPxH + nPadY * 2);
	if (NULL == pBmp) {
		pPage->Release();
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}
	
	pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, nAlignPad, nPadY, nPxW, nPxH, 0);
	pAnnot->DrawAnnot(pPage, pBmp, pCTM, ANNOT_APPEARANCE_NORMAL);
	pCTM->Release();

	pPage->Release();
	PDSDK_ReleaseDocument(pDoc);
	return pBmp;
}



void CAmdEdt_PDFView::ShowToolBarMenu_Stamp(int x_screen, int y_screen)
{
	if (NULL == m_pMainToolBar) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CAmdEdt_Menu m(this, 0);
	m.SetItemHeight(pSkinMgr->m_nMenuItemHeight);
	m.SetMinWidth(pSkinMgr->m_nContextMenuMinWidth / 2);

	const int nPresets = CAmdEdt_StampAnnotTool::GetPresetCount();
	
	
	
	int nMaxItemH = 0;   
	for (int i = 0; i < nPresets; i++) {
		UINT uStrID = 0;
		const char* pszIcon = NULL;
		int nShape = 0, nFilled = 0;
		unsigned int clr = 0;
		CAmdEdt_StampAnnotTool::GetPresetInfo(i, uStrID, pszIcon, nShape, nFilled, clr);
		
		CString csText;
		csText.LoadString(uStrID);

		m.AppendMenuItem(CString(L" "), (UINT)(i + 1));
		IPDF_DIBitmap* pPreview = _RenderStampPreview(csText, pszIcon, nShape, nFilled, clr);
		if (pPreview) {
			if (pPreview->GetHeight() > nMaxItemH) {
				nMaxItemH = pPreview->GetHeight();
			}
			m.SetItemIcon((UINT)(i + 1), pPreview, TRUE);	
		}
	}
	
	if (nMaxItemH > 0) {
		m.SetMaxVisibleHeight(nMaxItemH * 4 + 12);
	}

	UINT uSel = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
	                             x_screen, y_screen, this);
	if (uSel > 0 && (int)uSel <= nPresets) {
		int nPreset = (int)uSel - 1;
		CAmdEdt_StampAnnotTool* pStampTool =
			(CAmdEdt_StampAnnotTool*)theApp.GetTool(TNAME_STAMP);
		if (pStampTool) {
			pStampTool->SetPreset(nPreset);
			
			UINT uStrID = 0;
			const char* pszIcon = NULL;
			int nShape = 0, nFilled = 0;
			unsigned int clr = 0;
			CAmdEdt_StampAnnotTool::GetPresetInfo(nPreset, uStrID, pszIcon, nShape, nFilled, clr);
			CString csPresetText;
			csPresetText.LoadString(uStrID);
			pStampTool->SetPreviewBitmap(_RenderStampPreview(csPresetText, pszIcon, nShape, nFilled, clr));
		}
		theApp.SetCurTool(TNAME_STAMP, FALSE);
	}

	m_pMainToolBar->UpdateBtn(ID_MBTN_ANNOT_STAMP, FALSE, FALSE);
}

void CAmdEdt_PDFView::EnsureStampPreview()
{
	CAmdEdt_StampAnnotTool* pStampTool =
		(CAmdEdt_StampAnnotTool*)theApp.GetTool(TNAME_STAMP);
	if (NULL == pStampTool || pStampTool->HasPreview()) {
		return;
	}
	
	
	const int nPreset = pStampTool->GetPreset();
	UINT uStrID = 0;
	const char* pszIcon = NULL;
	int nShape = 0, nFilled = 0;
	unsigned int clr = 0;
	CAmdEdt_StampAnnotTool::GetPresetInfo(nPreset, uStrID, pszIcon, nShape, nFilled, clr);
	CString csText;
	csText.LoadString(uStrID);
	pStampTool->SetPreviewBitmap(
		_RenderStampPreview(csText, pszIcon, nShape, nFilled, clr));
}

void CAmdEdt_PDFView::ShowToolBarMenu_Media(int x_screen, int y_screen)
{
	
	ShowGroupMenuImpl(x_screen, y_screen, g_arrMedia, _countof(g_arrMedia),
	                  ID_MBTN_ANNOT_MEDIA_GRP, FALSE);
}






void CAmdEdt_PDFView::OnInsertMovieAnnot()
{
	InsertMediaAnnot(FALSE);
}

void CAmdEdt_PDFView::OnInsertSoundAnnot()
{
	InsertMediaAnnot(TRUE);
}

BOOL CAmdEdt_PDFView::InsertMediaAnnot(BOOL bAudio)
{
#ifdef _DEBUG
	{
		wchar_t szTmp[MAX_PATH] = {0};
		GetTempPathW(MAX_PATH, szTmp);
		wcscat_s(szTmp, L"arkomedia_player.log");
		FILE* fp = _wfopen(szTmp, L"a");
		if (NULL != fp) {
			fprintf(fp, "InsertMediaAnnot audio=%d\n", bAudio ? 1 : 0);
			fclose(fp);
		}
	}
#endif
	iAmdEdt_Document* pDoc = m_pAmdEdtDoc;
	if (NULL == pDoc) {
		return FALSE;
	}
	iAmdEdt_PageView* pPageView = pDoc->GetCurPageView();
	if (NULL == pPageView) {
		return FALSE;
	}

	const wchar_t* pszFilter =
		L"Media files (*.mp4;*.mov;*.m4v;*.m4a;*.mp3)|*.mp4;*.mov;*.m4v;*.m4a;*.mp3||";
	CFileDialog dlg(TRUE, NULL, NULL,
	                OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR,
	                pszFilter, this);
	if (dlg.DoModal() != IDOK) {
		return FALSE;
	}
	CString csPath = dlg.GetPathName();

	
	{
		WIN32_FILE_ATTRIBUTE_DATA fad;
		if (::GetFileAttributesExW(csPath, GetFileExInfoStandard, &fad)) {
			const LONGLONG nSize = ((LONGLONG)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
			const LONGLONG k50MB = 50LL * 1024 * 1024;
			const LONGLONG k200MB = 200LL * 1024 * 1024;
			const LONGLONG k1GB = 1024LL * 1024 * 1024;
			if (nSize > k1GB) {
				AfxMessageBox(L"This media file exceeds 1 GB and cannot be embedded. "
				              L"Please compress or trim it first.",
				              MB_OK | MB_ICONWARNING);
				return FALSE;
			}
			if (nSize > k200MB) {
				if (AfxMessageBox(L"This media file exceeds 200 MB. The PDF will be much larger "
				                  L"and saving will take longer.\n\nInsert anyway?",
				                  MB_YESNO | MB_ICONWARNING) != IDYES) {
					return FALSE;
				}
			}
			else if (nSize > k50MB) {
				AfxMessageBox(L"This media file exceeds 50 MB; the PDF will grow noticeably.",
				              MB_OK | MB_ICONINFORMATION);
			}
		}
	}

	
	CAmdMediaInfo info;
	IPDF_DIBitmap* pPoster = NULL;
	if (!AmdMediaProbeAndPoster(csPath, TRUE, 1280, info, &pPoster)) {
		AfxMessageBox(L"Cannot read this media file (use H.264 MP4 or AAC audio).",
		              MB_OK | MB_ICONWARNING);
		return FALSE;
	}
	
	BOOL bIsAudio = info.bAudio ? TRUE : FALSE;

	
	BOOL bTranscode = FALSE;
	if (!CAmdMediaInsertDlg::Ask(this, csPath, info, bIsAudio, &bTranscode)) {
		if (pPoster) {
			pPoster->Release();
		}
		return FALSE;
	}

	
	if (bTranscode) {
		CString csTranscoded;
		CString csTcErr;
		if (!CAmdMediaProgressDlg::RunTranscode(this, csPath, csTranscoded, &csTcErr)) {
			
			if (csTcErr.IsEmpty()) {
				if (pPoster) {
					pPoster->Release();
				}
				return FALSE;
			}
			
			CString csMsg;
			csMsg.Format(L"Transcoding failed: %s\n\nInsert the original video anyway? "
			             L"(This app may not be able to play it.)", (LPCWSTR)csTcErr);
			if (AfxMessageBox(csMsg, MB_YESNO | MB_ICONWARNING) != IDYES) {
				if (pPoster) {
					pPoster->Release();
				}
				return FALSE;
			}
			
			bTranscode = FALSE;
		}
		else {
			if (pPoster) {
				pPoster->Release();
				pPoster = NULL;
			}
			csPath = csTranscoded;
		CAmdMediaInfo info2;
		if (!AmdMediaProbeAndPoster(csPath, TRUE, 1280, info2, &pPoster)) {
			AfxMessageBox(L"The transcoded video could not be read.", MB_OK | MB_ICONWARNING);
			AmdMediaDeleteTempFile(csPath);
			return FALSE;
		}
		info = info2;
		bIsAudio = info.bAudio ? TRUE : FALSE;
#ifdef _DEBUG
		{
			wchar_t szTmp[MAX_PATH] = {0};
			GetTempPathW(MAX_PATH, szTmp);
			wcscat_s(szTmp, L"arkomedia_player.log");
			FILE* fp = _wfopen(szTmp, L"a");
			if (NULL != fp) {
				fprintf(fp, "reprobe ok=%d poster=%p w=%d h=%d\n",
				        (int)info.bOk, (void*)pPoster, info.nWidth, info.nHeight);
				fclose(fp);
			}
		}
#endif
		}
	}

	const char* pszToolName = bIsAudio ? TNAME_SOUND : TNAME_MOVIE;

	
	CAmdEdt_MediaAnnotTool* pTool =
		(CAmdEdt_MediaAnnotTool*)theApp.GetTool(pszToolName);
	if (NULL == pTool) {
		if (pPoster) {
			pPoster->Release();
		}
		return FALSE;
	}
	
	if (!pTool->SetPending(csPath, info, pPoster, bTranscode)) {
		return FALSE;
	}
	theApp.SetCurTool(pszToolName, FALSE);
	return TRUE;
}

static void _SyncAnnotGroupBtnBmp(CMainToolbar* pBar, UINT uBtnID,
                                  const _AnnotDrawItem* pArr, int n,
                                  UINT uDefIcon, UINT uDefSelIcon,
                                  UINT& uLastCmd);

void CAmdEdt_PDFView::SyncAnnotDrawBtnBmp()
{
	_SyncAnnotGroupBtnBmp(m_pMainToolBar, ID_MBTN_ANNOT_DRAW,
	                      g_arrAnnotDraw, _countof(g_arrAnnotDraw),
	                      ICON_MAINTOOLS_ANNOT_LINE, ICON_MAINTOOLS_ANNOT_LINE_SEL,
	                      g_uAnnotDrawLastCmd);
}
void CAmdEdt_PDFView::OnUpdateAnnotDrawTool(CCmdUI* pCmdUI)
{
	








	int iCur = _GroupIndexOfCurTool(g_arrAnnotDraw, _countof(g_arrAnnotDraw));
	if (pCmdUI) {
		pCmdUI->SetCheck(iCur >= 0);
	}
	SyncAnnotDrawBtnBmp();
}










static void _SyncAnnotGroupBtnBmp(CMainToolbar* pBar, UINT uBtnID,
                                  const _AnnotDrawItem* pArr, int n,
                                  UINT uDefIcon, UINT uDefSelIcon,
                                  UINT& uLastCmd)
{
	if (NULL == pBar || NULL == pArr || n <= 0) {
		return;
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	int i = _GroupIndexOfCurTool(pArr, n);
	if (i >= 0) {
		uLastCmd = pArr[i].uCmdID;	
	}
	else {
		i = _GroupIndexOfCmd(pArr, n, uLastCmd);	
	}
	IPDF_DIBitmap* pNormal = NULL;
	IPDF_DIBitmap* pSel = NULL;
	if (i >= 0) {
		pNormal = pSkinMgr->GetCommentBarIcon(pArr[i].uIcon);
		pSel = pSkinMgr->GetCommentBarSelIcon(pArr[i].uSelIcon);
	}
	else {
		pNormal = pSkinMgr->GetCommentBarIcon(uDefIcon);
		pSel = pSkinMgr->GetCommentBarSelIcon(uDefSelIcon);
	}
	pBar->SetBtnBmps(uBtnID, pNormal, pSel);
}

void CAmdEdt_PDFView::OnUpdateFreeTextGroup(CCmdUI* pCmdUI)
{
	int iCur = _GroupIndexOfCurTool(g_arrFreeText, _countof(g_arrFreeText));
	if (pCmdUI) {
		pCmdUI->SetCheck(iCur >= 0);
	}
	_SyncAnnotGroupBtnBmp(m_pMainToolBar, ID_MBTN_ANNOT_FREETEXT_GRP,
	                      g_arrFreeText, _countof(g_arrFreeText),
	                      ICON_MAINTOOLS_ANNOT_FREETEXT, ICON_MAINTOOLS_ANNOT_FREETEXT_SEL,
	                      g_uFreeTextLastCmd);
}

void CAmdEdt_PDFView::OnUpdateMeasureGroup(CCmdUI* pCmdUI)
{
	int iCur = _GroupIndexOfCurTool(g_arrMeasure, _countof(g_arrMeasure));
	if (pCmdUI) {
		pCmdUI->SetCheck(iCur >= 0);
	}
	_SyncAnnotGroupBtnBmp(m_pMainToolBar, ID_MBTN_ANNOT_MEASURE_GRP,
	                      g_arrMeasure, _countof(g_arrMeasure),
	                      ICON_MAINTOOLS_ANNOT_MEASURE, ICON_MAINTOOLS_ANNOT_MEASURE_SEL,
	                      g_uMeasureLastCmd);
}

void CAmdEdt_PDFView::OnAddWatermark()
{
	
	if (!CheckModifyPermission()) {
		return;
	}
	if (!m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}
	CwatermarksettinDlg dlg(m_pDesigner, FALSE);
	if (IDOK == dlg.DoModal()) {
		
		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			CWnd* pMF = AfxGetMainWnd();
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_WM);
			CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
			uiProgress.SetText(csTip);
			int nPages = pPDDoc->GetPageCount();
			uiProgress.SetRange(0, nPages, 1);
			uiProgress.GoModal();

			int start_page = -1;
			int end_page = -1;
			int bOddPagesOnly = 0;
			int bEvenPagesOnly = 0;
			m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK,
				&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
			int iStart = 0;
			int iEnd = 0;
			int step = 1;
			if (-1 == start_page || -1 == end_page) {
				iStart = 0;
				iEnd = nPages - 1;
			}
			else {
				iStart = start_page;
				iEnd = end_page;
			}
			if (bOddPagesOnly && !bEvenPagesOnly) {
				iStart = 0;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 != 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 != 0) {
						iEnd--;
					}
				}
			}
			if (bEvenPagesOnly && !bOddPagesOnly) {
				iStart = 1;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 == 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 == 0) {
						iEnd--;
					}
				}
			}

			CUIntArray arrPages;
			
			for (int i = iStart; i <= iEnd; i = i + step) {
				CString cs = csTip;
				CString csNum;
				csNum.Format(L"(%d / %d)", i + 1, iEnd + 1);
				cs += csNum;
				uiProgress.SetText(cs);
				uiProgress.SetPos(i);
				uiProgress.PeekAndPump();
				if (uiProgress.Cancelled()) {
					break;
				}
				arrPages.Add(i);
				IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
				if (pPage) {
					if (!pPage->IsParsed()) {
						pPage->ParseContent();
					}
					if (dlg.IsUpdateWM()) {
						m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_WATERMARK);
					}
					m_pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_WATERMARK);
					pPage->GenerateContent();


				}

			}

			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		this->SetPDFContentChanged();
		this->Invalidate();
	}


}


void CAmdEdt_PDFView::OnUpdateWatermark()
{
	if (!CheckModifyPermission()) {
		return;
	}
	if (!m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}

	CwatermarksettinDlg dlg(m_pDesigner, TRUE);
	if (IDOK == dlg.DoModal()) {
		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			CWnd* pMF = AfxGetMainWnd();
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_WM);
			CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
			uiProgress.SetText(csTip);
			int nPages = pPDDoc->GetPageCount();
			uiProgress.SetRange(0, nPages, 1);
			uiProgress.GoModal();

			int start_page = -1;
			int end_page = -1;
			int bOddPagesOnly = 0;
			int bEvenPagesOnly = 0;
			m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_WATERMARK,
				&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
			int iStart = 0;
			int iEnd = 0;
			int step = 1;
			if (-1 == start_page || -1 == end_page) {
				iStart = 0;
				iEnd = nPages - 1;
			}
			else {
				iStart = start_page;
				iEnd = end_page;
			}
			if (bOddPagesOnly && !bEvenPagesOnly) {
				iStart = 0;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 != 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 != 0) {
						iEnd--;
					}
				}
			}
			if (bEvenPagesOnly && !bOddPagesOnly) {
				iStart = 1;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 == 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 == 0) {
						iEnd--;
					}
				}
			}


			CUIntArray arrPages;
			
			for (int i = iStart; i <= iEnd; i = i + step) {
				uiProgress.SetPos(i);
				uiProgress.PeekAndPump();
				if (uiProgress.Cancelled()) {
					break;
				}
				arrPages.Add(i);
				IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
				if (pPage) {
					if (!pPage->IsParsed()) {
						pPage->ParseContent();
					}
					if (dlg.IsUpdateWM()) {
						m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_WATERMARK);
					}
					m_pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_WATERMARK);


					pPage->GenerateContent();

				}

			}

			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		this->SetPDFContentChanged();
		this->Invalidate();
	}


}
void CAmdEdt_PDFView::OnRemoveWatermark()
{
	if (!CheckModifyPermission()) {
		return;
	}
	if (!m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}
	IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pPDDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();


		
		CUIntArray arrPages;
		BOOL bRemoved = FALSE;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			CString csCurPage;
			csCurPage.Format(L"    (%d/%d)", i + 1, nPages);
			uiProgress.SetText(csTip + csCurPage);

			arrPages.Add(i);
			IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}

				if (m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_WATERMARK)) {
					pPage->GenerateContent();
					bRemoved = TRUE;
				}

			}

		}

		if (bRemoved) {
			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
			this->SetPDFContentChanged();
			this->Invalidate();
		}

	}
}

void CAmdEdt_PDFView::OnAddBackground()
{
	if (!CheckModifyPermission()) {
		return;
	}
	
	int iPage = this->GetCurPageView();

	if (NULL == m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}
	CBackgroundDlg dlg(m_pDesigner, iPage, FALSE);
	if (IDOK == dlg.DoModal()) {

		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			CWnd* pMF = AfxGetMainWnd();
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
			CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
			uiProgress.SetText(csTip);
			int nPages = pPDDoc->GetPageCount();
			uiProgress.SetRange(0, nPages, 1);
			uiProgress.GoModal();

			int start_page = -1;
			int end_page = -1;
			int bOddPagesOnly = 0;
			int bEvenPagesOnly = 0;
			m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND,
				&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
			int iStart = 0;
			int iEnd = 0;
			int step = 1;
			if (-1 == start_page || -1 == end_page) {
				iStart = 0;
				iEnd = nPages - 1;
			}
			else {
				iStart = start_page;
				iEnd = end_page;
			}
			if (bOddPagesOnly && !bEvenPagesOnly) {
				iStart = 0;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 != 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 != 0) {
						iEnd--;
					}
				}
			}
			if (bEvenPagesOnly && !bOddPagesOnly) {
				iStart = 1;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 == 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 == 0) {
						iEnd--;
					}
				}
			}
			CUIntArray arrPages;
			
			for (int i = iStart; i <= iEnd; i = i + step) {
				uiProgress.SetPos(i);
				uiProgress.PeekAndPump();
				if (uiProgress.Cancelled()) {
					break;
				}
				arrPages.Add(i);
				IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
				if (pPage) {
					if (!pPage->IsParsed()) {
						pPage->ParseContent();
					}
					if (dlg.IsUpdate()) {
						m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_BACKGROUND);
					}
					m_pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_BACKGROUND);
					pPage->GenerateContent();
				}

			}
			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		this->SetPDFContentChanged();
		this->Invalidate();
	}

}

void CAmdEdt_PDFView::OnUpdateBackground()
{
	if (!CheckModifyPermission()) {
		return;
	}
	
	int iPage = this->GetCurPageView();
	if (NULL == m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}

	CBackgroundDlg dlg(m_pDesigner, iPage, TRUE);
	if (IDOK == dlg.DoModal()) {

		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			CWnd* pMF = AfxGetMainWnd();
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_BACKGROUND);
			CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
			uiProgress.SetText(csTip);
			int nPages = pPDDoc->GetPageCount();
			uiProgress.SetRange(0, nPages, 1);
			uiProgress.GoModal();

			int start_page = -1;
			int end_page = -1;
			int bOddPagesOnly = 0;
			int bEvenPagesOnly = 0;
			m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_BACKGROUND,
				&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
			int iStart = 0;
			int iEnd = 0;
			int step = 1;
			if (-1 == start_page || -1 == end_page) {
				iStart = 0;
				iEnd = nPages - 1;
			}
			else {
				iStart = start_page;
				iEnd = end_page;
			}
			if (bOddPagesOnly && !bEvenPagesOnly) {
				iStart = 0;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 != 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 != 0) {
						iEnd--;
					}
				}
			}
			if (bEvenPagesOnly && !bOddPagesOnly) {
				iStart = 1;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 == 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 == 0) {
						iEnd--;
					}
				}
			}

			CUIntArray arrPages;
			
			for (int i = iStart; i <= iEnd; i = i + step) {
				uiProgress.SetPos(i);
				uiProgress.PeekAndPump();
				if (uiProgress.Cancelled()) {
					break;
				}
				arrPages.Add(i);
				IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
				if (pPage) {
					if (!pPage->IsParsed()) {
						pPage->ParseContent();
					}
					if (dlg.IsUpdate()) {
						m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_BACKGROUND);
					}
					m_pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_BACKGROUND);
					pPage->GenerateContent();
				}

			}

			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);
			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		this->SetPDFContentChanged();
		this->Invalidate();
	}
}
void CAmdEdt_PDFView::OnRemoveBackground()
{
	if (!CheckModifyPermission()) {
		return;
	}
	
	if (NULL == m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}
	IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pPDDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();

		
		BOOL bRemoved = FALSE;
		CUIntArray arrPages;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			arrPages.Add(i);
			IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}
				if (m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_BACKGROUND)) {
					pPage->GenerateContent();
					bRemoved = TRUE;
				}

			}

		}

		theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

		if (bRemoved) {
			m_pAmdEdtDoc->SetChanged(TRUE);
			this->SetPDFContentChanged();
			this->Invalidate();
		}
	}
}

void CAmdEdt_PDFView::OnAddHeaderFooter()
{
	if (!CheckModifyPermission()) {
		return;
	}
	
	int iPage = this->GetCurPageView();
	if (!m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}

	CHeaderFooterDlg dlg(m_pDesigner, iPage, FALSE);
	if (IDOK == dlg.DoModal()) {

		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			CWnd* pMF = AfxGetMainWnd();
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_HF);
			CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
			uiProgress.SetText(csTip);
			int nPages = pPDDoc->GetPageCount();
			uiProgress.SetRange(0, nPages, 1);
			uiProgress.GoModal();

			int start_page = -1;
			int end_page = -1;
			int bOddPagesOnly = 0;
			int bEvenPagesOnly = 0;
			m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
				&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
			int iStart = 0;
			int iEnd = 0;
			int step = 1;
			if (-1 == start_page || -1 == end_page) {
				iStart = 0;
				iEnd = nPages - 1;
			}
			else {
				iStart = start_page;
				iEnd = end_page;
			}
			if (bOddPagesOnly && !bEvenPagesOnly) {
				iStart = 0;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 != 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 != 0) {
						iEnd--;
					}
				}
			}
			if (bEvenPagesOnly && !bOddPagesOnly) {
				iStart = 1;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 == 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 == 0) {
						iEnd--;
					}
				}
			}

			CUIntArray arrPages;
			
			for (int i = iStart; i <= iEnd; i = i + step) {
				uiProgress.SetPos(i);
				uiProgress.PeekAndPump();
				if (uiProgress.Cancelled()) {
					break;
				}
				arrPages.Add(i);
				IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
				if (pPage) {
					if (!pPage->IsParsed()) {
						pPage->ParseContent();
					}
					if (dlg.IsUpdate()) {
						m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
					}
					m_pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
					pPage->GenerateContent();
				}

			}

			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		this->SetPDFContentChanged();
		this->Invalidate();
	}

}

void CAmdEdt_PDFView::OnUpdateHeaderFooter()
{
	if (!CheckModifyPermission()) {
		return;
	}
	
	int iPage = this->GetCurPageView();

	if (!m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}

	CHeaderFooterDlg dlg(m_pDesigner, iPage, TRUE);
	if (IDOK == dlg.DoModal()) {

		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			CWnd* pMF = AfxGetMainWnd();
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_HF);
			CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
			uiProgress.SetText(csTip);
			int nPages = pPDDoc->GetPageCount();
			uiProgress.SetRange(0, nPages, 1);
			uiProgress.GoModal();

			int start_page = -1;
			int end_page = -1;
			int bOddPagesOnly = 0;
			int bEvenPagesOnly = 0;
			m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_HEADERANDFOOTER,
				&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
			int iStart = 0;
			int iEnd = 0;
			int step = 1;
			if (-1 == start_page || -1 == end_page) {
				iStart = 0;
				iEnd = nPages - 1;
			}
			else {
				iStart = start_page;
				iEnd = end_page;
			}
			if (bOddPagesOnly && !bEvenPagesOnly) {
				iStart = 0;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 != 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 != 0) {
						iEnd--;
					}
				}
			}
			if (bEvenPagesOnly && !bOddPagesOnly) {
				iStart = 1;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 == 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 == 0) {
						iEnd--;
					}
				}
			}
			CUIntArray arrPages;
			
			for (int i = iStart; i <= iEnd; i = i + step) {
				uiProgress.SetPos(i);
				uiProgress.PeekAndPump();
				if (uiProgress.Cancelled()) {
					break;
				}
				arrPages.Add(i);
				IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
				if (pPage) {
					if (!pPage->IsParsed()) {
						pPage->ParseContent();
					}
					if (dlg.IsUpdate()) {
						m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
					}
					m_pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER);
					pPage->GenerateContent();
				}

			}

			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		this->SetPDFContentChanged();
		this->Invalidate();
	}
	
}
void CAmdEdt_PDFView::OnRemoveHeaderFooter()
{
	if (!CheckModifyPermission()) {
		return;
	}
	if (m_pDesigner == NULL) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}

	IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pPDDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();

		CUIntArray arrPages;
		
		BOOL bRemoved = FALSE;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			arrPages.Add(i);
			IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}
				if (m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_HEADERANDFOOTER)) {
					pPage->GenerateContent();
					bRemoved = TRUE;
				}
			}
		}

		if (bRemoved) {
			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
			this->SetPDFContentChanged();
			this->Invalidate();
		}
	}

}
void CAmdEdt_PDFView::OnAddBates()
{
	if (!CheckModifyPermission()) {
		return;
	}
	
	int iPage = this->GetCurPageView();
	if (!m_pDesigner) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}

	CBatesDlg dlg(m_pDesigner, iPage);
	if (IDOK == dlg.DoModal()) {

		IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
		if (pPDDoc) {
			CWnd* pMF = AfxGetMainWnd();
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDING_HF);
			CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
			uiProgress.SetText(csTip);
			int nPages = pPDDoc->GetPageCount();
			uiProgress.SetRange(0, nPages, 1);
			uiProgress.GoModal();

			int start_page = -1;
			int end_page = -1;
			int bOddPagesOnly = 0;
			int bEvenPagesOnly = 0;
			m_pDesigner->GetPageRange(PAGEART_ELEMENT_TYPE_BATES,
				&start_page, &end_page, &bOddPagesOnly, &bEvenPagesOnly);
			int iStart = 0;
			int iEnd = 0;
			int step = 1;
			if (-1 == start_page || -1 == end_page) {
				iStart = 0;
				iEnd = nPages - 1;
			}
			else {
				iStart = start_page;
				iEnd = end_page;
			}
			if (bOddPagesOnly && !bEvenPagesOnly) {
				iStart = 0;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 != 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 != 0) {
						iEnd--;
					}
				}
			}
			if (bEvenPagesOnly && !bOddPagesOnly) {
				iStart = 1;
				step = 2;
				if (start_page >= 0) {
					iStart = start_page;
					if (start_page % 2 == 0) {
						iStart++;
					}
				}
				if (end_page >= 0) {
					iEnd = end_page;
					if (end_page % 2 == 0) {
						iEnd--;
					}
				}
			}
			CUIntArray arrPages;
			
			for (int i = iStart; i <= iEnd; i = i + step) {
				uiProgress.SetPos(i);
				uiProgress.PeekAndPump();
				if (uiProgress.Cancelled()) {
					break;
				}
				arrPages.Add(i);
				IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
				if (pPage) {
					if (!pPage->IsParsed()) {
						pPage->ParseContent();
					}
					
					m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_BATES);
					
					m_pDesigner->DoInsert(pPage, i, PAGEART_ELEMENT_TYPE_BATES);
					pPage->GenerateContent();


				}

			}

			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		this->SetPDFContentChanged();
		this->Invalidate();
	}

}
void CAmdEdt_PDFView::OnUpdateBates()
{
	OnAddBates();
}
void CAmdEdt_PDFView::OnRemoveBates()
{
	if (!CheckModifyPermission()) {
		return;
	}
	
	if (m_pDesigner == NULL) {
		m_pDesigner = m_pAmdEdtDoc->GetPDDoc()->GetPageDesigner();
	}

	IPDF_Document* pPDDoc = m_pAmdEdtDoc->GetPDDoc();
	if (pPDDoc) {
		CWnd* pMF = AfxGetMainWnd();
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_REMOVING);
		CAmdEdt_ProgressPanel uiProgress(pMF, csTip);
		uiProgress.SetText(csTip);
		int nPages = pPDDoc->GetPageCount();
		uiProgress.SetRange(0, nPages, 1);
		uiProgress.GoModal();

		CUIntArray arrPages;
		
		BOOL bRemoved = FALSE;
		for (int i = 0; i < nPages; i++) {
			uiProgress.SetPos(i);
			uiProgress.PeekAndPump();
			if (uiProgress.Cancelled()) {
				break;
			}
			arrPages.Add(i);
			IPDF_Page* pPage = this->GetPageView(i)->GetPDPage();
			if (pPage) {
				if (!pPage->IsParsed()) {
					pPage->ParseContent();
				}
				if (m_pDesigner->DoRemove(pPage, PAGEART_ELEMENT_TYPE_BATES)) {
					pPage->GenerateContent();
					bRemoved = TRUE;
				}
			}
		}

		if (bRemoved) {
			theApp.OnPageContentChanged(m_pAmdEdtDoc, arrPages);

			m_pAmdEdtDoc->SetChanged(TRUE);
			this->SetPDFContentChanged();
			this->Invalidate();
		}
	}
}
void CAmdEdt_PDFView::OnCropPages()
{
	if (!CheckPagesPermission()) {
		return;
	}
	
	CCropPageDlg dlg(m_pAmdEdtDoc->GetPDDoc(), m_pAmdEdtDoc->GetCurPageView()->GetPDPage());
	dlg.SetPageIndex(this->GetCurPageView());
	int nDlgRet = dlg.DoModal();
	if (IDOK == nDlgRet) {

		
		if (dlg.m_bDidSplit) {
			
			if (dlg.m_nSplitFirstPage >= 0 && dlg.m_nSplitFirstPage < this->GetPageViewCount()) {
				this->GotoPage(dlg.m_nSplitFirstPage);
			}
			this->SetPDFContentChanged();
			this->Invalidate();
			return;
		}

		IPDF_PageOrganizer* pPPO = m_pAmdEdtDoc->GetPDDoc()->GetPageOrganizer();
		if (NULL == pPPO) {
			return;
		}

		int nPages = dlg.m_arrPages.GetSize();
		CAmdEdt_AnnotUndo_CropPages* pUndoItem = NULL;
		if (nPages > 0) {
			
			pUndoItem = new CAmdEdt_AnnotUndo_CropPages(m_pAmdEdtDoc, dlg.m_arrPages);
			pUndoItem->ClonePageDicts();
			m_pAmdEdtDoc->GetUndo()->AddItem(pUndoItem);
		}
		for (int i = 0; i < nPages; i++) {
			const int iPage = dlg.m_arrPages[i];
			if (iPage < 0 || iPage >= this->GetPageViewCount()) {
				continue;
			}
			CAmdEdt_PageViewImpl* pPageView = this->GetPageView(iPage);
			if (NULL == pPageView) {
				continue;
			}
			IPDF_Page* pPage = pPageView->GetPDPage();
			if (NULL == pPage) {
				continue;
			}

			PDSDK_FloatRect rcMedia;
			pPage->GetMediaBox(&rcMedia);
			PDSDK_FloatRect rcCrop = rcMedia;
			rcCrop.left = rcMedia.left + dlg.m_Left;
			rcCrop.right = rcMedia.right - dlg.m_Right;
			rcCrop.top = rcMedia.top - dlg.m_Top;
			rcCrop.bottom = rcMedia.bottom + dlg.m_Bottom;

			theApp.OnBeforeResizePage(m_pAmdEdtDoc, iPage, &rcMedia, &rcCrop);
			pPPO->ResetCropBox(iPage, &rcCrop);

			DWORD dwFlag = pPageView->GetModifyFlags();
			pPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGES);
			m_pAmdEdtDoc->SetChanged(TRUE);
		}
		if (nPages > 0) {
			
			if (pUndoItem) {
				pUndoItem->ClonePageDicts_Croped();
			}
			theApp.OnAfterResizePage(m_pAmdEdtDoc, 0, NULL, NULL);
		}
		pPPO->Release();

	}
}


