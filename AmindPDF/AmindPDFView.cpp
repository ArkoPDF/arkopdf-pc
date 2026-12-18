



#include "pch.h"
#include "framework.h"


#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#endif

#include "showview.h"
#include "ChildFrm.h"

#include "AmindPDFDoc.h"
#include "AmindPDFView.h"
#include "redact/redact_menu.h"
#include "MainFrm.h"
#include "Amd_PageViewImpl.h"
#include "Amd_Caret.h"
#include "internalSDK/iAmdEdt_Tool.h"
#include "toolpane/floatbars.h"   

#include "floatwnd/EditFastToolPane.h"
#include "Printer/prt_define.h"
#include "Amd_PrintProvider.h"

#include "showview.h"
#include "pdfview.h"
#include "navviews/pagethumbview.h"
#include "online/online.h"
#include "ocr_local/OcrDlg.h"
#include "ocr_local/DoubleLayerDlg.h"
#include "ExternalModule/json/include/json/json.h"

#include "Amd_Language.h"
#include "optimizer/opt_dlg.h"
#include "optimizer/opt_engine.h"
#include "AmdEdt_OCRProgressDlg.h"
#include "SelectLanDlg.h"
#include "SelectFolderDlg.h"
#include "PDF2ImgDlg.h"
#include "PasswordProtectionDlg.h"
#include "PasswordSaveHintDlg.h"
#include "AboutDlg.h"

#include "titlebar/mainfrm_titletabbar.h"
#include "watermarksettinDlg.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "Properties_DocumentPropertiesDlg.h"


#include "Output_CreatePDFOutPutDlg.h"
#include "Utilities.h"
#include "online/online.h"
#include "pagedesign/pagecrop_dlg.h"
#include "PPO_Undo.h"

#include "dlgs_prompt.h"




#include "BlankPageSettingDlg.h"

#include "Amd_Register.h"
#include "TransPromptDlg.h"
#include "floatwnd/SecurityPane.h"
#include "resource.h"
#include "MultipleDlg.h"
#include "dlgWelcome.h"
#include "compare/compare_ui.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif




IMPLEMENT_DYNCREATE(CAmindPDFView, CView)

BEGIN_MESSAGE_MAP(CAmindPDFView, CView)
	ON_WM_CONTEXTMENU()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	
	ON_WM_SIZE()
	
	ON_COMMAND(ID_MBTN_EDIT_EDITTEXT, &CAmindPDFView::OnMBtnEditPara)
	ON_COMMAND(ID_MBTN_EDIT_ADDTEXT, &CAmindPDFView::OnMBtnAddText)
	ON_COMMAND(ID_MBTN_EDIT_ADDIMG, &CAmindPDFView::OnMBtnAddImg)
	ON_COMMAND(ID_MBTN_EDIT_LINK, &CAmindPDFView::OnMBtnInsertRectLink)
	ON_COMMAND(ID_MBTN_ANNOT_PENCIL, &CAmindPDFView::OnTool_PencilAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_RUBBER, &CAmindPDFView::OnTool_EraserAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_NOTE, &CAmindPDFView::OnTool_StickNoteAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_LINE, &CAmindPDFView::OnTool_LineAnnot)

	ON_COMMAND(ID_MBTN_ANNOT_RECT, &CAmindPDFView::OnTool_RectAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_ECLLIPSE, &CAmindPDFView::OnTool_EllipseAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_POLYLINE, &CAmindPDFView::OnTool_PolylineAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_POLYGON, &CAmindPDFView::OnTool_PolygonAnnot)

	ON_COMMAND(ID_MBTN_ANNOT_HILIGHT, &CAmindPDFView::OnTool_HilightAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_UNDERLINE, &CAmindPDFView::OnTool_UnderlineAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_SQUIGGLY, &CAmindPDFView::OnTool_SquigglyAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_STRIKEOUT, &CAmindPDFView::OnTool_StrikeoutAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_CARET, &CAmindPDFView::OnTool_CaretAnnot)

	
	ON_UPDATE_COMMAND_UI_RANGE(ID_MBTN_FILE_FILE,ID_MBTN_HELP_HELP,&OnUpdateMainTools)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MBTN_BASIC_HAND, ID_MBTN_BASIC_SELECTTEXT, &OnUpdateMainTools)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MBTN_SIGN_PLACESIGN, ID_MBTN_SIGN_SIGNCERT, &OnUpdateMainTools)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MBTN_ANNOT_NOTE, ID_MBTN_ANNOT_STAMP, &OnUpdateMainTools)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MBTN_ANNOT_LINE, ID_MBTN_ANNOT_CLOUDY, &OnUpdateMainTools)
	ON_UPDATE_COMMAND_UI(ID_MBTN_PAGES_BLANKPAGE, &CAmindPDFView::OnUpdateMainTools)
	ON_UPDATE_COMMAND_UI(ID_BASICE_TRANSLATEMODE, &OnUpdateMainTools)

	ON_COMMAND(ID_MBTN_BASIC_SELECTTEXT, &OnSelectTextTool)
	ON_COMMAND(ID_MBTN_BASIC_HAND, &OnHandTool)
	ON_COMMAND(ID_BASICE_TRANSLATEMODE, &OnTranslateMode)
	ON_COMMAND(ID_EDIT_COPY, &CAmindPDFView::OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CAmindPDFView::OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_CUT, &CAmindPDFView::OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CAmindPDFView::OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_FIND, &CAmindPDFView::OnEditFind)
	ON_COMMAND(ID_EDIT_PASTE, &CAmindPDFView::OnEditPaste)
	ON_COMMAND(ID_EDIT_REDO, &CAmindPDFView::OnEditRedo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, &CAmindPDFView::OnUpdateEditRedo)
	ON_COMMAND(ID_EDIT_REPLACE, &CAmindPDFView::OnEditReplace)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REPLACE, &CAmindPDFView::OnUpdateEditReplace)
	ON_COMMAND(ID_EDIT_SELECT_ALL, &CAmindPDFView::OnEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, &CAmindPDFView::OnUpdateEditSelectAll)
	ON_COMMAND(ID_EDIT_UNDO, &CAmindPDFView::OnEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, &CAmindPDFView::OnUpdateEditUndo)
	ON_COMMAND(ID_FILE_CLOSE, &CAmindPDFView::OnFileClose)
	ON_COMMAND(ID_FILE_EMAIL, &CAmindPDFView::OnFileEmail)
	ON_COMMAND(ID_FILE_PRINT, &CAmindPDFView::OnFilePrint)
	ON_COMMAND(ID_FILE_SAVE, &CAmindPDFView::OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, &CAmindPDFView::OnUpdateFileSave)
	ON_COMMAND(ID_FILE_SAVE_AS, &CAmindPDFView::OnFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CAmindPDFView::OnUpdateFilePrint)
	ON_COMMAND(ID_SELECTTEXT_ADDBOOKMAEK, &CAmindPDFView::OnSelecttextAddbookmaek)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_ADDBOOKMAEK, &CAmindPDFView::OnUpdateSelecttextAddbookmaek)
	ON_COMMAND(ID_SELECTTEXT_CARET, &CAmindPDFView::OnSelecttextCaret)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_CARET, &CAmindPDFView::OnUpdateSelecttextCaret)
	ON_COMMAND(ID_SELECTTEXT_HILIGHT, &CAmindPDFView::OnSelecttextHilight)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_HILIGHT, &CAmindPDFView::OnUpdateSelecttextHilight)
	ON_COMMAND(ID_SELECTTEXT_NOTE, &CAmindPDFView::OnSelecttextNote)
	ON_COMMAND(ID_SELECTTEXT_SQUIGGLY, &CAmindPDFView::OnSelecttextSquiggly)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_SQUIGGLY, &CAmindPDFView::OnUpdateSelecttextSquiggly)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_NOTE, &CAmindPDFView::OnUpdateSelecttextNote)
	ON_COMMAND(ID_SELECTTEXT_STRIKEOUT, &CAmindPDFView::OnSelecttextStrikeout)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_STRIKEOUT, &CAmindPDFView::OnUpdateSelecttextStrikeout)
	ON_COMMAND(ID_SELECTTEXT_UNDERLINE, &CAmindPDFView::OnSelecttextUnderline)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_UNDERLINE, &CAmindPDFView::OnUpdateSelecttextUnderline)
	ON_WM_CHAR()

	ON_COMMAND(ID_MBTN_BASIC_PREVPAGE, &CAmindPDFView::OnPrevPageView)
	ON_COMMAND(ID_MBTN_BASIC_NEXTPAGE, &CAmindPDFView::OnNextPageView)
	ON_MESSAGE(ID_MBTN_BASIC_PAGENUM, &CAmindPDFView::OnGotoPageView)
	ON_COMMAND(ID_MBTN_ZOOM_ZOOMIN, &CAmindPDFView::OnZoomIn)
	ON_COMMAND(ID_MBTN_ZOOM_ZOOMOUT, &CAmindPDFView::OnZoomOut)
	ON_COMMAND(ID_FITMODE_ACTUALSIZE, &CAmindPDFView::OnActualSize)
	ON_COMMAND(ID_FITMODE_FITWIDTH, &CAmindPDFView::OnFitWidth)
	ON_COMMAND(ID_FITMODE_FITVISIBLE, &CAmindPDFView::OnFitVisible)
	ON_COMMAND(ID_FITMODE_FITPAGE, &CAmindPDFView::OnFitPage)
	
	
	ON_COMMAND(ID_MBTN_VIEW_GROUP, &CAmindPDFView::OnReadMode)
	ON_COMMAND(ID_MBTN_PAGE_GROUP, &CAmindPDFView::OnEditPages)
	ON_COMMAND(ID_MBTN_EDIT_GROUP, &CAmindPDFView::OnEditEdit)
	ON_COMMAND(ID_MBTN_ANNOT_GROUP, &CAmindPDFView::OnEditAnnots)
	ON_COMMAND(ID_MBTN_CONVERT_GROUP, &CAmindPDFView::OnEditConvert)
	ON_COMMAND(ID_MBTN_SIGN_GROUP, &CAmindPDFView::OnEditSign)
	ON_COMMAND(ID_MBTN_PROTECT_GROUP, &CAmindPDFView::OnEditProtect)
	ON_COMMAND(ID_MBTN_TOOLS_GROUP, &CAmindPDFView::OnEditTools)

	ON_COMMAND(ID_MBTN_PAGES_INSERT, &CAmindPDFView::OnPagesInsert)
	ON_COMMAND(ID_MBTN_PAGES_BLANKPAGE, &CAmindPDFView::OnPagesInsertBlank)
	ON_COMMAND(ID_MBTN_PAGES_EXTRACT, &CAmindPDFView::OnPagesExtract)
	ON_COMMAND(ID_MBTN_PAGES_REPLACE, &CAmindPDFView::OnPagesReplace)
	ON_COMMAND(ID_MBTN_PAGES_SPLIT, &CAmindPDFView::OnPagesSplit)
	ON_COMMAND(ID_MBTN_PAGES_DELETE, &CAmindPDFView::OnPagesDelete)
	ON_COMMAND(ID_MBTN_PAEGS_ROTATELEFT, &CAmindPDFView::OnPagesRotateLeft)
	ON_COMMAND(ID_MBTN_PAGES_ROTATE, &CAmindPDFView::OnPagesRoateRight)
	ON_COMMAND(ID_MBTN_NAVCTRL, &CAmindPDFView::OnShowNavCtrlPanel)
		ON_UPDATE_COMMAND_UI(ID_MBTN_NAVCTRL, OnUpdateNavCtrlPanel)

	
	ON_COMMAND(ID_EDIT_FIND, &CAmindPDFView::OnFind)
	ON_COMMAND(ID_MBTN_FINDEDIT, &CAmindPDFView::OnFind)
	ON_COMMAND(ID_MBTN_FINDCLOSE, &CAmindPDFView::OnFindClose)

	ON_COMMAND(ID_MBTN_TOOL_OCR, &CAmindPDFView::OnOCR)
	ON_COMMAND(ID_MBTN_TOOL_COMPRESS, &CAmindPDFView::OnCompressPDF)
	ON_COMMAND(ID_MBTN_TOOL_COMPARE, &CAmindPDFView::OnToolCompare)
	ON_COMMAND(ID_MBTN_TOOL_COMBINPDF, &CAmindPDFView::OnCombinFiles)
	ON_COMMAND(ID_HOMEPAGE_CREATEPDF, &CAmindPDFView::OnCreatePDF)
	ON_COMMAND(ID_MBTN_CONVERT_WORD, &CAmindPDFView::OnPDF2Word)
	
	ON_COMMAND(ID_MBTN_CONVERT_EXCEL, &CAmindPDFView::OnPDF2Excel)
	ON_COMMAND(ID_MBTN_CONVERT_PPT, &CAmindPDFView::OnPDF2PPT)
	ON_COMMAND(ID_MBTN_CONVERT_TEXT, &CAmindPDFView::OnPDF2Text)
	

	ON_COMMAND(ID_TOIMAGES_TOJPEG, &CAmindPDFView::OnPDF2Jpeg)
	ON_COMMAND(ID_TOIMAGES_TOPNG, &CAmindPDFView::OnPDF2Png)
	ON_COMMAND(ID_TOIMAGES_TOBITMAP, &CAmindPDFView::OnPDF2Bmp)
	ON_COMMAND(ID_TOIMAGES_TOTIFF, &CAmindPDFView::OnPDF2Tiff)
	ON_COMMAND(ID_TOIMAGES_TOGIF, &CAmindPDFView::OnPDF2Gif)

	ON_COMMAND(ID_MBTN_PROTECT_ADDPWD, &CAmindPDFView::OnPassword)
	ON_COMMAND(ID_MBTN_PROTECT_DOUBLELAYER, &CAmindPDFView::OnDoubleLayerPdf)
	ON_COMMAND(ID_MBTN_PROTECT_REMOVEPWD, &CAmindPDFView::OnRemovePwd)
	ON_UPDATE_COMMAND_UI(ID_MBTN_PROTECT_REMOVEPWD, &CAmindPDFView::OnUpdateRemovePwd)
	ON_COMMAND(ID_MBTN_PROTECT_SING, &CAmindPDFView::OnPlaceSign)
	ON_UPDATE_COMMAND_UI(ID_MBTN_PROTECT_SING, &CAmindPDFView::OnUpdatePlaceSign)
	ON_COMMAND(ID_MBTN_PROTECT_REDACTION, &CAmindPDFView::OnRedactMark)
	ON_COMMAND(ID_REDACT_MENU_PAGE, &CAmindPDFView::OnRedactMenuPage)
	ON_COMMAND(ID_REDACT_MENU_APPLY, &CAmindPDFView::OnRedactMenuApply)
	ON_COMMAND(ID_REDACT_MENU_SEARCH, &CAmindPDFView::OnRedactMenuSearch)
	ON_COMMAND(ID_REDACT_MENU_APPEARANCE, &CAmindPDFView::OnRedactMenuAppearance)
	ON_COMMAND(ID_REDACT_MENU_TOGGLE, &CAmindPDFView::OnRedactMenuToggle)
	ON_COMMAND(ID_MBTN_PROTECT_DIGITALSIGN, &CAmindPDFView::OnDigitalSignPlace)
	ON_COMMAND(ID_SIG_MENU_PLACE, &CAmindPDFView::OnDigitalSignPlace)
	ON_COMMAND(ID_SIG_MENU_SIGNDOC, &CAmindPDFView::OnDigitalSignSignDoc)
	ON_COMMAND(ID_SIG_MENU_CERTIFY_VIS, &CAmindPDFView::OnDigitalSignCertifyVisible)
	ON_COMMAND(ID_SIG_MENU_CERTIFY_INV, &CAmindPDFView::OnDigitalSignCertifyInvisible)
	ON_COMMAND(ID_SIG_MENU_VALIDATE, &CAmindPDFView::OnDigitalSignValidate)
	ON_COMMAND(ID_SIG_MENU_IDS, &CAmindPDFView::OnDigitalSignIds)
	ON_COMMAND(ID_SIG_MENU_PANEL, &CAmindPDFView::OnDigitalSignPanel)
	ON_COMMAND(ID_SIG_MENU_PREFS, &CAmindPDFView::OnDigitalSignPrefs)
	ON_COMMAND(ID_MBTN_PAGES_CLIP, &CAmindPDFView::OnCropPages)
	ON_COMMAND(ID_WM_ADD, &CAmindPDFView::OnAddWatermark)
	ON_COMMAND(ID_WM_UPDATE, &CAmindPDFView::OnUpdateWatermark)
	ON_COMMAND(ID_WM_REMOVE, &CAmindPDFView::OnRemoveWatermark)

	ON_COMMAND(ID_BG_ADD, &CAmindPDFView::OnAddBackground)
	ON_COMMAND(ID_BG_UPDATE, &CAmindPDFView::OnUpdateBackground)
	ON_COMMAND(ID_BG_REMOVE, &CAmindPDFView::OnRemoveBackground)

	ON_COMMAND(ID_HF_ADD, &CAmindPDFView::OnAddHeaderFooter)
	ON_COMMAND(ID_HF_UPDATE, &CAmindPDFView::OnUpdateHeaderFooter)
	ON_COMMAND(ID_HF_REMOVE, &CAmindPDFView::OnRemoveHeaderFooter)

	ON_COMMAND(ID_BATES_ADD, &CAmindPDFView::OnAddBates)
	ON_COMMAND(ID_BATES_UPDATE, &CAmindPDFView::OnUpdateBates)
	ON_COMMAND(ID_BATES_REMOVE, &CAmindPDFView::OnRemoveBates)

	ON_COMMAND(IDR_MENU_CREATPDF_BLANK, OnCreateBlankDoc)
	ON_COMMAND(IDR_MENU_CREATPDF_FROMFILE, OnCreateFromFile)

	
	ON_COMMAND(ID_MAINMENU_PROPERTIES, &CAmindPDFView::OnFileProperties)
	ON_COMMAND(ID_MAINMENU_FEEDBACK, &CAmindPDFView::OnFeedback)
	ON_COMMAND(ID_MAINMENU_SUPPORT, &CAmindPDFView::OnSupport)
	ON_COMMAND(ID_MAINMENU_USERGUIDER, &CAmindPDFView::OnUerGuid)
	ON_COMMAND(ID_MAINMENU_ABOUT, &CAmindPDFView::OnAbout)

		ON_WM_KEYDOWN()
		END_MESSAGE_MAP()




CAmindPDFView::CAmindPDFView() noexcept
{
	m_pShowView = NULL;
	m_pNavView = NULL;
	
}

CAmindPDFView::~CAmindPDFView()
{
	
}
BOOL CAmindPDFView::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style &= ~FWS_ADDTOTITLE;
	cs.style &= ~WS_OVERLAPPED;
	cs.style &= ~WS_CAPTION;
	cs.style &= ~WS_EX_CLIENTEDGE;
	if (!CView::PreCreateWindow(cs))
		return FALSE;
	
	

	cs.style &= ~WS_EX_CLIENTEDGE;

	
	

	return TRUE;
}
void CAmindPDFView::OnUpdateMainTools(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	const char* pszName = NULL;
	if (pCurTool) {
		pszName = pCurTool->GetName();
	}
	if (NULL == pszName) {
		return;
	}

	DWORD dwPers = GetDocument()->GetPDDoc()->GetPermission();
	BOOL bInsertDelRotate = dwPers & USER_PERM_ASSEMBLE;
	BOOL bCommentSign = (dwPers&USER_PERM_ANNOT_FORM) && (dwPers&USER_PERM_FILL_FORM);
	BOOL bFillFormSign = (dwPers&USER_PERM_FILL_FORM);
	BOOL bCopyText = (dwPers&USER_PERM_EXTRACT) && (dwPers&USER_PERM_EXTRACT_ACCESS);
	BOOL bContentAccess = (dwPers&USER_PERM_EXTRACT_ACCESS);
	BOOL bAnyExceptExtractPages = (dwPers&USER_PERM_MODIFY) && (dwPers&USER_PERM_ANNOT_FORM);

	if (pCmdUI->m_nID == ID_MBTN_EDIT_EDITTEXT) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_EDITPARA));
	}
	else if (pCmdUI->m_nID == ID_MBTN_BASIC_HAND) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_HAND));
	}
	else if (pCmdUI->m_nID == ID_MBTN_BASIC_SELECTTEXT) {
		if (0 == strcmp(pszName, TNAME_SELECTTEXT)) {
			int nTransMode = theApp.GetTranslateMode();
			if ((nTransMode & TRANS_MODE_RIGHTPANEL) == TRANS_MODE_RIGHTPANEL) {
				pCmdUI->SetCheck(FALSE);
			}
			else {
				pCmdUI->SetCheck(TRUE);
			}
		}
		else {
			pCmdUI->SetCheck(FALSE);
		}
		
		
	}
	else if (pCmdUI->m_nID == ID_BASICE_TRANSLATEMODE) {
		if (0 == strcmp(pszName, TNAME_SELECTTEXT)) {
			int nTransMode = theApp.GetTranslateMode();
			if ((nTransMode & TRANS_MODE_RIGHTPANEL) == TRANS_MODE_RIGHTPANEL) {
				pCmdUI->SetCheck(TRUE);
			}
			else {
				pCmdUI->SetCheck(FALSE);
			}
		}
		else {
			pCmdUI->SetCheck(FALSE);
		}

	}
	
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_HILIGHT) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_HIGHLIGHT));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_UNDERLINE) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_UNDERLINE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_STRIKEOUT) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_STRIKEOUT));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_REPLACE) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_REPLACE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_PENCIL) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_INK));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_RUBBER) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_RUBBER));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_LINE) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_LINE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_RECT) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_RECTANGLE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_ECLLIPSE) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_ELLIPSE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_POLYLINE) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_POLYLINE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_POLYGON) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_POLYGON));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_NOTE) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_NOTE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_ANNOT_ECLLIPSE) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_ELLIPSE));
	}
	
	else if (pCmdUI->m_nID == ID_MBTN_EDIT_EDITTEXT) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_EDITPARA));
	}
	else if (pCmdUI->m_nID == ID_MBTN_EDIT_ADDTEXT) {
		
	}
	else if (pCmdUI->m_nID == ID_MBTN_EDIT_ADDIMG) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_ADDIMAGE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_EDIT_LINK) {
		pCmdUI->SetCheck(0 == strcmp(pszName, TNAME_RECTANGLELINK));
	}
	

	else if (pCmdUI->m_nID == ID_MBTN_PAGES_INSERT) {
		
		pCmdUI->Enable(bInsertDelRotate);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PAGES_BLANKPAGE) {
		pCmdUI->Enable(bInsertDelRotate);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PAGES_EXTRACT) {
		pCmdUI->Enable(bAnyExceptExtractPages);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PAGES_REPLACE) {
		pCmdUI->Enable(bInsertDelRotate);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PAGES_SPLIT) {
		pCmdUI->Enable(bAnyExceptExtractPages);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PAGES_DELETE) {
		pCmdUI->Enable(bInsertDelRotate && (GetDocument()->GetPageCount() > 1));
	}
	else if (pCmdUI->m_nID == ID_MBTN_PAEGS_ROTATELEFT) {
		pCmdUI->Enable(bInsertDelRotate);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PAGES_ROTATE) {
		pCmdUI->Enable(bInsertDelRotate);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PROTECT_SING) {
		CStringA csName = theApp.GetCurTool()->GetName();
		BOOL bSignTool = 0 == csName.Compare(TNAME_PLACESIGN);
		pCmdUI->SetCheck(bSignTool);
	}
	else if (pCmdUI->m_nID == ID_MBTN_PROTECT_REDACTION) {
		pCmdUI->Enable(bCommentSign);
		CStringA csName = theApp.GetCurTool() ? theApp.GetCurTool()->GetName() : "";
		pCmdUI->SetCheck(0 == csName.Compare(TNAME_REDACT));
	}
	else if (pCmdUI->m_nID == ID_MBTN_PROTECT_DIGITALSIGN) {
		pCmdUI->Enable(bCommentSign);
		CStringA csName = theApp.GetCurTool() ? theApp.GetCurTool()->GetName() : "";
		pCmdUI->SetCheck(0 == csName.Compare(TNAME_SIGNATURE));
	}
	else if (pCmdUI->m_nID == ID_MBTN_PROTECT_REMOVEPWD) {
		OnUpdateRemovePwd(pCmdUI);
	}

}

void CAmindPDFView::OnSelectTextTool() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_SELECTTEXT)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_SELECTTEXT, TRUE);
	







}
void CAmindPDFView::OnHandTool() {
	theApp.SetCurTool(TNAME_HAND, TRUE);

}
void CAmindPDFView::OnTranslateMode()
{
	
	
	
}
void CAmindPDFView::OnPrevPageView()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		pPDFView->OnPrevPageView();
	}
}
void CAmindPDFView::OnNextPageView()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		pPDFView->OnNextPageView();
	}
}
LRESULT CAmindPDFView::OnGotoPageView(WPARAM wParam, LPARAM lParam)
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnGotoPageView(wParam, lParam);
	}
	return 0;
}

void CAmindPDFView::OnZoomIn()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnZoomIn();
	}
}
void CAmindPDFView::OnZoomOut()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnZoomOut();
	}
}
void CAmindPDFView::OnActualSize()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnActualSize();
	}
}
void CAmindPDFView::OnFitWidth()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnFitWidth();
	}
}
void CAmindPDFView::OnFitVisible()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnFitVisible();
	}
}
void CAmindPDFView::OnFitPage()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnFitPage();
	}
}
void CAmindPDFView::OnReadMode()
{
	ShowShowView();
}
void CAmindPDFView::OnEditPages()
{
	
	if (m_pNavView && !m_pNavView->IsWindowVisible()) {
		ShowPagesView();
	}else if (NULL == m_pNavView) {
		CreatePagesView();
		ShowPagesView();
	}
}
void CAmindPDFView::OnEditEdit()
{
	ShowShowView();
}
void CAmindPDFView::OnEditAnnots()
{
	ShowShowView();
}
void CAmindPDFView::OnEditConvert()
{
	ShowShowView();
}
void CAmindPDFView::OnEditSign()
{
	ShowShowView();
}
void CAmindPDFView::OnEditProtect()
{
	ShowShowView();
}
void CAmindPDFView::OnEditTools()
{
	ShowShowView();
}
void CAmindPDFView::OnPagesInsert()
{
	if (m_pNavView) {
		m_pNavView->OnInsertpageFrompdf();
		
	}
}
void CAmindPDFView::OnPagesInsertBlank()
{
	if (m_pNavView) {
		m_pNavView->OnInsertpageBlankpage();
	}
}
void CAmindPDFView::OnPagesExtract()
{
	if (m_pNavView) {
		m_pNavView->OnEditpagethumbnExtractpage();
	}
}
void CAmindPDFView::OnPagesReplace()
{
	if (m_pNavView) {
		m_pNavView->OnEditpagethumbnReplacepage();
	}
}
void CAmindPDFView::OnPagesSplit()
{
	if (m_pNavView) {
		m_pNavView->SplitDocument();
	}
}
void CAmindPDFView::OnPagesDelete()
{
	if (m_pNavView) {
		m_pNavView->OnEditpagethumbnDeletepage();
	}
}
void CAmindPDFView::OnPagesRotateLeft()
{
	if (m_pNavView) {
		m_pNavView->RotateLeft();
	}
}
void CAmindPDFView::OnPagesRoateRight()
{
	if (m_pNavView) {
		m_pNavView->RotateRight();
	}

}
void CAmindPDFView::OnShowNavCtrlPanel()
{
	if (m_pShowView) {
		if (m_pShowView->IsWindowVisible()) {
			
			m_pShowView->ShowNavPanel(!m_pShowView->IsNavPanelExpand());
		}
	}
}
void CAmindPDFView::OnUpdateNavCtrlPanel(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(IsNavPanelShowing());
}
void CAmindPDFView::OnFind()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnFind();
	}
}
void CAmindPDFView::OnFindClose()
{
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnFindClose();
	}
}

void CAmindPDFView::OnDoubleLayerPdf()
{
	CAmindPDFDoc* pDoc = GetDocument();
	CString csFile = pDoc ? pDoc->GetPath() : CString();
	if (!csFile.IsEmpty()) {
		CDoubleLayerDlg dlg;
		dlg.m_csFile = csFile;
		dlg.m_csPassword = pDoc->GetPassword();
		dlg.DoModal();
		if (dlg.m_bWantBatch) {
			CMultiplDlg batch;
			batch.m_nBatchType = TYPE_BATCH_DOUBLELAYER;
			batch.m_csOp = L"double-layer";
			batch.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_DL_TITLE);
			batch.m_csTitle = batch.m_csOpTitle;
			batch.m_csDestExt = L".pdf";
			batch.DoModal();
		}
		return;
	}

	CMultiplDlg batch;
	batch.m_nBatchType = TYPE_BATCH_DOUBLELAYER;
	batch.m_csOp = L"double-layer";
	batch.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_DL_TITLE);
	batch.m_csTitle = batch.m_csOpTitle;
	batch.m_csDestExt = L".pdf";
	batch.DoModal();
}

void CAmindPDFView::OnOCR()
{
	

	
























	CAmindPDFDoc* pDoc = GetDocument();
	if (pDoc) {
		COcrDlg dlg;
		dlg.m_csOcrFile = pDoc->GetPath();
		dlg.m_csOcrPwd = pDoc->GetPassword();
		dlg.DoModal();
	}
}
void CAmindPDFView::OnCombinFiles()
{
	CString csToolName = L"combin";
	















	CMultiplDlg dlg;
	dlg.m_nBatchType = TYPE_BATCH_COMBIN;
	dlg.m_csOp = L"combin";
	dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_COMBINPDF);
	dlg.m_csTitle = dlg.m_csOpTitle;
	dlg.m_csDestExt = L".pdf";
	dlg.DoModal();
	


















































}

void CAmindPDFView::OnToolCompare()
{
	
	CString csPath;
	CAmindPDFDoc* pDoc = (CAmindPDFDoc*)GetDocument();
	if (pDoc) {
		csPath = pDoc->GetPath();
	}
	ShowCompareFlow(this, csPath);
}

void CAmindPDFView::OnCompressPDF()
{
	CString csToolName = L"compress";
	if (!theApp.HasLicense() && !optui::DebugSkipGate()) {
		if (!theApp.CanTryTool(csToolName)) {
			CWelcomeDlg dlg;
			CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
			dlg.SetWelcomeTitle(csWel);
			CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_TRAILDESCESC);
			dlg.SetWelcomeDesc(csDesc);
			dlg.DoModal();

		}
		
	}
	















	CAmindPDFDoc* pDoc = GetDocument();
	if (pDoc) {
		CString csFile = pDoc->GetPath();
		CPDFOptimizeDlg dlg(csFile, _UnicodeToUtf8(pDoc->GetPassword()));
		dlg.DoModal();
		if (dlg.IsCompressSuccessed()) {
			theApp.AddAnTry(csToolName);
		}

	}
}
void CAmindPDFView::OnCreatePDF()
{
	CMultiplDlg dlg;
	dlg.m_nBatchType = TYPE_BATCH_CREAT;
	dlg.m_csOp = L"";
	dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_CREATEPDF);
	dlg.m_csTitle = dlg.m_csOpTitle;
	dlg.m_csDestExt = L".pdf";
	dlg.DoModal();
	return;
	

























































































































}

void CAmindPDFView::OnPDF2Word()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2Word();
	}
}
void CAmindPDFView::OnPDF2Excel()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2Excel();
	}
}
void CAmindPDFView::OnPDF2PPT()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2PPT();
	}
}
void CAmindPDFView::OnPDF2Text()
{
	if (!theApp.HasLicense()) {
	
	
		return;
	}
	CAmindPDFDoc* pDoc = GetDocument();
	if (pDoc) {
		CString csFile = pDoc->GetPath();
		CAmdEdt_OCRProgressDlg dlg;
		dlg.m_nCurTaskType = TYPE_TAST_PDF2TEXT;
		dlg.m_csFile = csFile;
		dlg.m_csPwd = pDoc->GetPassword();

		dlg.DoModal();
	}
}
void CAmindPDFView::Convert2Imgs(int nType)
{
	CAmindPDFDoc* pDoc = GetDocument();
	if (pDoc) {
		CString csFile = pDoc->GetPath();
		int nPos = csFile.ReverseFind(L'\\');
		if (nPos > 0) {
			CSelectFolderDlg dlg;
			
			if (IDOK == dlg.DoModal()) {
				CString csNewDst = dlg.m_csDest;
				if (csNewDst.IsEmpty()) {
					CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_SELECTFOLDER);
					MessageBox(csPrompt);
					return;
				}

				
				CPDF2ImgDlg dlg2;
				dlg2.m_csPDF = csFile;
				dlg2.m_csDestFolder = csNewDst;
				dlg2.m_nDestType = nType;
				dlg2.DoModal();
			}

		}
	}
}
void CAmindPDFView::OnPDF2Png()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2Png();
	}

}
void CAmindPDFView::OnPDF2Jpeg()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2Jpeg();
	}
}
void CAmindPDFView::OnPDF2Bmp()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2Bmp();
	}
}
void CAmindPDFView::OnPDF2Tiff()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2Tiff();
	}
}
void CAmindPDFView::OnPDF2Gif()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPDF2Gif();
	}
}

void CAmindPDFView::OnPassword()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPassword();
	}

}
void CAmindPDFView::OnRemovePwd()
{
	
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnRemovePwd();
	}
}
void CAmindPDFView::OnUpdateRemovePwd(CCmdUI *pCmdUI)
{
	
}
void CAmindPDFView::OnPlaceSign()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnPlaceSign();
	}
}
void CAmindPDFView::OnRedactMark()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnRedactMark();
	}
}
void CAmindPDFView::OnRedactMenuPage()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnRedactMenuPage();
}
void CAmindPDFView::OnRedactMenuApply()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnRedactMenuApply();
}
void CAmindPDFView::OnRedactMenuSearch()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnRedactMenuSearch();
}
void CAmindPDFView::OnRedactMenuAppearance()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnRedactMenuAppearance();
}
void CAmindPDFView::OnRedactMenuToggle()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnRedactMenuToggle();
}

void CAmindPDFView::OnDigitalSignPlace()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignPlace();
}
void CAmindPDFView::OnDigitalSignSignDoc()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignSignDoc();
}
void CAmindPDFView::OnDigitalSignCertifyVisible()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignCertifyVisible();
}
void CAmindPDFView::OnDigitalSignCertifyInvisible()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignCertifyInvisible();
}
void CAmindPDFView::OnDigitalSignValidate()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignValidate();
}
void CAmindPDFView::OnDigitalSignIds()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignIds();
}
void CAmindPDFView::OnDigitalSignPanel()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignPanel();
}
void CAmindPDFView::OnDigitalSignPrefs()
{
	if (m_pShowView) m_pShowView->GetPDFView()->OnDigitalSignPrefs();
}
void CAmindPDFView::OnUpdatePlaceSign(CCmdUI *pCmdUI)
{
	
}

void CAmindPDFView::OnAddWatermark()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnAddWatermark();
	}
	
}

void CAmindPDFView::OnUpdateWatermark()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnUpdateWatermark();
	}
}
void CAmindPDFView::OnRemoveWatermark()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnRemoveWatermark();
	}
}

void CAmindPDFView::OnAddBackground()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnAddBackground();
	}
}

void CAmindPDFView::OnUpdateBackground()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnUpdateBackground();
	}
}
void CAmindPDFView::OnRemoveBackground()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnRemoveBackground();
	}
}

void CAmindPDFView::OnAddHeaderFooter()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnAddHeaderFooter();
	}
	
}

void CAmindPDFView::OnUpdateHeaderFooter()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnUpdateHeaderFooter();
	}
}
void CAmindPDFView::OnRemoveHeaderFooter()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnRemoveHeaderFooter();
	}
}

void CAmindPDFView::OnCreateBlankDoc()
{
	CBlankPageSettingDlg dlg;
	if (IDOK == dlg.DoModal()) {
		theApp.CreateBlankDoc(dlg.m_fWidth, dlg.m_fHeight, dlg.m_nPages, dlg.m_csDestTitle);
	}
}
void CAmindPDFView::OnCreateFromFile()
{
	OnCreatePDF();
}

void CAmindPDFView::OnAddBates()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnAddBates();
	}
}
void CAmindPDFView::OnUpdateBates()
{
	OnAddBates();
}
void CAmindPDFView::OnRemoveBates()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnRemoveBates();
	}
}


void CAmindPDFView::OnCropPages()
{
	if (m_pShowView) {
		m_pShowView->GetPDFView()->OnCropPages();
	}
}

void CAmindPDFView::OnFileProperties()
{
	CDocumentPropertiesDlg dlg;
	dlg.m_pAmdDoc = GetDocument();
	dlg.DoModal();
}
void CAmindPDFView::OnFeedback()
{

	CString csUrl = CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/contact"));


	ShellExecuteW(NULL, L"open", csUrl, NULL, NULL, SW_SHOW);
}
void CAmindPDFView::OnSupport()
{

	ShellExecuteW(NULL, L"open", CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/contact")), NULL, NULL, SW_SHOW);

}

void CAmindPDFView::OnUerGuid()
{

	ShellExecuteW(NULL, L"open", CAmdEdt_LanguageMgr::BuildSiteUrl(_T("/docs/user-guide")), NULL, NULL, SW_SHOW);
}
void CAmindPDFView::OnAbout()
{
	CAboutDlg dlg;
	dlg.DoModal();
}

void CAmindPDFView::OnContextMenu(CWnd* , CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}




#ifdef _DEBUG
void CAmindPDFView::AssertValid() const
{
	CView::AssertValid();
}

void CAmindPDFView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CAmindPDFDoc* CAmindPDFView::GetDocument() const 
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CAmindPDFDoc)));
	return (CAmindPDFDoc*)m_pDocument;
}
#endif 

CAmdEdt_PDFView* CAmindPDFView::GetPDFView()
{
	if (m_pShowView) {
		return m_pShowView->GetPDFView();
	}
	return NULL;
}
BOOL CAmindPDFView::IsNavPanelShowing()
{
	return (m_pShowView 
		&& m_pShowView->IsWindowVisible() 
		&& m_pShowView->IsNavPanelExpand());
}
void CAmindPDFView::ShowPagesView()
{
	if (m_pNavView) {
		m_pNavView->ShowWindow(SW_SHOW);
	}
	if (m_pShowView) {
		m_pShowView->ShowWindow(SW_HIDE);
	}
	CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
	if (pMF) {
		pMF->SetShowEditPagesMode(TRUE);
	}

	
	theApp.SetCurTool(TNAME_HAND, TRUE);

	
	amdfloatbars::SyncToMainFrame();
}
void CAmindPDFView::ShowShowView()
{
	if (m_pNavView) {
		m_pNavView->ShowWindow(SW_HIDE);
	}
	if (m_pShowView) {
		m_pShowView->ShowWindow(SW_SHOW);
	}
	CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
	if (pMF) {
		pMF->SetShowEditPagesMode(FALSE);
	}

	
	amdfloatbars::SyncToMainFrame();
}


void CAmindPDFView::ReOpenPDF()
{
	if (m_pShowView) {
		m_pShowView->ReOpenPDF();
	}
	if (m_pNavView) {
		m_pNavView->OnReOpenPDF();
	}
}
void CAmindPDFView::OnDraw(CDC* pDC)
{
	CRect rcClient;
	this->GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient, RGB(255, 255, 255));
	pDC->BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmindPDFView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
	IPDF_Document* pPDDoc = this->GetDocument()->GetPDDoc();
	if (!pPDDoc){
		return;
	}

	CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
	if (pMF) {
		pMF->SetMDIActive(TRUE);
		pMF->ShowHomePage(FALSE);
		
		
		
		
		
		pMF->HideNonDocViews();
		
		BOOL bEditPagesMode = pMF->IsShowEditPagesMode();
		if (bEditPagesMode) {
			CreatePagesView();
			ShowPagesView();
		}
		else {
			ShowShowView();
		}
	}

	
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	CMDIChildWnd* pChild = (CMDIChildWnd*)this->GetParentFrame();
	pFrm->AddTabToTitleTabbar(pChild);

	





	if (pFrm != NULL) {
		pFrm->PostMessage(WM_FLOATBARS_SYNC);   
	}

}

BOOL CAmindPDFView::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}

BOOL CAmindPDFView::OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll)
{
	BOOL bRet = CView::OnScroll(nScrollCode, nPos, bDoScroll);
	if (theApp.GetCurDoc()) {
		iAmdEdt_PageView* pView = theApp.GetCurDoc()->GetCurPageView();
		if (pView) theApp.NotifySurfaceViewChanged(pView);
	}
	return bRet;
}


BOOL CAmindPDFView::OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{
	

	return CView::OnDrop(pDataObject, dropEffect, point);
}


DROPEFFECT CAmindPDFView::OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	

	return CView::OnDragOver(pDataObject, dwKeyState, point);
}


void CAmindPDFView::OnDragLeave()
{
	

	CView::OnDragLeave();
}


DROPEFFECT CAmindPDFView::OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	

	return CView::OnDragEnter(pDataObject, dwKeyState, point);
}


void CAmindPDFView::OnActivateFrame(UINT nState, CFrameWnd* pDeactivateFrame)
{
	


		
	

	CView::OnActivateFrame(nState, pDeactivateFrame);
}


void CAmindPDFView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm) {
		if (bActivate) {
			if (pFrm->IsShowEditPagesMode()) {
				CreatePagesView();
				ShowPagesView();
				
			}
			else {
				ShowShowView();

				
			}
			
		}
		pFrm->ShowHomePage(pFrm->IsHomePageShow());
	}
	CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}


void CAmindPDFView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	

	CView::OnPrint(pDC, pInfo);
}


int CAmindPDFView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	this->ModifyStyleEx(WS_EX_CLIENTEDGE, 0);
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CChildFrame))) {
			CChildFrame* pChildFrm = (CChildFrame*)pParent;
			pChildFrm->SetAmdEdtView(this);
		}
	}


	m_pShowView = new CAmdEdt_ShowView;
	m_pShowView->SetAmdEdtDoc((CAmindPDFDoc*)m_pDocument);
	if (!m_pShowView->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
		delete m_pShowView;
		return -1;
	}
	
	
	
	
	return 0;
}
void CAmindPDFView::CreatePagesView() {
	if (m_pNavView) {
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	m_pNavView = new CAmdEdt_NavPageThumbnView;
	m_pNavView->SetAmdEdtDoc((CAmindPDFDoc*)m_pDocument);
	if (!m_pNavView->Create(NULL, NULL, 
		WS_CHILD | WS_CLIPCHILDREN, rcClient, this, 0)) {
		delete m_pNavView;
		return;
	}
	m_pNavView->MoveWindow(&rcClient);
	m_pNavView->SetPagesEditingMode(TRUE);
	m_pNavView->m_pRightPanleView = NULL;
	m_pNavView->m_pPDFView = GetPDFView();
	m_pNavView->OnInitialUpdate();
}

void CAmindPDFView::OnClose()
{
	

	CView::OnClose();
}


void CAmindPDFView::OnDestroy()
{
	



	amdfloatbars::DetachFromView(GetSafeHwnd());

	
	CAmdEdt_PDFView* pPDFView = GetPDFView();
	if (pPDFView) {
		return pPDFView->OnFindClose();
	}
	
	

	if (m_pShowView) {
		m_pShowView->DestroyWindow();
		m_pShowView = NULL;
	}
	if (m_pNavView) {
		m_pNavView->DestroyWindow();
		m_pNavView = NULL;
	}
	CView::OnDestroy();
}



BOOL CAmindPDFView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) {
	return 0;

}
void CAmindPDFView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (theApp.GetCurDoc()) {
		iAmdEdt_PageView* pView = theApp.GetCurDoc()->GetCurPageView();
		if (pView) theApp.NotifySurfaceViewChanged(pView);
	}

	if (0 == cx || 0 == cy) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(&rcClient);
	
	if (m_pShowView) {
		m_pShowView->MoveWindow(rcClient, FALSE);
	}
	if (m_pNavView) {
		m_pNavView->MoveWindow(rcClient, FALSE);
	}
	
















}




void CAmindPDFView::OnEditCopy()
{
	if (m_pShowView && m_pShowView->IsWindowVisible()) {
		m_pShowView->GetPDFView()->OnEditCopy();
	}

}


void CAmindPDFView::OnUpdateEditCopy(CCmdUI *pCmdUI)
{
	











}


void CAmindPDFView::OnEditCut()
{
	if (m_pShowView && m_pShowView->IsWindowVisible()) {
		m_pShowView->GetPDFView()->OnEditCut();
	}
}


void CAmindPDFView::OnUpdateEditCut(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnEditFind()
{
	
}


void CAmindPDFView::OnEditPaste()
{
	
}





void CAmindPDFView::OnEditReplace()
{
	
}


void CAmindPDFView::OnUpdateEditReplace(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnEditSelectAll()
{
	
}


void CAmindPDFView::OnUpdateEditSelectAll(CCmdUI *pCmdUI)
{
	
}

void CAmindPDFView::OnEditRedo()
{
	if (m_pShowView && m_pShowView->IsWindowVisible()) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnEditRedo();
		}
	}
	else if (m_pNavView && m_pNavView->IsWindowVisible()) {
		m_pNavView->OnEditRedo();
	}
}


void CAmindPDFView::OnUpdateEditRedo(CCmdUI *pCmdUI)
{
	if (m_pShowView && m_pShowView->IsWindowVisible()) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnUpdateEditRedo(pCmdUI);
		}
	}
}
void CAmindPDFView::OnEditUndo()
{
	if (m_pShowView && m_pShowView->IsWindowVisible()) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnEditUndo();
		}
	}
	else if (m_pNavView && m_pNavView->IsWindowVisible()) {
		m_pNavView->OnEditUndo();
	}
}


void CAmindPDFView::OnUpdateEditUndo(CCmdUI *pCmdUI)
{
	if (m_pShowView && m_pShowView->IsWindowVisible()) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnUpdateEditUndo(pCmdUI);
		}
	}
}


void CAmindPDFView::OnFileClose()
{
	
}


void CAmindPDFView::OnFileEmail()
{
	if (m_pShowView) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnFileEmail();
		}
	}
}


void CAmindPDFView::OnFilePrint()
{
	if (m_pShowView) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnFilePrint();
		}
	}
	
}

void CAmindPDFView::OnFileSave()
{
	if (m_pShowView) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnFileSave();
		}
	}
}
void CAmindPDFView::OnUpdateFileSave(CCmdUI *pCmdUI)
{
	if (m_pShowView) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnUpdateFileSave(pCmdUI);
		}
	}
}
void CAmindPDFView::OnFileSaveAs()
{
	if (m_pShowView) {
		CAmdEdt_PDFView* pPDFView = m_pShowView->GetPDFView();
		if (pPDFView) {
			pPDFView->OnFileSaveAs();
		}
	}
}


void CAmindPDFView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnSelecttextAddbookmaek()
{
	
}


void CAmindPDFView::OnUpdateSelecttextAddbookmaek(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnSelecttextCaret()
{
	
	int x = 0;
	x++;
}


void CAmindPDFView::OnUpdateSelecttextCaret(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnSelecttextHilight()
{
	
	int x = 0;
	x++;
}


void CAmindPDFView::OnUpdateSelecttextHilight(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnSelecttextNote()
{
	
}


void CAmindPDFView::OnSelecttextSquiggly()
{
	
}


void CAmindPDFView::OnUpdateSelecttextSquiggly(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnUpdateSelecttextNote(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnSelecttextStrikeout()
{
	
}


void CAmindPDFView::OnUpdateSelecttextStrikeout(CCmdUI *pCmdUI)
{
	
}


void CAmindPDFView::OnSelecttextUnderline()
{
	
}


void CAmindPDFView::OnUpdateSelecttextUnderline(CCmdUI *pCmdUI)
{
	
}

void CAmindPDFView::OnMBtnEditPara()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_EDITPARA)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	theApp.SetCurTool(TNAME_EDITPARA, TRUE);
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA csName = pTool->GetName();
		if (0 == csName.Compare(TNAME_EDITPARA)) {
			pTool->SetPrivateData((void*)0);
		}
	}
}
void CAmindPDFView::OnMBtnAddText()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_EDITPARA)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	theApp.SetCurTool(TNAME_EDITPARA, FALSE);
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA csName = pTool->GetName();
		if (0 == csName.Compare(TNAME_EDITPARA)) {
			pTool->SetPrivateData((void*)1);
		}
	}
}
void CAmindPDFView::OnMBtnAddImg()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_ADDIMAGE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_ADDIMAGE, FALSE);
}
void CAmindPDFView::OnMBtnInsertRectLink()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_RECTANGLELINK)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_RECTANGLELINK, FALSE);

}
BOOL CAmindPDFView::CheckCommentPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	CAmindPDFDoc* pAmdDoc = GetDocument();
	pAmdDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bCommentSign) {
		pAmdDoc->GetPermissionPwd();
		if (!pAmdDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}
BOOL CAmindPDFView::CheckModifyPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	CAmindPDFDoc* pAmdDoc = GetDocument();
	pAmdDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bModify) {
		pAmdDoc->GetPermissionPwd();
		if (!pAmdDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}
BOOL CAmindPDFView::CheckPagesPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	CAmindPDFDoc* pAmdDoc = GetDocument();
	pAmdDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bInsertDelRotate) {
		pAmdDoc->GetPermissionPwd();
		if (!pAmdDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}
BOOL CAmindPDFView::CheckCopyTextPermission()
{
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	CAmindPDFDoc* pAmdDoc = GetDocument();
	pAmdDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bCopyText || !bContentAccess) {
		pAmdDoc->GetPermissionPwd();
		if (!pAmdDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return FALSE;
		}

	}
	return TRUE;
}

void CAmindPDFView::OnTool_PencilAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_INK)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_INK, TRUE);
}
void CAmindPDFView::OnTool_EraserAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_ERASER)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_ERASER, TRUE);
}
void CAmindPDFView::OnTool_StickNoteAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_NOTE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_NOTE, FALSE);
}
void CAmindPDFView::OnTool_LineAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_LINE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_LINE, TRUE);
}
void CAmindPDFView::OnTool_RectAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_RECTANGLE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_RECTANGLE, TRUE);
}
void CAmindPDFView::OnTool_EllipseAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_ELLIPSE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_ELLIPSE, TRUE);
}
void CAmindPDFView::OnTool_PolygonAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_POLYGON)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_POLYGON, FALSE);
}
void CAmindPDFView::OnTool_PolylineAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_POLYLINE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_POLYLINE, TRUE);
}

void CAmindPDFView::OnTool_HilightAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_HIGHLIGHT)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_HIGHLIGHT, TRUE);
}

void CAmindPDFView::OnTool_UnderlineAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_UNDERLINE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_UNDERLINE, TRUE);
}
void CAmindPDFView::OnTool_SquigglyAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_SQUIGGLY)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_SQUIGGLY, TRUE);
}
void CAmindPDFView::OnTool_StrikeoutAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_STRIKEOUT)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_STRIKEOUT, TRUE);
}
void CAmindPDFView::OnTool_CaretAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_CARET)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	if (!CheckCommentPermission()) {
		return;
	}
	theApp.SetCurTool(TNAME_CARET, TRUE);
}

void CAmindPDFView::AddDragedImages(const CStringArray& arrImages) {
	m_pShowView->GetPDFView()->AddDragedImages(arrImages);
}


void CAmindPDFView::ShowFullScreen()
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (!pMFrm->IsFullScreen()) {
		pMFrm->ShowFullScreen();
	}
}
void CAmindPDFView::ExitFullScreen()
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm->IsFullScreen()) {
		pMFrm->ExitFullScreen();
	}
}
void CAmindPDFView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	if (nChar == VK_F11) {
		ShowFullScreen();
	}
	else if (nChar == VK_ESCAPE) {
		ExitFullScreen();
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
