#include "pch.h"
#include "arkopdf/Provider.h"
#include "pdfview.h"
#include "ChildFrm.h"
#include <afxdtctl.h>		

#include "pch.h"
#include "framework.h"


#ifndef SHARED_HANDLERS
#include "AmindPDF.h"
#include "ocr_local/OcrDlg.h"
#include "ocr_local/DoubleLayerDlg.h"
#endif

#include "AmindPDFDoc.h"
#include "AmindPDFView.h"
#include "optimizer/opt_dlg.h"
#include "optimizer/opt_engine.h"
#include "compare/compare_ui.h"
#include "MainFrm.h"
#include "AuthCpp/CUiConfigState.h"
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include "Amd_PageViewImpl.h"
#include "Amd_Caret.h"
#include "internalSDK/iAmdEdt_Tool.h"
#include "showview.h"
#include "rightpanel.h"
#include "redact/redact_view.h"
#include "redact/redact_panel.h"
#include "redact/redact_menu.h"
#include "sign_digital/sign_dialogs.h"
#include "sign_digital/sign_crypto.h"
#include "sign_digital/sign_view.h"
#include "rightpanel/AmdEdt_AiChatView.h"   

#include "Printer/prt_define.h"
#include "Amd_PrintProvider.h"
#include "internalSDK/iAmdEdt_Handlers.h"
#include "internalSDK/iAmdEdt_Names.h"
#include "Plugin/plugin_ui.h"            
#include "internalSDK/iAmdEdt_UiEntry.h" 

#include "titlebar/mainfrm_titletabbar.h"
#include "Amd_Language.h"
#include "annots/popup_wnd.h"
#include "editcontent/editcontent_undo.h"
#include "editcontent/module_editconten.h"

#include "Amd_Register.h"
#include "toolpane/floatbars.h"       

#include "online/online.h"



namespace amdplugin { void RunTaskPluginForFile(CWnd* pParent, const CString& inputPath); }

#include "AmdEdt_OCRProgressDlg.h"
#include "SelectLanDlg.h"
#include "SelectFolderDlg.h"
#include "PDF2ImgDlg.h"
#include "PasswordProtectionDlg.h"
#include "PasswordSaveHintDlg.h"
#include "Properties_DocumentPropertiesDlg.h"
#include "sign/sign_place_dlg.h"
#include "floatwnd/SecurityPane.h"
#include "floatwnd/annot_panes.h"
#include "floatwnd/freetext_panes.h"   

#include "floatwnd/SelTextPane.h"
#include "floatwnd/TranslatePane.h"
#include "Translator.h"
#include "Properties_DocumentPropertiesDlg.h"

#include "toolpane/floattoolbar.h"

#include "annots/annot_undo.h"
#include "annots/tool_freetext.h"
#include "dlgWelcome.h"
#include "FindTextDlg.h"
#include "dlg_crossreading.h"
#include "AmdEdt_ProgresseCtrl.h"
#include "TransPromptDlg.h"

#include "dlg_pdfagent.h"

#include "ExternalModule/json/include/json/json.h"
#include "SkinMgr/SkinMgr.h"
#include "widgets/soft_shadow.h"   
#include "widgets/scrollbar.h"
#include "toolpane/maintoolbar.h"
#include "toolpane/maintoolpane.h"      
#include "titlebar/mainfrm_titlebtns.h" 
#include "MultipleDlg.h"
#include "BlankPageSettingDlg.h"
#include "widgets/menu.h"
#include "dlg_transmode.h"
#include "dlgs_prompt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define WM_MENU_POPUP_CREATED WM_USER+100
static double g_dbScaleSize[] = { 0.0833f, 0.125f, 0.25f, 0.3333f, 0.50f, 0.6667f, 0.75f, 1.f,
1.25f, 1.5f, 2.f, 3.f, 4.f, 6.f, 8.f, 12.f, 16.f, 32.f, 64.f };  


static void _ShowBtnMenu_DisplayMode(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarDisplayModeMenu(x_screen, y_screen);
}

static void _ShowBtnMenu_Watermark(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarMenu_WM(x_screen, y_screen);
}

static void _ShowBtnMenu_Background(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBareMenu_BG(x_screen, y_screen);
}
static void _ShowBtnMenu_HF(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarMenu_HF(x_screen, y_screen);
}
static void _ShowBtnMenu_BatesN(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarMenu_BatesN(x_screen, y_screen);
}


static void _ShowBtnMenu_Convert_ToImages(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarMenu_ToImages(x_screen, y_screen);
}

static void _ShowBtnMenu_Tool_CreatePDF(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarMenu_CreatePDF(x_screen, y_screen);
}
static void _ShowBtnMenu_AI(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarMenu_AI(x_screen, y_screen);
}




static void _ShowBtnMenu_AnnotDraw(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) {
		return;
	}
	CAmdEdt_PDFView* pV = (CAmdEdt_PDFView*)pPrivateData;
	pV->ShowToolBarMenu_AnnotDraw(x_screen, y_screen);
}
static void _ShowBtnMenu_FreeText(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) return;
	((CAmdEdt_PDFView*)pPrivateData)->ShowToolBarMenu_FreeText(x_screen, y_screen);
}
static void _ShowBtnMenu_Measure(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) return;
	((CAmdEdt_PDFView*)pPrivateData)->ShowToolBarMenu_Measure(x_screen, y_screen);
}
static void _ShowBtnMenu_Stamp(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) return;
	((CAmdEdt_PDFView*)pPrivateData)->ShowToolBarMenu_Stamp(x_screen, y_screen);
}
static void _ShowBtnMenu_Media(void* pPrivateData, int x_screen, int y_screen) {
	if (NULL == pPrivateData) return;
	((CAmdEdt_PDFView*)pPrivateData)->ShowToolBarMenu_Media(x_screen, y_screen);
}


IMPLEMENT_DYNCREATE(CAmdEdt_PDFView, CView)

BEGIN_MESSAGE_MAP(CAmdEdt_PDFView, CView)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_MESSAGE(WM_AMD_THEME_CHANGED, &CAmdEdt_PDFView::OnThemeChanged)
	ON_MESSAGE(WM_AMD_SHADOW_SYNC, &CAmdEdt_PDFView::OnShadowSync)
	ON_MESSAGE(WM_UICONFIG_CHANGED, &CAmdEdt_PDFView::OnUiConfigChanged)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_HSCROLL()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MDIACTIVATE()
	ON_WM_MOUSELEAVE()
	ON_WM_MOUSEHWHEEL()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_RBUTTONDOWN()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_SHOWWINDOW()
	ON_WM_VSCROLL()
	ON_WM_SETCURSOR()
	ON_COMMAND(ID_MBTN_EDIT_EDITTEXT, &CAmdEdt_PDFView::OnMBtnEditPara)
	ON_COMMAND(ID_MBTN_EDIT_ADDTEXT, &CAmdEdt_PDFView::OnMBtnAddText)
	ON_COMMAND(ID_MBTN_EDIT_ADDIMG, &CAmdEdt_PDFView::OnMBtnAddImg)
	ON_COMMAND(ID_MBTN_EDIT_LINK, &CAmdEdt_PDFView::OnMBtnInsertRectLink)
	ON_UPDATE_COMMAND_UI(ID_MBTN_EDIT_EDITTEXT, &CAmdEdt_PDFView::OnUpdateMBtnEditPara)
	ON_UPDATE_COMMAND_UI(ID_MBTN_EDIT_ADDTEXT, &CAmdEdt_PDFView::OnUpdateMBtnAddText)
	ON_UPDATE_COMMAND_UI(ID_MBTN_EDIT_ADDIMG, &CAmdEdt_PDFView::OnUpdateMBtnAddImg)
	ON_UPDATE_COMMAND_UI(ID_MBTN_EDIT_LINK, &CAmdEdt_PDFView::OnUpdateMBtnInsertRectLink)
	
	ON_COMMAND(ID_WM_ADD, &CAmdEdt_PDFView::OnAddWatermark)
	ON_COMMAND(ID_WM_UPDATE, &CAmdEdt_PDFView::OnUpdateWatermark)
	ON_COMMAND(ID_WM_REMOVE, &CAmdEdt_PDFView::OnRemoveWatermark)
	ON_COMMAND(ID_BG_ADD, &CAmdEdt_PDFView::OnAddBackground)
	ON_COMMAND(ID_BG_UPDATE, &CAmdEdt_PDFView::OnUpdateBackground)
	ON_COMMAND(ID_BG_REMOVE, &CAmdEdt_PDFView::OnRemoveBackground)
	ON_COMMAND(ID_HF_ADD, &CAmdEdt_PDFView::OnAddHeaderFooter)
	ON_COMMAND(ID_HF_UPDATE, &CAmdEdt_PDFView::OnUpdateHeaderFooter)
	ON_COMMAND(ID_HF_REMOVE, &CAmdEdt_PDFView::OnRemoveHeaderFooter)
	ON_COMMAND(ID_BATES_ADD, &CAmdEdt_PDFView::OnAddBates)
	ON_COMMAND(ID_BATES_UPDATE, &CAmdEdt_PDFView::OnUpdateBates)
	ON_COMMAND(ID_BATES_REMOVE, &CAmdEdt_PDFView::OnRemoveBates)
	ON_COMMAND(ID_MBTN_PAGES_CLIP, &CAmdEdt_PDFView::OnCropPages)
	
	

	
	
	
	
	
	ON_COMMAND(ID_MBTN_ANNOT_DRAW, &CAmdEdt_PDFView::OnMBtnAnnotDrawIcon)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_DRAW, &CAmdEdt_PDFView::OnUpdateAnnotDrawTool)
	
	
	ON_COMMAND(ID_MBTN_ANNOT_FREETEXT_GRP, &CAmdEdt_PDFView::OnMBtnFreeTextIcon)
	ON_COMMAND(ID_MBTN_ANNOT_MEASURE_GRP, &CAmdEdt_PDFView::OnMBtnMeasureIcon)
	
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_FREETEXT_GRP, &CAmdEdt_PDFView::OnUpdateFreeTextGroup)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_MEASURE_GRP, &CAmdEdt_PDFView::OnUpdateMeasureGroup)

	ON_COMMAND(ID_MBTN_ANNOT_PENCIL, &CAmdEdt_PDFView::OnTool_PencilAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_PENCIL, &CAmdEdt_PDFView::OnUpdatePencilAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_RUBBER, &CAmdEdt_PDFView::OnTool_EraserAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_RUBBER, &CAmdEdt_PDFView::OnUpdateEraserAnnot)
	
	ON_COMMAND(ID_MBTN_ANNOT_NOTE, &CAmdEdt_PDFView::OnTool_StickNoteAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_NOTE, &CAmdEdt_PDFView::OnUpdateStickNoteAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_LINE, &CAmdEdt_PDFView::OnTool_LineAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_LINE, &CAmdEdt_PDFView::OnUpdateLineAnnot)

	ON_COMMAND(ID_MBTN_ANNOT_RECT, &CAmdEdt_PDFView::OnTool_RectAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_RECT, &CAmdEdt_PDFView::OnUpdateRectAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_ECLLIPSE, &CAmdEdt_PDFView::OnTool_EllipseAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_ECLLIPSE, &CAmdEdt_PDFView::OnUpdateEllipseAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_POLYLINE, &CAmdEdt_PDFView::OnTool_PolylineAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_POLYLINE, &CAmdEdt_PDFView::OnUpdatePolylineAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_POLYGON, &CAmdEdt_PDFView::OnTool_PolygonAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_POLYGON, &CAmdEdt_PDFView::OnUpdatePolygonAnnot)
	
	ON_COMMAND(ID_MBTN_ANNOT_MOVIE, &CAmdEdt_PDFView::OnInsertMovieAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_SOUND, &CAmdEdt_PDFView::OnInsertSoundAnnot)
	
	ON_COMMAND(ID_MBTN_ANNOT_STAMP, &CAmdEdt_PDFView::OnTool_StampAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_STAMP, &CAmdEdt_PDFView::OnUpdateStampAnnot)
	
	ON_COMMAND(ID_MBTN_ANNOT_TEXTBOX, &CAmdEdt_PDFView::OnTool_TextBoxAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_TEXTBOX, &CAmdEdt_PDFView::OnUpdateTextBoxAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_TYPEWRITER, &CAmdEdt_PDFView::OnTool_TypeWriterAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_TYPEWRITER, &CAmdEdt_PDFView::OnUpdateTypeWriterAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_CALLOUT, &CAmdEdt_PDFView::OnTool_CalloutAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_CALLOUT, &CAmdEdt_PDFView::OnUpdateCalloutAnnot)
	
	ON_COMMAND(ID_MBTN_ANNOT_DISTANCE, &CAmdEdt_PDFView::OnTool_DistanceAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_DISTANCE, &CAmdEdt_PDFView::OnUpdateDistanceAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_PERIMETER, &CAmdEdt_PDFView::OnTool_PerimeterAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_PERIMETER, &CAmdEdt_PDFView::OnUpdatePerimeterAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_AREA, &CAmdEdt_PDFView::OnTool_AreaAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_AREA, &CAmdEdt_PDFView::OnUpdateAreaAnnot)

	ON_COMMAND(ID_MBTN_ANNOT_HILIGHT, &CAmdEdt_PDFView::OnTool_HilightAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_HILIGHT, &CAmdEdt_PDFView::OnUpdateHilightAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_UNDERLINE, &CAmdEdt_PDFView::OnTool_UnderlineAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_UNDERLINE, &CAmdEdt_PDFView::OnUpdateUnderlineAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_SQUIGGLY, &CAmdEdt_PDFView::OnTool_SquigglyAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_SQUIGGLY, &CAmdEdt_PDFView::OnUpdateSquigglyAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_STRIKEOUT, &CAmdEdt_PDFView::OnTool_StrikeoutAnnot)
	ON_UPDATE_COMMAND_UI(ID_MBTN_ANNOT_STRIKEOUT, &CAmdEdt_PDFView::OnUpdateStrikeoutAnnot)
	ON_COMMAND(ID_MBTN_ANNOT_CARET, &CAmdEdt_PDFView::OnTool_CaretAnnot)
	

	
	ON_UPDATE_COMMAND_UI_RANGE(ID_MBTN_FILE_FILE, ID_MBTN_HELP_HELP, &OnUpdateMainTools)
	ON_COMMAND(ID_MBTN_NAVCTRL, &OnShowNavCtrlPanel)
	ON_COMMAND(ID_NAVTHUMB_BOOKMARK, &OnShowBookmarkView)
	ON_COMMAND(ID_NAVTHUMB_NAIL, &OnNavBarNail)
	ON_COMMAND(ID_NAVPANEL_CLOSEBTN, &OnNavBarClose)

	ON_COMMAND(ID_VIEW_TEXTSELECT, &OnSelectTextTool)
	ON_COMMAND(ID_BASICE_TRANSLATEMODE, &OnTranslateMode)
	ON_COMMAND(ID_EDIT_COPY, &CAmdEdt_PDFView::OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CAmdEdt_PDFView::OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_CUT, &CAmdEdt_PDFView::OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CAmdEdt_PDFView::OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_FIND, &CAmdEdt_PDFView::OnEditFind)
	ON_COMMAND(ID_EDIT_PASTE, &CAmdEdt_PDFView::OnEditPaste)
	ON_COMMAND(ID_EDIT_REDO, &CAmdEdt_PDFView::OnEditRedo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, &CAmdEdt_PDFView::OnUpdateEditRedo)
	ON_COMMAND(ID_EDIT_REPLACE, &CAmdEdt_PDFView::OnEditReplace)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REPLACE, &CAmdEdt_PDFView::OnUpdateEditReplace)
	ON_COMMAND(ID_EDIT_SELECT_ALL, &CAmdEdt_PDFView::OnEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, &CAmdEdt_PDFView::OnUpdateEditSelectAll)
	ON_COMMAND(ID_EDIT_UNDO, &CAmdEdt_PDFView::OnEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, &CAmdEdt_PDFView::OnUpdateEditUndo)
	ON_COMMAND(ID_FILE_CLOSE, &CAmdEdt_PDFView::OnFileClose)
	ON_COMMAND(ID_FILE_EMAIL, &CAmdEdt_PDFView::OnFileEmail)
	ON_COMMAND(ID_FILE_PRINT, &CAmdEdt_PDFView::OnFilePrint)
	ON_COMMAND(ID_FILE_SAVE, OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, &CAmdEdt_PDFView::OnUpdateFilePrint)
	ON_COMMAND(ID_SELECTTEXT_ADDBOOKMAEK, &CAmdEdt_PDFView::OnSelecttextAddbookmaek)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_ADDBOOKMAEK, &CAmdEdt_PDFView::OnUpdateSelecttextAddbookmaek)
	ON_COMMAND(ID_SELECTTEXT_CARET, &CAmdEdt_PDFView::OnSelecttextCaret)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_CARET, &CAmdEdt_PDFView::OnUpdateSelecttextCaret)
	ON_COMMAND(ID_SELECTTEXT_HILIGHT, &CAmdEdt_PDFView::OnSelecttextHilight)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_HILIGHT, &CAmdEdt_PDFView::OnUpdateSelecttextHilight)
	ON_COMMAND(ID_SELECTTEXT_NOTE, &CAmdEdt_PDFView::OnSelecttextNote)
	ON_COMMAND(ID_SELECTTEXT_SQUIGGLY, &CAmdEdt_PDFView::OnSelecttextSquiggly)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_SQUIGGLY, &CAmdEdt_PDFView::OnUpdateSelecttextSquiggly)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_NOTE, &CAmdEdt_PDFView::OnUpdateSelecttextNote)
	ON_COMMAND(ID_SELECTTEXT_STRIKEOUT, &CAmdEdt_PDFView::OnSelecttextStrikeout)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_STRIKEOUT, &CAmdEdt_PDFView::OnUpdateSelecttextStrikeout)
	ON_COMMAND(ID_SELECTTEXT_UNDERLINE, &CAmdEdt_PDFView::OnSelecttextUnderline)
	ON_UPDATE_COMMAND_UI(ID_SELECTTEXT_UNDERLINE, &CAmdEdt_PDFView::OnUpdateSelecttextUnderline)
	ON_WM_CHAR()

	ON_COMMAND(ID_MBTN_VIEW_HAND, &OnHandTool)
	ON_UPDATE_COMMAND_UI(ID_MBTN_VIEW_HAND, &CAmdEdt_PDFView::OnUpdateHandTool)
	ON_COMMAND(ID_MBTN_BASIC_PREVPAGE, &CAmdEdt_PDFView::OnPrevPageView)
	ON_COMMAND(ID_MBTN_BASIC_NEXTPAGE, &CAmdEdt_PDFView::OnNextPageView)
	ON_MESSAGE(ID_MBTN_BASIC_PAGENUM, &CAmdEdt_PDFView::OnGotoPageView)
	ON_COMMAND(ID_MBTN_VIEW_ZOOMIN, &CAmdEdt_PDFView::OnZoomIn)
	ON_UPDATE_COMMAND_UI(ID_MBTN_VIEW_ZOOMIN, &CAmdEdt_PDFView::OnUpdateZoomIn)
	ON_COMMAND(ID_MBTN_VIEW_ZOOMOUT, &CAmdEdt_PDFView::OnZoomOut)
	ON_UPDATE_COMMAND_UI(ID_MBTN_VIEW_ZOOMOUT, &CAmdEdt_PDFView::OnUpdateZoomOut)
	ON_COMMAND(ID_MBTN_VIEW_ROTATE_LEFT, &CAmdEdt_PDFView::OnRotateLeft)
	ON_COMMAND(ID_MBTN_VIEW_ROTATE_RIGHTR, &CAmdEdt_PDFView::OnRotateRight)
	ON_COMMAND(ID_MBTN_BASIC_ACTUALSIZE, &CAmdEdt_PDFView::OnActualSize)
	ON_COMMAND(ID_MBTN_BASIC_FITWIDTH, &CAmdEdt_PDFView::OnFitWidth)
	ON_COMMAND(ID_MBTN_BASIC_FITVISIBLE, &CAmdEdt_PDFView::OnFitVisible)
	ON_COMMAND(ID_MBTN_BASIC_FITPAGE, &CAmdEdt_PDFView::OnFitPage)
	ON_COMMAND(ID_MBTN_VIEW_CROSS_READING, &CAmdEdt_PDFView::OnMBtnCrossReading)
	ON_COMMAND(ID_MBTN_VIEW_TRANSDOC, &CAmdEdt_PDFView::OnMBtnTrancDoc)
	ON_COMMAND(ID_MBTN_VIEW_AI_ASSISTANT, &CAmdEdt_PDFView::OnMBtnAI)
	




		ON_WM_MEASUREITEM()
	
	
		ON_COMMAND(ID_TABMENU_PROPERTIES, &CAmdEdt_PDFView::OnTabmenuProperties)
		ON_MESSAGE(MSG_FINISH_RENDERING, &CAmdEdt_PDFView::OnFinishRendering)

		






		ON_COMMAND(ID_MBTN_CONVERT_WORD, &CAmdEdt_PDFView::OnPDF2Word)
		
		ON_COMMAND(ID_MBTN_CONVERT_EXCEL, &CAmdEdt_PDFView::OnPDF2Excel)
		ON_COMMAND(ID_MBTN_CONVERT_PPT, &CAmdEdt_PDFView::OnPDF2PPT)
		ON_COMMAND(ID_TOIMAGES_TOJPEG, &CAmdEdt_PDFView::OnPDF2Jpeg)
		ON_COMMAND(ID_TOIMAGES_TOPNG, &CAmdEdt_PDFView::OnPDF2Png)
		ON_COMMAND(ID_TOIMAGES_TOBITMAP, &CAmdEdt_PDFView::OnPDF2Bmp)
		ON_COMMAND(ID_TOIMAGES_TOTIFF, &CAmdEdt_PDFView::OnPDF2Tiff)
		ON_COMMAND(ID_TOIMAGES_TOGIF, &CAmdEdt_PDFView::OnPDF2Gif)
		ON_COMMAND(ID_MBTN_PROTECT_ADDPWD, &CAmdEdt_PDFView::OnPassword)
		ON_COMMAND(ID_MBTN_PROTECT_DOUBLELAYER, &CAmdEdt_PDFView::OnDoubleLayerPdf)
		ON_COMMAND(ID_MBTN_PROTECT_REMOVEPWD, &CAmdEdt_PDFView::OnRemovePwd)
		ON_COMMAND(ID_MBTN_PROTECT_SING, &CAmdEdt_PDFView::OnPlaceSign)
		ON_UPDATE_COMMAND_UI(ID_MBTN_PROTECT_SING, &CAmdEdt_PDFView::OnUpdatePlaceSign)
		ON_COMMAND(ID_MBTN_PROTECT_REDACTION, &CAmdEdt_PDFView::OnRedactMark)
		ON_COMMAND(ID_REDACT_MENU_PAGE, &CAmdEdt_PDFView::OnRedactMenuPage)
		ON_COMMAND(ID_REDACT_MENU_APPLY, &CAmdEdt_PDFView::OnRedactMenuApply)
		ON_COMMAND(ID_REDACT_MENU_SEARCH, &CAmdEdt_PDFView::OnRedactMenuSearch)
		ON_COMMAND(ID_REDACT_MENU_APPEARANCE, &CAmdEdt_PDFView::OnRedactMenuAppearance)
		ON_COMMAND(ID_REDACT_MENU_TOGGLE, &CAmdEdt_PDFView::OnRedactMenuToggle)
		ON_COMMAND(ID_MBTN_PROTECT_DIGITALSIGN, &CAmdEdt_PDFView::OnDigitalSignPlace)
		ON_COMMAND(ID_SIG_MENU_PLACE, &CAmdEdt_PDFView::OnDigitalSignPlace)
		ON_COMMAND(ID_SIG_MENU_SIGNDOC, &CAmdEdt_PDFView::OnDigitalSignSignDoc)
		ON_COMMAND(ID_SIG_MENU_CERTIFY_VIS, &CAmdEdt_PDFView::OnDigitalSignCertifyVisible)
		ON_COMMAND(ID_SIG_MENU_CERTIFY_INV, &CAmdEdt_PDFView::OnDigitalSignCertifyInvisible)
		ON_COMMAND(ID_SIG_MENU_VALIDATE, &CAmdEdt_PDFView::OnDigitalSignValidate)
		ON_COMMAND(ID_SIG_MENU_IDS, &CAmdEdt_PDFView::OnDigitalSignIds)
		ON_COMMAND(ID_SIG_MENU_PANEL, &CAmdEdt_PDFView::OnDigitalSignPanel)
		ON_COMMAND(ID_SIG_MENU_PREFS, &CAmdEdt_PDFView::OnDigitalSignPrefs)

		ON_COMMAND(ID_MBTN_TOOL_OCR, &CAmdEdt_PDFView::OnOCR)
		ON_COMMAND(ID_MBTN_TOOL_COMPRESS, &CAmdEdt_PDFView::OnCompressPDF)
		ON_COMMAND(ID_MBTN_TOOL_COMPARE, &CAmdEdt_PDFView::OnToolCompare)
		ON_COMMAND(ID_MBTN_TOOL_COMBINPDF, &CAmdEdt_PDFView::OnCombinFiles)
		
		ON_COMMAND(IDR_MENU_CREATPDF_BLANK, OnCreateBlankDoc)
		ON_COMMAND(IDR_MENU_CREATPDF_FROMFILE, OnCreateFromFile)

		ON_MESSAGE(MSG_DOPAGEEVENT, OnDoPageVisibleEvent)
		ON_MESSAGE(MSG_FINISH_TRANS_DOC, OnFinishTransDoc)
		ON_MESSAGE(MSG_FINISH_TRANS_PAGE, OnFinishTransPage)

END_MESSAGE_MAP()




CAmdEdt_PDFView::CAmdEdt_PDFView() noexcept
{
	
	m_dwTickCount = 0;

	m_bShowEditFastToolPaneAlways = FALSE;
	m_pViewer = NULL;
	m_nScrollStep_Y = 10;
	m_bSigNoticePending = FALSE;
	m_nSigMode = 0;
	m_nScrollStep_X = 10;
	m_nRotate = 0;
	m_pRenderEventHandler = NULL;
	m_bCanRecord = FALSE;
	m_bHasRenderData = FALSE;

	m_iCurPageView = -1;
	m_pCaret = NULL;
	m_iCurFontSel = -1;
	m_iCurFontSizeSel = -1;

	m_pPrintProvider = NULL;
	m_bFirstMoving = TRUE;
	m_pCurMouseOverAnnot = NULL;
	m_pFocusedPopup = NULL;

	m_pAmdEdtDoc = NULL;
	m_pRightView = NULL;

	m_bProgressiveRendering = FALSE;


	m_pFloatBar = NULL;
	m_pNumPane = NULL;
	m_pFindTextDlg = NULL;


	m_pTransDocThread = NULL;
	m_bTransCanceled = FALSE;
	m_nProgAngle = 0;

	m_pVScrollBar = NULL;
	m_pHScrollBar = NULL;

	m_pMainToolBar = NULL;
	m_pContextMenu = NULL;
	m_pDesigner = NULL;

	m_iTransFailedStart = -1;
	m_nTransDocSession = 0;

	m_pFormFill = NULL;
	m_pFormPage = NULL;
	m_bFormEditing = FALSE;
	m_nFormCursorType = 0;
	m_bDocHasFormFields = FALSE;
	m_bFormFieldsChecked = FALSE;
	m_pFormDatePage = NULL;
}



static void _FormLog(const char* msg)
{
	char path[MAX_PATH];
	if (!::GetEnvironmentVariableA("ARKOPDF_FORMFILL_LOG", path, MAX_PATH))
		return;
	FILE* f = NULL;
	if (0 == fopen_s(&f, path, "a") && f) {
		fprintf(f, "%s\n", msg);
		fclose(f);
	}
}



static void _FormOnInvalidate(void* pUserData, IPDF_Page* page,
	double left, double top, double right, double bottom)
{
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)pUserData;
	if (!pView || !::IsWindow(pView->GetSafeHwnd()))
		return;
	pView->Invalidate(FALSE);
}

static void _FormOnChange(void* pUserData)
{
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)pUserData;
	if (!pView)
		return;
	_FormLog("[form] OnChange");
	CAmindPDFDoc* pDoc = pView->GetAmdEdtDoc();
	if (pDoc)
		pDoc->SetChanged(TRUE);		
}

static void _FormOnSetCursor(void* pUserData, int cursorType)
{
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)pUserData;
	if (pView)
		pView->SetFormCursor(cursorType);
}

static PDSDK_SystemTime _FormOnGetLocalTime(void* pUserData)
{
	PDSDK_SystemTime t;
	::memset(&t, 0, sizeof(t));
	SYSTEMTIME st;
	::GetLocalTime(&st);
	t.wYear = st.wYear;
	t.wMonth = st.wMonth;
	t.wDayOfWeek = st.wDayOfWeek;
	t.wDay = st.wDay;
	t.wHour = st.wHour;
	t.wMinute = st.wMinute;
	t.wSecond = st.wSecond;
	t.wMilliseconds = st.wMilliseconds;
	return t;
}


static int _FormModifiers(UINT nFlags)
{
	int mod = 0;
	if (nFlags & MK_SHIFT)
		mod |= PDSDK_FORM_MOD_SHIFT;
	if (nFlags & MK_CONTROL)
		mod |= PDSDK_FORM_MOD_CONTROL;
	if (::GetKeyState(VK_MENU) & 0x8000)
		mod |= PDSDK_FORM_MOD_ALT;
	return mod;
}






static CString _FormDateToken(const SYSTEMTIME& st, wchar_t ch, int count)
{
	CString s;
	switch (ch) {
	case L'y':
		if (count >= 4) s.Format(L"%04d", st.wYear);
		else if (count == 2) s.Format(L"%02d", st.wYear % 100);
		else s.Format(L"%d", st.wYear % 100);
		break;
	case L'm':
		if (count >= 2) s.Format(L"%02d", st.wMonth);
		else s.Format(L"%d", st.wMonth);
		break;
	default:
		if (count >= 2) s.Format(L"%02d", st.wDay);
		else s.Format(L"%d", st.wDay);
		break;
	}
	return s;
}


static CString _FormatFormDate(const SYSTEMTIME& st, const CString& fmt)
{
	CString out;
	int n = fmt.GetLength();
	for (int i = 0; i < n; ) {
		wchar_t c = fmt[i];
		if (c == L'y' || c == L'm' || c == L'd') {
			int j = i;
			while (j < n && fmt[j] == c) j++;
			out += _FormDateToken(st, c, j - i);
			i = j;
		} else {
			out.AppendChar(c);
			i++;
		}
	}
	return out;
}


static SYSTEMTIME _ParseFormDate(const wchar_t* value, const CString& fmt)
{
	SYSTEMTIME st;
	::GetLocalTime(&st);
	if (!value || !*value)
		return st;

	int nums[3] = { 0, 0, 0 };
	int n = 0;
	const wchar_t* p = value;
	while (*p && n < 3) {
		if (*p >= L'0' && *p <= L'9') {
			int v = 0;
			while (*p >= L'0' && *p <= L'9') {
				v = v * 10 + (*p - L'0');
				p++;
			}
			nums[n++] = v;
		} else {
			p++;
		}
	}
	if (n < 3)
		return st;

	int order[3] = { 0, 1, 2 };
	int k = 0;
	for (int i = 0; i < fmt.GetLength() && k < 3; i++) {
		wchar_t c = fmt[i];
		if (c == L'y') order[k++] = 0;
		else if (c == L'm') order[k++] = 1;
		else if (c == L'd') order[k++] = 2;
	}
	int year = 0, month = 0, day = 0;
	for (int i = 0; i < 3; i++) {
		int v = nums[i];
		if (order[i] == 0) year = (v < 100) ? 2000 + v : v;
		else if (order[i] == 1) month = v;
		else day = v;
	}
	if (year >= 1900 && year <= 2100) st.wYear = (WORD)year;
	if (month >= 1 && month <= 12) st.wMonth = (WORD)month;
	if (day >= 1 && day <= 31) st.wDay = (WORD)day;
	return st;
}

class CAmdEdt_DatePickerWnd : public CWnd
{
public:
	CAmdEdt_DatePickerWnd()
		: m_pfnPicked(NULL), m_pCtx(NULL), m_bClosing(FALSE), m_bActive(FALSE)
	{
		::ZeroMemory(&m_stInit, sizeof(m_stInit));
	}
	void SetCallback(void (*pfn)(void*, const SYSTEMTIME&), void* ctx)
	{
		m_pfnPicked = pfn;
		m_pCtx = ctx;
	}
	BOOL Create(CWnd* pOwner, CPoint ptScreen, const SYSTEMTIME& init);

	virtual void PostNcDestroy() { delete this; }
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnSelect(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()

private:
	void PickAndClose();

	CMonthCalCtrl m_cal;
	void (*m_pfnPicked)(void*, const SYSTEMTIME&);
	void* m_pCtx;
	SYSTEMTIME m_stInit;
	CPoint m_ptScreen;
	BOOL m_bClosing;
	BOOL m_bActive;
};

BEGIN_MESSAGE_MAP(CAmdEdt_DatePickerWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_ACTIVATE()
	ON_NOTIFY(MCN_SELECT, 1, &CAmdEdt_DatePickerWnd::OnSelect)
END_MESSAGE_MAP()

BOOL CAmdEdt_DatePickerWnd::Create(CWnd* pOwner, CPoint ptScreen, const SYSTEMTIME& init)
{
	m_stInit = init;
	m_ptScreen = ptScreen;
	LPCTSTR cls = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
		::LoadCursor(NULL, IDC_ARROW), (HBRUSH)::GetStockObject(WHITE_BRUSH), NULL);
	return CreateEx(WS_EX_TOOLWINDOW, cls, _T(""), WS_POPUP | WS_BORDER | WS_VISIBLE,
		CRect(ptScreen.x, ptScreen.y, ptScreen.x + 260, ptScreen.y + 220), pOwner, 0);
}

int CAmdEdt_DatePickerWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rc;
	GetClientRect(&rc);
	if (!m_cal.Create(WS_CHILD | WS_VISIBLE | MCS_NOTODAY, rc, this, 1))
		return -1;
	_FormLog("[form] picker created");
	if (m_stInit.wYear)
		m_cal.SetCurSel(&m_stInit);

	m_cal.SizeMinReq();
	CRect rcCal;
	m_cal.GetWindowRect(&rcCal);
	int w = rcCal.Width(), h = rcCal.Height();
	if (w < 100 || h < 100) {
		
		w = 240;
		h = 200;
	}

	int x = m_ptScreen.x, y = m_ptScreen.y + 4;
	MONITORINFO mi;
	mi.cbSize = sizeof(mi);
	HMONITOR hMon = ::MonitorFromPoint(m_ptScreen, MONITOR_DEFAULTTONEAREST);
	if (::GetMonitorInfo(hMon, &mi)) {
		if (x + w > mi.rcWork.right) x = mi.rcWork.right - w;
		if (y + h > mi.rcWork.bottom) y = m_ptScreen.y - h - 4;
		if (x < mi.rcWork.left) x = mi.rcWork.left;
		if (y < mi.rcWork.top) y = mi.rcWork.top;
	}
	SetWindowPos(NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
	m_cal.MoveWindow(0, 0, w, h);
	m_cal.SetFocus();
	return 0;
}

void CAmdEdt_DatePickerWnd::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CWnd::OnActivate(nState, pWndOther, bMinimized);
	if (nState == WA_ACTIVE || nState == WA_CLICKACTIVE) {
		m_bActive = TRUE;
		_FormLog("[form] picker active");
		return;
	}
	
	if (m_bActive && !m_bClosing) {
		_FormLog("[form] picker close inactive");
		m_bClosing = TRUE;
		DestroyWindow();
	}
}

BOOL CAmdEdt_DatePickerWnd::PreTranslateMessage(MSG* pMsg)
{
	
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_ESCAPE) {
			m_bClosing = TRUE;
			DestroyWindow();
			return TRUE;
		}
		if (pMsg->wParam == VK_RETURN) {
			PickAndClose();
			return TRUE;
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}

void CAmdEdt_DatePickerWnd::OnSelect(NMHDR* , LRESULT* pResult)
{
	PickAndClose();
	if (pResult)
		*pResult = 0;
}

void CAmdEdt_DatePickerWnd::PickAndClose()
{
	if (m_bClosing)
		return;
	SYSTEMTIME st;
	m_cal.GetCurSel(&st);
	if (m_pfnPicked)
		m_pfnPicked(m_pCtx, st);
	m_bClosing = TRUE;
	DestroyWindow();
}

IPDF_FormFill* CAmdEdt_PDFView::GetOrCreateFormFill()
{
	if (m_pFormFill)
		return m_pFormFill;
	CAmindPDFDoc* pDoc = GetAmdEdtDoc();
	if (!pDoc)
		return NULL;
	IPDF_Document* pPDDoc = pDoc->GetPDDoc();
	if (!pPDDoc)
		return NULL;

	PDSDK_FORMFILLINFO info;
	::memset(&info, 0, sizeof(info));
	info.version = 1;
	info.pUserData = this;
	info.Invalidate = _FormOnInvalidate;
	info.OnChange = _FormOnChange;
	info.SetCursor = _FormOnSetCursor;
	info.GetLocalTime = _FormOnGetLocalTime;
	m_pFormFill = PDSDK_NewFormFillEnvironment(pPDDoc, &info);
	if (m_pFormFill) {
		
		
		
		unsigned int clrForm = PDSDK_RGB(184, 212, 240);
		m_pFormFill->SetHighlightColor(PDSDK_FORMFIELD_TEXTFIELD, clrForm);
		m_pFormFill->SetHighlightColor(PDSDK_FORMFIELD_CHECKBOX, clrForm);
		m_pFormFill->SetHighlightColor(PDSDK_FORMFIELD_RADIOBUTTON, clrForm);
		m_pFormFill->SetHighlightColor(PDSDK_FORMFIELD_COMBOBOX, clrForm);
		m_pFormFill->SetHighlightColor(PDSDK_FORMFIELD_LISTBOX, clrForm);
		m_pFormFill->SetHighlightAlpha(150);
	}
	{
		char msg[128];
		sprintf_s(msg, "[form] create env=%p doc=%p", (void*)m_pFormFill, (void*)pPDDoc);
		_FormLog(msg);
	}
	return m_pFormFill;
}

void CAmdEdt_PDFView::ReleaseFormFill()
{
	if (m_pFormFill) {
		m_pFormFill->Release();
		m_pFormFill = NULL;
	}
	m_pFormPage = NULL;
	m_bFormEditing = FALSE;
	m_bDocHasFormFields = FALSE;
	m_bFormFieldsChecked = FALSE;
	m_pFormDatePage = NULL;
}

void CAmdEdt_PDFView::NotifyPageLoaded(IPDF_Page* pPage)
{
	if (!pPage)
		return;
	IPDF_FormFill* pFormFill = GetOrCreateFormFill();
	if (!pFormFill)
		return;
	if (!m_bFormFieldsChecked) {
		
		m_bDocHasFormFields = pFormFill->CountFormFields() > 0;
		m_bFormFieldsChecked = TRUE;
		char msg[128];
		sprintf_s(msg, "[form] page loaded, fields=%d", pFormFill->CountFormFields());
		_FormLog(msg);
	}
	pFormFill->OnAfterLoadPage(pPage);
}

void CAmdEdt_PDFView::NotifyPageClosing(IPDF_Page* pPage)
{
	
	
	AmdMeasureBar_Hide();
	if (!pPage)
		return;
	if (m_pFormPage == pPage) {
		m_pFormPage = NULL;
		m_bFormEditing = FALSE;
	}
	if (m_pFormDatePage == pPage)
		m_pFormDatePage = NULL;
	if (m_pFormFill)
		m_pFormFill->OnBeforeClosePage(pPage);
}

void CAmdEdt_PDFView::DrawFormFields(IPDF_DIBitmap* pBmp)
{
	if (!m_pFormFill || !pBmp || !m_pViewer)
		return;
	{
		static int s_nDrawLog = 0;
		if (s_nDrawLog < 6) {
			char msg[96];
			sprintf_s(msg, "[form] DrawFields pass %d", s_nDrawLog);
			_FormLog(msg);
			s_nDrawLog++;
		}
	}
	int nRotate = GetRotate();
	int nViews = m_arrPageViews.GetSize();
	for (int i = 0; i < nViews; i++) {
		CAmdEdt_PageViewImpl* pPageView = m_arrPageViews[i];
		if (!pPageView || !pPageView->IsVisible())
			continue;
		IPDF_Page* pPage = pPageView->GetPDPage();
		if (!pPage)
			continue;
		
		PDSDK_Rect rc = m_pViewer->GetPageRectInCanvas(i);
		m_pFormFill->DrawFields(pPage, pBmp, rc.left, rc.top,
			rc.right - rc.left, rc.bottom - rc.top, nRotate);
	}
}

BOOL CAmdEdt_PDFView::HandleFormMouseDown(CAmdEdt_PageViewImpl* pPageView, CPoint point, UINT nFlags)
{
	if (!pPageView)
		return FALSE;
	IPDF_Page* pPage = pPageView->GetPDPage();
	if (!pPage)
		return FALSE;
	
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool && pCurTool->GetName() != TNAME_HAND)
		return FALSE;
	if (!m_bDocHasFormFields) {
		char msg[128];
		sprintf_s(msg, "[form] click ignored: hasFields=%d checked=%d",
			m_bDocHasFormFields ? 1 : 0, m_bFormFieldsChecked ? 1 : 0);
		_FormLog(msg);
		return FALSE;
	}
	IPDF_FormFill* pFormFill = GetOrCreateFormFill();
	if (!pFormFill)
		return FALSE;

	PDSDK_FloatPoint pt_doc;
	pPageView->ViewToPDF(point, pt_doc);
	int nFieldType = pFormFill->HasFormFieldAtPoint(pPage, pt_doc.x, pt_doc.y);
	{
		char msg[160];
		sprintf_s(msg, "[form] click client=%d,%d pdf=%.1f,%.1f fields=%d type=%d",
			point.x, point.y, pt_doc.x, pt_doc.y, m_bDocHasFormFields ? 1 : 0, nFieldType);
		_FormLog(msg);
	}
	
	
	
	if (m_bFormEditing && m_pFormPage == pPage) {
		int nMod = _FormModifiers(nFlags);
		pFormFill->OnMouseMove(pPage, nMod, pt_doc.x, pt_doc.y);
		int nRet = pFormFill->OnLButtonDown(pPage, nMod, pt_doc.x, pt_doc.y);
		BOOL bLostFocus = FALSE;
		if (!pFormFill->HasFocusedField()) {
			m_bFormEditing = FALSE;
			m_pFormPage = NULL;
			bLostFocus = TRUE;
		}
		if (nRet) {
			Invalidate(FALSE);
			return TRUE;
		}
		
		if (bLostFocus)
			Invalidate(FALSE);
		return FALSE;
	}

	if (nFieldType < 0)
		return FALSE;

	
	{
		wchar_t fmtBuf[64] = { 0 };
		wchar_t valBuf[256] = { 0 };
		int nDate = pFormFill->GetDateFieldInfo(pPage, pt_doc.x, pt_doc.y,
			fmtBuf, 64, valBuf, 256);
		{
			char msg[160];
			sprintf_s(msg, "[form] dateInfo=%d fmt=%ls", nDate, fmtBuf);
			_FormLog(msg);
		}
		if (nDate == 1) {
			ShowFormDatePicker(pPageView, point, fmtBuf, valBuf);
			return TRUE;
		}
	}
	
	
	
	int nMod = _FormModifiers(nFlags);
	pFormFill->OnMouseMove(pPage, nMod, pt_doc.x, pt_doc.y);
	int nRet = pFormFill->OnLButtonDown(pPage, nMod, pt_doc.x, pt_doc.y);
	{
		char msg[96];
		sprintf_s(msg, "[form] OnLButtonDown ret=%d", nRet);
		_FormLog(msg);
	}
	if (nRet) {
		m_bFormEditing = TRUE;
		m_pFormPage = pPage;
		SetFocus();
		Invalidate(FALSE);
		return TRUE;
	}
	return FALSE;
}

BOOL CAmdEdt_PDFView::HandleFormMouseUp(CPoint point, UINT nFlags)
{
	if (!m_bFormEditing || !m_pFormFill || !m_pFormPage)
		return FALSE;
	
	CAmdEdt_PageViewImpl* pPageView = NULL;
	int nViews = m_arrPageViews.GetSize();
	for (int i = 0; i < nViews; i++) {
		CAmdEdt_PageViewImpl* pView = m_arrPageViews[i];
		if (pView && pView->GetPDPage() == m_pFormPage) {
			pPageView = pView;
			break;
		}
	}
	if (!pPageView)
		return FALSE;
	PDSDK_FloatPoint pt_doc;
	pPageView->ViewToPDF(point, pt_doc);
	m_pFormFill->OnLButtonUp(m_pFormPage, _FormModifiers(nFlags), pt_doc.x, pt_doc.y);
	Invalidate(FALSE);
	return TRUE;
}

static void _FormDatePickedCb(void* ctx, const SYSTEMTIME& st)
{
	CAmdEdt_PDFView* pView = (CAmdEdt_PDFView*)ctx;
	if (pView)
		pView->OnFormDatePicked(st);
}

void CAmdEdt_PDFView::ShowFormDatePicker(CAmdEdt_PageViewImpl* pPageView, CPoint clientPt,
	const wchar_t* format, const wchar_t* value)
{
	if (!pPageView || !pPageView->GetPDPage())
		return;
	m_pFormDatePage = pPageView->GetPDPage();
	pPageView->ViewToPDF(clientPt, m_ptFormDate);
	m_csFormDateFormat = (format && format[0]) ? CString(format) : CString(L"yy/m/d");

	CPoint screen = clientPt;
	ClientToScreen(&screen);
	SYSTEMTIME init = _ParseFormDate(value, m_csFormDateFormat);
	_FormLog("[form] show picker");
	CAmdEdt_DatePickerWnd* pWnd = new CAmdEdt_DatePickerWnd();
	pWnd->SetCallback(_FormDatePickedCb, this);
	if (!pWnd->Create(this, screen, init)) {
		_FormLog("[form] show picker: Create failed");
		delete pWnd;
	}
}

void CAmdEdt_PDFView::OnFormDatePicked(const SYSTEMTIME& st)
{
	if (!m_pFormFill || !m_pFormDatePage) {
		m_pFormDatePage = NULL;
		return;
	}
	CString value = _FormatFormDate(st, m_csFormDateFormat);
	wchar_t wval[256];
	wcsncpy_s(wval, 256, value.GetString(), _TRUNCATE);
	m_pFormFill->SetFieldValueAtPoint(m_pFormDatePage, m_ptFormDate.x, m_ptFormDate.y, wval);
	m_pFormDatePage = NULL;
	Invalidate(FALSE);
}

CAmdEdt_PDFView::~CAmdEdt_PDFView()
{
	ReleaseFormFill();
	if (m_pDesigner) {
		m_pDesigner->Release();
	}
	if (m_pRenderEventHandler) {
		delete m_pRenderEventHandler;
	}
	if (m_pCaret) {
		delete m_pCaret;
	}
	if (m_pPrintProvider) {
		delete m_pPrintProvider;
	}
}
CAmdEdt_PrintProvider* CAmdEdt_PDFView::GetPrintProvider()
{
	if (NULL == m_pPrintProvider) {
		m_pPrintProvider = new CAmdEdt_PrintProvider(this);
	}
	return m_pPrintProvider;
}
void CAmdEdt_PDFView::OnUpdateMainTools(CCmdUI *pCmdUI)
{
	if (pCmdUI->m_nID >= ID_MBTN_FILE_FILE && pCmdUI->m_nID <= ID_MBTN_HELP_HELP) {
		
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		const char* pszName = NULL;
		if (pCurTool) {
			pszName = pCurTool->GetName();
		}
		if (pCmdUI->m_nID == ID_MBTN_EDIT_EDITTEXT) {
			if (0 == strcmp(pszName, TNAME_EDITPARA)) {
				pCmdUI->SetCheck(1);
			}
		}
	}
}

void CAmdEdt_PDFView::OnSelectTextTool() {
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

void CAmdEdt_PDFView::OnTranslateMode()
{
	























}
void CAmdEdt_PDFView::OnMBtnCrossReading()
{
	OnCrossReading();
}
void CAmdEdt_PDFView::OnMBtnTrancDoc()
{
	OnTransDoc();
}

void CAmdEdt_PDFView::OnMBtnAI()
{
}

void CAmdEdt_PDFView::OnPrevPageView()
{
	m_iCurPageView--;
	if (m_iCurPageView < 0) {
		m_iCurPageView = 0;
	}
	GotoPage(m_iCurPageView);
	
}
void CAmdEdt_PDFView::OnNextPageView()
{
	m_iCurPageView++;
	if (m_iCurPageView >= m_arrPageViews.GetSize()) {
		m_iCurPageView = m_arrPageViews.GetSize() - 1;
	}
	GotoPage(m_iCurPageView);
}
LRESULT CAmdEdt_PDFView::OnGotoPageView(WPARAM wParam, LPARAM lParam)
{
	int iPage = (int)lParam;
	iPage -= 1;
	if (iPage < 0 || iPage > m_arrPageViews.GetSize()) {
		return 0L;
	}
	GotoPage(iPage);
	return 0L;
}
void CAmdEdt_PDFView::OnRotateLeft()
{
	if (m_pViewer) {
		int nRotate = m_pViewer->GetRotate();
		if (nRotate == 0) {
			nRotate = 4;
		}
		--nRotate;
		nRotate %= 4;
		m_pViewer->SetRotate(nRotate);
		
		
		
		m_nRotate = nRotate;
		GotoPage(m_iCurPageView);
	

	
	}
}
void CAmdEdt_PDFView::OnRotateRight()
{
	if (m_pViewer) {
		int nRotate = m_pViewer->GetRotate();
		if (nRotate == 3) {
			nRotate = 0;
		}
		++nRotate;
		nRotate %= 4;
		m_pViewer->SetRotate(nRotate);
		
		m_nRotate = nRotate;
		GotoPage(m_iCurPageView);
	}
}
void CAmdEdt_PDFView::OnZoomIn()
{
	float scale = m_pViewer->GetZoomFactor();
	CArray<double, double> arrScales;
	GetTemplateZoomScaleArray(arrScales);
	int nSize = arrScales.GetSize();
	ZOOMMODE zoommode;
	if (scale < arrScales[nSize - 1])
	{
		scale = GetTemplatePageScale(arrScales, zoommode, scale, PAGE_ZOOM_IN);

	
	
	
		ZoomTo(zoommode, scale, FALSE);

	}
}
void CAmdEdt_PDFView::OnHandTool() {
	theApp.SetCurTool(TNAME_HAND, TRUE);
}
void CAmdEdt_PDFView::OnUpdateHandTool(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_HAND));
	}
}
void CAmdEdt_PDFView::OnUpdateZoomOut(CCmdUI *pCmdUI)
{
	BOOL bEnable = TRUE;
	if (m_pViewer) {
		int nFactors = sizeof(g_dbScaleSize) / sizeof(double);
		float zoom = m_pViewer->GetZoomFactor();
		bEnable = (zoom > g_dbScaleSize[0]);
		
	}
	pCmdUI->Enable(bEnable);
}
void CAmdEdt_PDFView::OnUpdateZoomIn(CCmdUI *pCmdUI)
{
	BOOL bEnable = TRUE;
	if (m_pViewer) {
		int nFactors = sizeof(g_dbScaleSize) / sizeof(double);
		float zoom = m_pViewer->GetZoomFactor();
		bEnable = (zoom < g_dbScaleSize[nFactors-1]);
	}
	pCmdUI->Enable(bEnable);
}
void CAmdEdt_PDFView::OnZoomOut()
{
	float scale = m_pViewer->GetZoomFactor();
	CArray<double, double> arrScales;
	GetTemplateZoomScaleArray(arrScales);
	int nSize = arrScales.GetSize();
	ZOOMMODE zoommode;
	if (scale > arrScales[0])
	{
		scale = GetTemplatePageScale(arrScales, zoommode, scale, PAGE_ZOOM_OUT);

		
		
		
		ZoomTo(zoommode, scale, FALSE);

	}
}
void CAmdEdt_PDFView::OnActualSize()
{
	
	ZoomTo(ZOOM_MODE_ACTUAL_SIZE, 1.f);
}
void CAmdEdt_PDFView::OnFitWidth()
{
	double dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_WIDTH);
	ZoomTo(ZOOM_MODE_FIT_WIDTH, dbScale);
}
void CAmdEdt_PDFView::OnFitVisible()
{
	double dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_VISIBLE);
	ZoomTo(ZOOM_MODE_FIT_VISIBLE, dbScale);
}
void CAmdEdt_PDFView::OnFitPage()
{
	double dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_PAGE);
	ZoomTo(ZOOM_MODE_FIT_PAGE, dbScale);
}

void CAmdEdt_PDFView::SetRightView(CAmdEdt_RightPanelView* pView)
{
	m_pRightView = pView;
}
void CAmdEdt_PDFView::OnFind()
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm) {
		CString csFind = pMFrm->GetFindWhat();
		if (!csFind.IsEmpty()) {
			if (m_pRightView) {
				theApp.SetCurTool(TNAME_HAND, TRUE);
				m_pRightView->StartSearch(csFind);
				
			}
		}
	}
	ClearAllEnsureRect();
	this->Invalidate();
}
void CAmdEdt_PDFView::OnFindClose()
{
	
}

void CAmdEdt_PDFView::OnShowNavCtrlPanel()
{
	
}
void CAmdEdt_PDFView::OnShowBookmarkView()
{
	
}
void CAmdEdt_PDFView::OnNavBarNail()
{
	
}
void CAmdEdt_PDFView::OnMBtnEditPara()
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
}

void CAmdEdt_PDFView::OnUpdateMBtnEditPara(CCmdUI *pCmdUI)
{
	BOOL bCheck = FALSE;
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		bCheck = (0 == csName.Compare(TNAME_EDITPARA));
		if (bCheck) {
			BOOL bAddText = (BOOL)pCurTool->GetPrivateData();
			if (bAddText) {
				bCheck = FALSE;
			}
		}
	}
	pCmdUI->SetCheck(bCheck);
}
void CAmdEdt_PDFView::OnMBtnAddText()
{
	










	theApp.SetCurTool(TNAME_EDITPARA, FALSE);
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA csName = pTool->GetName();
		if (0 == csName.Compare(TNAME_EDITPARA)) {
			pTool->SetPrivateData((void*)1);
		}
	}
}
void CAmdEdt_PDFView::OnUpdateMBtnAddText(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA csName = pTool->GetName();
		if (0 == csName.Compare(TNAME_EDITPARA)) {
			BOOL bAddText = (BOOL)pTool->GetPrivateData();
			pCmdUI->SetCheck(bAddText);
		}
	}
}
void CAmdEdt_PDFView::OnMBtnAddImg()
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
void CAmdEdt_PDFView::OnUpdateMBtnAddImg(CCmdUI *pCmdUI)
{

}
void CAmdEdt_PDFView::OnMBtnInsertRectLink()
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
void CAmdEdt_PDFView::OnUpdateMBtnInsertRectLink(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA csName = pTool->GetName();
		pCmdUI->SetCheck(0 == csName.Compare(TNAME_RECTANGLELINK));
	}
}

void CAmdEdt_PDFView::OnNavBarClose()
{
	
}
int CAmdEdt_PDFView::GetPageViewIndex(iAmdEdt_PageView* pView)
{
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		if (pView == m_arrPageViews[i]) {
			return i;
		}
	}
	return -1;
}
BOOL CAmdEdt_PDFView::PreCreateWindow(CREATESTRUCT& cs)
{
	
	
	const BOOL bOK = CView::PreCreateWindow(cs);
	







	cs.style &= ~WS_CLIPCHILDREN;
	return bOK;
}

void CAmdEdt_PDFView::GetPageCTM(int iPage, IPDF_Matrix* pCTM, int nRoatate) {
	PDSDK_Rect rc = m_pViewer->GetPageRectInCanvas(iPage);
	IPDF_Page* pSDKPage = this->GetPageView(iPage)->GetPDPage();
	pSDKPage->GetDisplayMatrix(pCTM, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, nRoatate);

}
CAmdEdt_PageViewImpl* CAmdEdt_PDFView::GetPageView(int iPage) {
	if (m_arrPageViews.GetSize() == 0) {
		return NULL;
	}
	CAmdEdt_PageViewImpl* pPageView = m_arrPageViews[iPage];
	if (NULL == pPageView) {
		CAmindPDFDoc* pDoc = this->GetAmdEdtDoc();
		pPageView = new CAmdEdt_PageViewImpl((iAmdEdt_Document*)pDoc);
		m_arrPageViews.SetAt(iPage, pPageView);
		
	}
	if (NULL == pPageView->GetPDPage()) {
		if (this->GetAmdEdtDoc()->GetPDDoc()) {
			IPDF_Page* pPDPage = this->GetAmdEdtDoc()->GetPDDoc()->GetPage(iPage);
			pPageView->SetPDPage(pPDPage);
			NotifyPageLoaded(pPDPage);
		}

	}
	return pPageView;
}
CAmdEdt_PageViewImpl* CAmdEdt_PDFView::GetPageView(CPoint pt, BOOL bIncludMargin)
{
	int nViews = GetPageViewCount();
	for (int i = 0; i < nViews; i++) {
		CAmdEdt_PageViewImpl* pView = GetPageView(i);
		if (!pView->IsVisible())
			continue;
		PDSDK_Rect rc;
		if (bIncludMargin) {
			rc = m_pViewer->GetPageRectInCanvas(i);
		}
		else {
			rc = m_pViewer->GetPageFullRectInCanvas(i);
		}
		CRect rcPage(rc.left, rc.top, rc.right, rc.bottom);
		if (rcPage.PtInRect(pt)) {
			return pView;
		}

	}
	return NULL;
}
CAmdEdt_PageViewImpl* CAmdEdt_PDFView::FindPageView(void* page_hander)
{
	int nViews = GetPageViewCount();
	for (int i = 0; i < nViews; i++) {
		CAmdEdt_PageViewImpl* pView = GetPageView(i);
		IPDF_Page* pPage = pView->GetPDPage();
		if (pPage && pPage->GetHandler() == page_hander) {
			return pView;
		}

	}
	return NULL;
}
void CAmdEdt_PDFView::GetPageRect(iAmdEdt_PageView* pView, CRect& rect, BOOL bIncludMargin) {
	int i = GetPageViewIndex(pView);
	PDSDK_Rect rc;
	if (bIncludMargin) {
		rc = m_pViewer->GetPageRectInCanvas(i);
	}
	else {
		rc = m_pViewer->GetPageFullRectInCanvas(i);
	}
	CRect rcPage(rc.left, rc.top, rc.right, rc.bottom);
	rect = rcPage;
}

CRect CAmdEdt_PDFView::GetVisibleRect(int iPage)
{
	PDSDK_Rect rc = m_pViewer->GetPageFullRectInCanvas(iPage);
	CRect rcPage(rc.left, rc.top, rc.right, rc.bottom);
	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcInter = rcPage;
	rcInter.IntersectRect(rcPage, rcClient);
	return rcInter;
}
PDSDK_FloatRect CAmdEdt_PDFView::GetVisiblePDFRect(int iPage)
{
	CRect rcVis = GetVisibleRect(iPage);
	PDSDK_FloatRect rc(rcVis.left, rcVis.bottom, rcVis.right, rcVis.top);
	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	this->GetPageCTM(iPage, pCTM, m_nRotate);
	pCTM->TransformRect(&rc);
	rc.Normalize();
	pCTM->Release();
	return rc;
}
void CAmdEdt_PDFView::ShowCaret(iAmdEdt_PageView* pPageView, const PDSDK_FloatPoint &top, const PDSDK_FloatPoint &bottom)
{
	if (!m_pCaret) {
		m_pCaret = new CAmdEdt_Caret;
	}
	m_pCaret->Show(pPageView, top, bottom);
}
void CAmdEdt_PDFView::HideCaret()
{
	if (m_pCaret) {
		m_pCaret->Hide();
		delete m_pCaret;
		m_pCaret = NULL;
	}

}
int CAmdEdt_PDFView::GetLayoutShowMode(int& nFacingCount)
{
	if (m_pViewer) {
		int nMode = PDF_ZOOMEMODE_NONE;
		int nFacing = 0;
		m_pViewer->GetShowMode(&nMode, &nFacing);
		nFacingCount = nFacing;
		return nMode;
	}
	return PDF_ZOOMEMODE_NONE;
}
void CAmdEdt_PDFView::SetLayoutSHowMode(int nMode, int nFacingCount) {
	if (m_pViewer) {
		int iOldCurPage = m_iCurPageView;
		m_pViewer->SetShowMode(nMode, nFacingCount);
		this->GotoPage(iOldCurPage, 0, 0);
	}
}
void CAmdEdt_PDFView::ChangeShowMode(int nMode, int nFacingCount)
{
	int nSavePage = -1;;
	float fSaveTop = 0.0;
	float fSaveLeft = 0.0;
	BOOL bFace = FALSE;
	int  nShowMode = 0;
	float dScale = 0.0;
	int zoomToMode = 0;
	BOOL bCoverPage = FALSE;
	int iPage = GetCurPageView();
	GetCurPageStates(iPage, dScale, fSaveLeft, fSaveTop, bCoverPage);
	m_pViewer->SetShowMode(nMode, nFacingCount);
	if (nFacingCount > 1) {
		m_pViewer->ZoomTo(PDF_ZOOMEMODE_FIT_WIDTH);
	}
	GotoPage(iPage, fSaveLeft, fSaveTop);
}
BOOL CAmdEdt_PDFView::IsCoverPage()
{
	if (m_pViewer) {
		return m_pViewer->IsCoverPage();
	}
	return FALSE;
}
void CAmdEdt_PDFView::SetCoverPage(BOOL bCover)
{
	if (m_pViewer) {
		m_pViewer->SetCoverPage(bCover);
	}
}

void CAmdEdt_PDFView::GetCurPageStates(int& iCurPage, float& zoom_factor, float& xStart, float& yStart, BOOL& bCoverPage)
{
	iCurPage = m_iCurPageView;
	GetPageStates(iCurPage, zoom_factor, xStart, yStart, bCoverPage);
}
void CAmdEdt_PDFView::GetPageStates(int iPgae, float& zoom_factor, float& xStart, float& yStart, BOOL& bCoverPage)
{
	zoom_factor = m_pViewer->GetZoomFactor();
	CRect rcPage;
	this->GetPageView(iPgae)->GetPageRect(rcPage, FALSE);
	CRect rcClient;
	this->GetClientRect(rcClient);
	CRect rcInter;
	rcInter.IntersectRect(rcClient, rcPage);

	PDSDK_FloatRect rc(0, 0, 0, 0);
	this->GetPageView(iPgae)->ViewToPDF(rcInter, rc);
	rc.Normalize();
	xStart = rc.left;
	yStart = rc.top;
	bCoverPage = IsCoverPage();
}

static void _DrawDragingRect(CDC* pDC, CRect& rect, int line_width, COLORREF clr) {

	CPen pen;
	pen.CreatePen(PS_SOLID, line_width, clr);
	CPen* pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(rect.left, rect.top);
	pDC->LineTo(rect.left, rect.bottom);
	pDC->LineTo(rect.right, rect.bottom);
	pDC->LineTo(rect.right, rect.top);
	pDC->LineTo(rect.left, rect.top);

	CRect rcInner = rect;
	
	PDSDK_PATHPOINT pts[5] = { {rcInner.left, rcInner.top, PDSDK_PT_MOVETO},{rcInner.right, rcInner.top, PDSDK_PT_LINETO},
							{rcInner.right, rcInner.bottom, PDSDK_PT_LINETO},{rcInner.left, rcInner.bottom, PDSDK_PT_LINETO},{rcInner.left, rcInner.top, PDSDK_PT_LINETO} };

	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());
	pWinDC->DrawPath(pts, 5, line_width, 0, COLOR_ARGB_MAKE(90, 0, 0, 255), PDSDK_FILL_ALTERNATE);

	pWinDC->Release();
	pDC->SelectObject(pOldPen);
	pen.DeleteObject();
}

static void _DrawRgn(CDC* pDC, CRgn* rgn)
{
	CRect rc(0, 0, 0, 0);
	rgn->GetRgnBox(rc);
	if (rc.IsRectNull()) {
		return;
	}
	CDC   memdc;
	CBitmap bmp, *pOldBitmap;
	memdc.CreateCompatibleDC(pDC);

	bmp.CreateCompatibleBitmap(pDC, rc.Width(), rc.Height());
	pOldBitmap = memdc.SelectObject(&bmp);
	pDC->SelectClipRgn(rgn);
	BLENDFUNCTION bf;
	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.SourceConstantAlpha = 0x4f; 
	bf.AlphaFormat = 0;
	memdc.FillSolidRect(0, 0, rc.Width(), rc.Height(), RGB(0, 100, 150)); 
	BOOL ret = AlphaBlend(pDC->GetSafeHdc(), rc.left, rc.top, rc.Width(), rc.Height(), memdc.GetSafeHdc(), 0, 0, rc.Width(), rc.Height(), bf);
	memdc.SelectObject(pOldBitmap);
	bmp.DeleteObject();
	memdc.DeleteDC();
	pDC->SelectClipRgn(NULL, RGN_COPY);
}
static void _RenderProgBmp(CDC* pDC, const CRect& rcArea, int iPage, int nAngle, int width, int height) {
	










	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	PointF center;
	center.X = rcArea.left + rcArea.Width() / 2;
	center.Y = rcArea.top + rcArea.Height() / 2;
	int nRadius = rcArea.Width() / 2;
	
	Pen penGray(CSkinMgr::Get()->m_clrAiUploadDlgProgBg, 6);
	g.DrawEllipse(&penGray,
		center.X - nRadius,
		center.Y - nRadius,
		nRadius * 2.0f,
		nRadius * 2.0f);

	
	Pen penDark(CSkinMgr::Get()->m_clrAiUploadDlgProgHilight, 6);
	g.DrawArc(&penDark,
		center.X - nRadius,
		center.Y - nRadius,
		nRadius * 2.0f,
		nRadius * 2.0f,
		(float)nAngle,
		180.0f);   
}
void CAmdEdt_PDFView::OnDraw(CDC* pDC)
{
	CAmindPDFDoc* pDoc = GetAmdEdtDoc();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;


	CRect rect;
	this->GetClientRect(rect);
	if (rect.IsRectEmpty() || !m_bHasRenderData) {
		return;
	}
	if (!::IsWindow(m_hWnd)) return;
	

	IPDF_DIBitmap* pBmp = m_pViewer->GetDisplayBitmap(1);
	if (pBmp){
		
		CDC dcMem;
		if (!dcMem.CreateCompatibleDC(pDC)) {
			return;
		}
		CBitmap memBmp;
		if (!memBmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height())) {
			return;
		}
		CBitmap* pOldBmp = (CBitmap*)dcMem.SelectObject(&memBmp);
		
		CRect rectClipBox;
		::GetClipBox(pDC->GetSafeHdc(), &rectClipBox);
		if (rectClipBox.IsRectEmpty()){
			dcMem.SelectObject(pOldBmp);
			memBmp.DeleteObject();
			dcMem.DeleteDC();
			return;
		}
		dcMem.IntersectClipRect(rectClipBox.left, rectClipBox.top, rectClipBox.right, rectClipBox.bottom);
		


		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC) {
			pWinDC->Attach(dcMem.GetSafeHdc());
			
			
			IPDF_DIBitmap* pFormBmp = NULL;
			if (m_pFormFill && m_bDocHasFormFields) {
				pFormBmp = pBmp->Clone();
				if (pFormBmp)
					DrawFormFields(pFormBmp);
			}
			pWinDC->SetDIBits(pFormBmp ? pFormBmp : pBmp, 0, 0);
			if (pFormBmp)
				pFormBmp->Release();
		}

		CAmindPDFDoc* pAmindDoc = (CAmindPDFDoc*)GetAmdEdtDoc();
		int nOpenFlag = pAmindDoc->GetOpenMemFlags();
		int nPages = m_arrPageViews.GetSize();
		if (nOpenFlag == OPEN_MEMDOC_FLAG_TRANSDOC_ONLY
			|| nOpenFlag == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS) {
			

			
			for (int i = 0; i < nPages; i++) {
				CAmdEdt_PageViewImpl* pView = m_arrPageViews[i];
				if (pView->IsVisible() && pView->NeedShowBlank()) {
					CRect rcPage;
					pView->GetPageRect(rcPage, TRUE);
					dcMem.FillSolidRect(rcPage, RGB(240, 240, 240));
					

					CPoint ptCenter;
					ptCenter.x = rcPage.left + rcPage.Width() / 2;
					ptCenter.y = rcPage.top + rcPage.Height() / 2;
					int nBmpWidth = 46;
					CRect rcProg(ptCenter.x - nBmpWidth / 2, ptCenter.y - nBmpWidth / 2, ptCenter.x + nBmpWidth / 2, ptCenter.y + nBmpWidth / 2);
					if (rect.PtInRect(ptCenter)) {
					
					
						_RenderProgBmp(&dcMem, rcProg, 0, m_nProgAngle, nBmpWidth, nBmpWidth);

						if (m_iTransFailedStart >= 0 && m_iTransFailedStart == i) {
							dcMem.FillSolidRect(rcPage, RGB(255, 255, 255));
							Gdiplus::Graphics g(dcMem.GetSafeHdc());
							g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

							CRect rcErro = rect;
							rcErro.top = rcProg.bottom + 12;
							rcErro.bottom = rcErro.top + 16;
							RectF rf; rf.X = rcErro.left; rf.Width = rect.Width(); rf.Y = rcErro.top; rf.Height = rect.Height();
							CString csErro = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TRANSLATED_FAIL);
							CSkinMgr::DrawText(g, csErro, rf, TRUE, FALSE, TRUE, CSkinMgr::Get()->m_clrText61, CSkinMgr::Get()->m_csFontMain,
								14 * 0.75f, FontStyleRegular);
						}
					}
				}
			}
		}
		else {
			
			
			
			

			DrawTextSelection(&dcMem, TRUE);

			int nPages = m_arrPageViews.GetSize();
			for (int i = 0; i < nPages; i++) {
				CAmdEdt_PageViewImpl* pView = m_arrPageViews[i];
				if (pView->IsVisible()) {
					pView->DisplayAnnots(&dcMem, 0);


					
					IPDF_PageObject* pCurObj = pView->GetCurMouseOveringObj();
					if (pCurObj) {
						int nObjType = pCurObj->GetImageObject() ? PAGEOBJ_IMAGE : PAGEOBJ_PATH;
						iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandlerByObjType(nObjType);
						if (pObjHandler) {
							pObjHandler->Object_OnDraw(pCurObj, pView, &dcMem);
						}
					}
					int nSelObjs = pView->GetDocument()->GetSelectionCount();
					for (int j = 0; j < nSelObjs; j++) {
						iAmdEdt_HandlerParam* pParam = pView->GetDocument()->GetSelection(j);
						if (pParam && pParam->GetPageView() == pView) {

							if (0 == pParam->GetSelectionType().CompareNoCase("ImgObj")
								|| 0 == pParam->GetSelectionType().CompareNoCase("PathObj")) {
								iAmdEdt_ObjectHandler* pObjHandler = theApp.GetObjHandler(pParam);
								if (pObjHandler) {
									pObjHandler->Object_OnDraw((IPDF_PageObject*)pParam->GetPrivate(), pView, &dcMem);
								}
							}
						}
					}

					
					PDSDK_FloatRect rcEnsure;
					pView->GetEnuserRect(rcEnsure);
					if (rcEnsure.Width() != 0 && rcEnsure.Height() != 0) {
						CRect rcWin;
						pView->PDFToView(rcEnsure, rcWin);
						CRgn rgn;
						rgn.CreateRectRgnIndirect(rcWin);
						_DrawRgn(&dcMem, &rgn);
						rgn.DeleteObject();
					}

				}
			}

			




			{
				iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
				if (pCurTool) {
					pCurTool->OnDraw(GetPageView(m_iCurPageView), dcMem.GetSafeHdc());
				}
			}

			
			if (m_pCaret) {
				m_pCaret->Draw(dcMem.GetSafeHdc());
			}
			if (!m_rcCurDragPopup.IsRectEmpty()) {
				_DrawDragingRect(&dcMem, m_rcCurDragPopup, m_nDragPopupLineWidth, m_clrDragPopup);
			}

		}
		
		
		
		
		{
			Gdiplus::Graphics gBar(dcMem.GetSafeHdc());
			softshadow::DrawViewBarShadows(gBar, GetSafeHwnd());
		}
		
		if (m_pVScrollBar) {
			m_pVScrollBar->Draw(&dcMem);
		}
		if (m_pHScrollBar) {
			m_pHScrollBar->Draw(&dcMem);
		}
		









		











		{
			HWND hChild = ::GetWindow(GetSafeHwnd(), GW_CHILD);
			while (hChild != NULL) {
				const LONG nEx = ::GetWindowLong(hChild, GWL_EXSTYLE);
				if ((nEx & WS_EX_LAYERED) == 0 && ::IsWindowVisible(hChild)) {
					CRect rcChild;
					::GetWindowRect(hChild, &rcChild);
					ScreenToClient(&rcChild);
					








					HRGN hRgn = ::CreateRectRgn(0, 0, 0, 0);
					const int nType = (hRgn != NULL) ? ::GetWindowRgn(hChild, hRgn) : ERROR;
					if (nType != ERROR && nType != NULLREGION) {
						::OffsetRgn(hRgn, rcChild.left, rcChild.top);
						::ExtSelectClipRgn(pDC->GetSafeHdc(), hRgn, RGN_DIFF);
						::DeleteObject(hRgn);
					}
					else {
						if (hRgn != NULL) {
							::DeleteObject(hRgn);
						}
						pDC->ExcludeClipRect(&rcChild);
					}
				}
				hChild = ::GetWindow(hChild, GW_HWNDNEXT);
			}
		}
		pDC->BitBlt(rectClipBox.left, rectClipBox.top, rectClipBox.Width(), rectClipBox.Height(), &dcMem, rectClipBox.left, rectClipBox.top, SRCCOPY);
	
	
		if (pOldBmp) {
			dcMem.SelectObject(pOldBmp);
		}
		memBmp.DeleteObject();
		dcMem.DeleteDC();

		if (pWinDC) {
			pWinDC->Release();
		}
		
		for (int i = 0; i < nPages; i++) {
			CAmdEdt_PageViewImpl* pView = m_arrPageViews[i];
	
				pView->RePositionPopups();
	
		}
	}
	
	PostMessage(MSG_FINISH_RENDERING, 0, 0);
}
void CAmdEdt_PDFView::DrawPopupDragingState(const CRect& rcOld, const CRect& rcCur, int line_width, COLORREF clr)
{
	m_nDragPopupLineWidth = line_width;
	m_clrDragPopup = clr;
	m_rcCurDragPopup = rcCur;
	CRect rcInv;
	rcInv.UnionRect(rcOld, rcCur);
	if (!rcInv.IsRectEmpty()) {
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv, FALSE);
	}

}
void CAmdEdt_PDFView::DrawTextSelection(CDC* pDC, BOOL bSelOnly) {
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		CAmdEdt_PageViewImpl* pView = m_arrPageViews[i];
		if (pView->IsVisible()) {
			CRgn oldRgn;
			oldRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
			CRgn curRgn;
			curRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
			if (pView->GetTextSelRgn(oldRgn, curRgn)) {
				if (bSelOnly) {
					_DrawRgn(pDC, &curRgn);
					continue;
				}


				CRgn drawRgn, cleanRgn;
				drawRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));
				cleanRgn.CreateRectRgnIndirect(CRect(0, 0, 0, 0));

				
				drawRgn.CombineRgn(&curRgn, &oldRgn, RGN_DIFF);
				cleanRgn.CombineRgn(&oldRgn, &curRgn, RGN_DIFF);

				CRect rcRgn;
				drawRgn.GetRgnBox(rcRgn);
				if (!rcRgn.IsRectEmpty()) {
					_DrawRgn(pDC, &drawRgn);
				}
				
				
				
				
				



				if (drawRgn.m_hObject) {
					drawRgn.DeleteObject();
				}
				if (cleanRgn.m_hObject) {
					cleanRgn.DeleteObject();
				}
			}

			if (oldRgn.m_hObject) {
				oldRgn.DeleteObject();
			}
			if (curRgn.m_hObject) {
				curRgn.DeleteObject();
			}

		}
	}
}

void CAmdEdt_PDFView::ShowNavPanel(BOOL bShow) {
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->ShowNavPanel(bShow);
		}
	}
}
int CAmdEdt_PDFView::AddBookmark(int iPage, const CString& csTitle, float x, float y, float z)
{
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			return pShowView->AddBookmark(iPage, csTitle, x, y, z);
		}
	}
	return 0;
}

BOOL CAmdEdt_PDFView::IsNavPanelRendering() {
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			return pShowView->IsNavPanelRendering();
		}
	}
	return FALSE;
}

void CAmdEdt_PDFView::ShowRightPanel(BOOL bShow, int nType, iAmdEdt_PageView* pPageView, iAmdEdt_Tool* pTool)
{
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->ShowRightPanel(bShow, nType, pPageView, pTool);
		}
	}
}
BOOL CAmdEdt_PDFView::RightPanelIsVisible(int nType)
{
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			return pShowView->RightPanelIsVisible(nType);
		}
	}
	return FALSE;
}
void CAmdEdt_PDFView::SetWindowFocus() {
	this->SetFocus();
}
void CAmdEdt_PDFView::SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw)
{
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->SetDemoImgObj(pPageView, pPageObj, bReDraw);
		}
	}
}
void CAmdEdt_PDFView::SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw)
{
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->SetDemoAnnot(pPageView, pAnnot, bReDraw);
		}
	}
}
void CAmdEdt_PDFView::DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc)
{
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->DoTranslate(pPageView, csSrc);
		}
	}
}
void CAmdEdt_PDFView::OnContextMenu(CWnd* , CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}




#ifdef _DEBUG
void CAmdEdt_PDFView::AssertValid() const
{
	CView::AssertValid();
}

void CAmdEdt_PDFView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}







#endif 

void CAmdEdt_PDFView::ReOpenPDF()
{
	if (m_pDesigner) {
		m_pDesigner->Release();
		m_pDesigner = NULL;
	}

	float old_zoom = m_pViewer->GetZoomFactor();
	int nZoomMode = m_pViewer->GetZoomMode();
	int nOldPosY = m_pViewer->GetCurScrollPosY();
	int nOldPosX = m_pViewer->GetCurScrollPosX();
	ReloadPages();
	
	
	
	KillTimer(PROGRASIVERENDERTIMER);
	KillTimer(ADDVIEWRECODETIMER);
	KillTimer(TIMER_CARET);
	KillTimer(TIMER_DRAW_PROG);
	KillTimer(TIMER_FT_CARET);
	m_bProgressiveRendering = FALSE;
	m_bCanRecord = FALSE;
	delete m_pRenderEventHandler;
	delete m_pViewer;

	
	m_pRenderEventHandler = new CRenderEventHandler(this);
	m_pViewer = PDSDK_NewViewer();
	m_pViewer->Create(m_pRenderEventHandler, LAYOUT_VIEWER_VIEWMODE);
	CRect rcClient;
	this->GetClientRect(&rcClient);
	m_pViewer->SetSize(rcClient.Width(), rcClient.Height());
	
	CDC* pDC = this->GetDC();
	int logx = pDC->GetDeviceCaps(LOGPIXELSX);
	int logy = pDC->GetDeviceCaps(LOGPIXELSY);
	this->ReleaseDC(pDC);
	Viewer_LayoutInfo layout;
	layout.facing_count = 1;
	layout.is_coverpage = 0;
	layout.reverse_pages = 0;
	layout.rotate = m_nRotate;   
	layout.show_annot = 0;
	layout.show_mode = PDF_SHOWMODE_CONTINUOUS;
	layout.zoom_factor = old_zoom;
	layout.zoom_mode = PDF_ZOOMEMODE_NONE;

	layout.border_h = 0;
	layout.border_v = 0;
	layout.margin_h = 8;
	
	layout.margin_top = 8;
	layout.margin_bottom = 8;
	layout.page_space = 0;
	if (m_pMainToolBar) {
		CRect rcBar;
		m_pMainToolBar->GetWindowRect(rcBar);
		int margin_v = 6;
		layout.margin_top = rcBar.Height() + 2 * margin_v;
	}
	m_pViewer->InitLayout(logx, logy, &layout);

	
	
	
	
	this->GotoPage(m_iCurPageView, 0);
	m_pViewer->ScrollToPosX(nOldPosX);
	m_pViewer->ScrollToPosY(nOldPosY);
	m_pViewer->ZoomTo(nZoomMode);
	this->Invalidate();
}


static UINT _TransDocThreadProc(LPVOID param) {
	CAmdEdt_PDFView* p = (CAmdEdt_PDFView*)param;
	p->TransDoc();
	return 0L;
}
void CAmdEdt_PDFView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	theApp.RegisterPPOEvent(this);
	theApp.RegisterMainToolGroupEvent(this);
	IPDF_Document* pPDDoc = this->GetAmdEdtDoc()->GetPDDoc();
	if (!pPDDoc) {
		return;
	}
	CreateMainToolbar();

	
	int nPages = pPDDoc->GetPageCount();
	CAmindPDFDoc* pDoc = this->GetAmdEdtDoc();
	int nOpenFlags = pDoc->GetOpenMemFlags();
	for (int i = 0; i < nPages; i++) {
		CAmdEdt_PageViewImpl* pPageView = new CAmdEdt_PageViewImpl((iAmdEdt_Document*)pDoc);
		pPageView->SetShowView(this);
		if (nOpenFlags == OPEN_MEMDOC_FLAG_TRANSDOC_ONLY)
		{
			pPageView->SetShowBlank(TRUE);
		}else if(nOpenFlags == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS){
			pPageView->SetShowBlank((i%2)!=0);
		}
		m_arrPageViews.Add(pPageView);
	}
	
	m_pRenderEventHandler = new CRenderEventHandler(this);
	m_pViewer = PDSDK_NewViewer();
	m_pViewer->Create(m_pRenderEventHandler, LAYOUT_VIEWER_VIEWMODE);
	CRect rcClient;
	this->GetClientRect(&rcClient);
	m_pViewer->SetSize(rcClient.Width(), rcClient.Height());
	CDC* pDC = this->GetDC();
	int logx = pDC->GetDeviceCaps(LOGPIXELSX);
	int logy = pDC->GetDeviceCaps(LOGPIXELSY);
	this->ReleaseDC(pDC);
	Viewer_LayoutInfo layout;
	layout.facing_count = 1;
	layout.is_coverpage = 0;
	layout.reverse_pages = 0;
	layout.rotate = 0;
	layout.show_annot = 0;
	layout.show_mode = PDF_SHOWMODE_CONTINUOUS;
	layout.zoom_factor = 1.0f;
	layout.zoom_mode = PDF_ZOOMEMODE_NONE;

	layout.border_h = 0;
	layout.border_v = 0;
	layout.margin_h = 8;
	
	layout.margin_top = 8;
	layout.margin_bottom = 8;
	layout.page_space = 0;
	if (m_pMainToolBar) {
		CRect rcBar;
		m_pMainToolBar->GetWindowRect(rcBar);
		int margin_v = 6;
		layout.margin_top = rcBar.Height() + 2 * margin_v;
	}
	m_pViewer->InitLayout(logx, logy, &layout);

	if (nOpenFlags == OPEN_MEMDOC_FLAG_TRANSDOC_ONLY
		|| nOpenFlags == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS) {
		m_iCurPageView = 0;
		this->GotoPage(m_iCurPageView, 0);
		m_pViewer->ZoomTo(PDF_ZOOMEMODE_FIT_PAGE);
		
		this->SetScrolls();

		

		SetTimer(TIMER_DRAW_PROG, 100, NULL);
		m_pTransDocThread = ::AfxBeginThread(_TransDocThreadProc, this);
		
		return;
	}
	
	
	m_iCurPageView = 0;
	BOOL bDidHistory = FALSE;
	CAmdEdt_HistoryMgr* pMgr = theApp.GetHistoryMgr();
	if (pMgr) {
		CString csFile = this->GetAmdEdtDoc()->GetPath();
		if (!csFile.IsEmpty()) {
			_FileHistoryItem* pItem = pMgr->FindItem(csFile);
			if (pItem) {
				bDidHistory = TRUE;
				m_iCurPageView = pItem->m_iPage;
				if (m_iCurPageView < 0) {
					m_iCurPageView = 0;
				}
				PDSDK_Dest dest;
				dest.page_index = m_iCurPageView;
				dest.zoom_mode = PDF_ZOOM_XYZ;
				dest.dest[0] = pItem->m_fPosX;
				dest.dest[1] = pItem->m_fPosY;
				dest.dest[2] = pItem->m_fScale;
				m_pViewer->SetShowMode(pItem->m_ShowMode, pItem->m_nFacing);
				this->GotoPage(dest);
			
			}
		}
		
	}
	if (!bDidHistory) {
		m_iCurPageView = 0;
		this->GotoPage(m_iCurPageView, 0);
		m_pViewer->ZoomTo(PDF_ZOOMEMODE_FIT_WIDTH);
		
		this->SetScrolls();
	}
	

	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, nPages);
		m_pFloatBar->SetZoomFactor(layout.zoom_factor);
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, nPages);
	}
	int iMBtnIcon = -1;
	int mode = -1;
	int nFacing = 1;
	m_pViewer->GetShowMode(&mode, &nFacing);
	if (m_pViewer->IsCoverPage()) {
		iMBtnIcon = ICON_MAINTOOLS_READ_COVERPAGE;
	}
	else if (mode == PDF_SHOWMODE_SINGLE) {
		iMBtnIcon = ICON_MAINTOOLS_READ_SINGLEPAGE;
	}
	else if (mode == PDF_SHOWMODE_CONTINUOUS) {
		iMBtnIcon = ICON_MAINTOOLS_READ_CONTINUE;
	}
	else if (mode == PDF_SHOWMODE_SINGLE_FACING) {
		iMBtnIcon = ICON_MAINTOOLS_READ_TWOPAGE;
	}
	else if (mode == PDF_SHOWMODE_CONTINUOUS_FACING) {
		iMBtnIcon = ICON_MAINTOOLS_READ_TWOPAGECONTINUE;
	}
	if (iMBtnIcon > 0 && m_pMainToolBar) {
		m_pMainToolBar->SetBtnBmp(ID_MBTN_VIEW_SHOWMODE,
			CSkinMgr::Get()->GetReadBarIcon(iMBtnIcon));
		m_pMainToolBar->UpdateBtn(ID_MBTN_VIEW_SHOWMODE, FALSE, FALSE);
	}
	if (m_pMainToolBar) {
		RegisterMenuProcToMainTool();
	}

	if (m_pAmdEdtDoc && m_pAmdEdtDoc->GetPDDoc() && !m_pAmdEdtDoc->IsSignatureNoticeShown()) {
		m_pAmdEdtDoc->SetSignatureNoticeShown(TRUE);
		std::vector<DigitalSignatureItem> items;
		{
			CollectDocumentSignatures(m_pAmdEdtDoc->GetPDDoc(), items);
		}
		if (!items.empty()) {
			m_pAmdEdtDoc->SetSignatureGuard(TRUE);
			m_bSigNoticePending = TRUE;
			SetTimer(0x5A70, 350, NULL);
		}
	}

	if (m_pMainToolBar) {
		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		if (pFrm) {
			pFrm->CenterToolGroupTabsToView(this);
			pFrm->SetMainToolPaneCanDraw(TRUE);
		}
	}

	
	
	
	CWnd* pParent = GetParent();
	if (pParent != NULL && pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
		((CAmdEdt_ShowView*)pParent)->ApplyAiPanelFromConfig();
	}

	
	ApplyPageModeFromConfig();
	ApplyPageZoomFromConfig();
}

BOOL CAmdEdt_PDFView::OnEraseBkgnd(CDC* pDC) {
	return TRUE;
}

LRESULT CAmdEdt_PDFView::OnThemeChanged(WPARAM , LPARAM )
{
	
	
	
	if (m_pViewer) {
		m_pViewer->SetRedrawFlag();
	}
	Invalidate(FALSE);
	UpdateWindow();
	return 0;
}
void CAmdEdt_PDFView::InvalidateView()
{
	this->Invalidate();
}
void CAmdEdt_PDFView::InvalidateViewRect(int left, int top, int right, int bottom)
{
	CRect rc(left, top, right, bottom);
	this->InvalidateRect(rc);
}
void CAmdEdt_PDFView::InvalidateViewRgn(CRgn* pRgn)
{
	this->InvalidateRgn(pRgn);
}
void CAmdEdt_PDFView::MovePage(CPoint ptDest, CPoint ptSrc)
{
	CRect rc;
	GetClientRect(&rc);
	unsigned long h = 0; unsigned long w = 0;
	m_pViewer->GetScrollMaxRange(&w, &h);
	if (h <= rc.Height() && w <= rc.Width())
		return;
	int cy = ptDest.y - ptSrc.y;
	int cx = ptDest.x - ptSrc.x;
	Scroll(-cx, -cy, TRUE);
}
int CAmdEdt_PDFView::GetPageIndex(iAmdEdt_PageView* pPageView)
{
	int nPages = GetPageViewCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* p = GetPageView(i);
		if (p == pPageView) {
			return i;
		}
	}
	return -1;
}

int CAmdEdt_PDFView::GetPageCount()
{
	return GetPageViewCount();
}

BOOL CAmdEdt_PDFView::TrackPopupMenu(UINT uiMenuResId, CPoint& ptClient)
{
	this->ClientToScreen(&ptClient);
	CMenu menu;
	if (menu.LoadMenuW(uiMenuResId)) {
		CMenu *pSubMenu = menu.GetSubMenu(0);
		if (pSubMenu) {
			return pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN, ptClient.x, ptClient.y, this);
		}
		
	}
	return 0;
}
BOOL CAmdEdt_PDFView::TrackPopupMenu(CMenu* pSubMenu, CPoint& ptClient)
{
	this->ClientToScreen(&ptClient);
	if (pSubMenu) {
		return pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN, ptClient.x, ptClient.y, this);
	}
	return FALSE;
}
void CAmdEdt_PDFView::View_ClientToScreen(CRect& rect)
{
	this->ClientToScreen(&rect);
}
void CAmdEdt_PDFView::View_ClientToScreen(CPoint& point)
{
	this->ClientToScreen(&point);

}
void CAmdEdt_PDFView::View_ScreenToClient(CRect& rect) {
	this->ScreenToClient(&rect);
}
void CAmdEdt_PDFView::View_ScreenToClient(CPoint& point)
{
	this->ScreenToClient(&point);
}
void CAmdEdt_PDFView::SetClipBoardText(const CString& csText)
{
	::OpenClipboard(NULL);
	::EmptyClipboard();
	CString cs = csText;
	if (!cs.IsEmpty())
	{
		DWORD dwBytes = cs.GetLength() * 2 + 32;
		HGLOBAL hMem;
		hMem = ::GlobalAlloc(0, dwBytes);
		wchar_t* pMem = (wchar_t*)::GlobalLock(hMem);
		memset(pMem, 0, dwBytes);
		if (pMem == NULL) {

			
			
			return;
		}

		wcscpy_s(pMem, cs.GetLength() * sizeof(wchar_t), cs.GetBuffer(cs.GetLength()));
		cs.ReleaseBuffer();

		::GlobalUnlock(hMem);
		::SetClipboardData(CF_UNICODETEXT, hMem);
	}
	::CloseClipboard();
}
CDC* CAmdEdt_PDFView::GetViewDC() {
	return this->GetDC();
}
void CAmdEdt_PDFView::ReleaseViewDC(CDC* pDC) {
	this->ReleaseDC(pDC);
}

void CAmdEdt_PDFView::SetViewContentChanged() {
	m_pViewer->SetRedrawFlag();
}
void CAmdEdt_PDFView::SetPDFContentChanged() {
	m_pViewer->SetRedrawFlag();
}

void CAmdEdt_PDFView::SetTextFormat(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
	float char_space, float word_space, float line_space) {
	





	CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)GetParent();
	if (pShowView) {
		pShowView->UpdateFormatUI(pFont, font_size, align, bItalic, bBold,
			bUnderline, bStrikeout, nScript, clrText, char_space, word_space, line_space);
	}
}
void CAmdEdt_PDFView::ShowFormatPane(BOOL bShow, const CPoint& ptTop, const CPoint& ptBottom, const CPoint& ptStart, BOOL bAlwaysShow)
{
	















































}
void CAmdEdt_PDFView::EnableFormatBtn(UINT uCmdID, BOOL bEnable)
{

}
float CAmdEdt_PDFView::GetZoomFactor()
{
	if (!m_pViewer) {
		return 0;
	}
	return m_pViewer->GetZoomFactor();
}
CSize CAmdEdt_PDFView::Scroll(int dx, int dy, BOOL bOnlyInRow)
{
	int nOldPosX = m_pViewer->GetCurScrollPosX();
	int nOldPosY = m_pViewer->GetCurScrollPosY();

	m_pViewer->Scroll(dx, dy, bOnlyInRow);

	ScrollBarHorz(nOldPosX);
	ScrollBarVert(nOldPosY, bOnlyInRow);
	CalcCurPageView();

	CSize size(m_pViewer->GetCurScrollPosX() - nOldPosX, m_pViewer->GetCurScrollPosY() - nOldPosY);
	return size;
}
void CAmdEdt_PDFView::ScrollBarHorz(int nOldPosX, BOOL bScrollBar)
{
	if (nOldPosX == m_pViewer->GetCurScrollPosX())
		return;

	m_bCanRecord = TRUE;
	










	if (m_pHScrollBar) {
		m_pHScrollBar->SetScrollPos(int(m_pViewer->GetCurScrollPosX()));
	}

	Invalidate();
	UpdateWindow();
}
void CAmdEdt_PDFView::ScrollBarVert(int nOldPosY, BOOL bOnlyInCurRow, BOOL bScrollBar)
{
	if (nOldPosY == m_pViewer->GetCurScrollPosY())
		return;
	m_bCanRecord = TRUE;

	










	if (m_pVScrollBar) {
		m_pVScrollBar->SetScrollPos(int(m_pViewer->GetCurScrollPosY()));
	}
	Invalidate();
	UpdateWindow();
}
CRect CAmdEdt_PDFView::GetHScrollBarRect()
{
	if (m_pHScrollBar) {
		return m_pHScrollBar->GetRect();
	}
	return CRect(0, 0, 0, 0);
}
CRect CAmdEdt_PDFView::GetVScrollBarRect()
{
	if (m_pVScrollBar) {
		return m_pVScrollBar->GetRect();
	}
	return CRect(0, 0, 0, 0);
}
void CAmdEdt_PDFView::SetScrolls()
{
	if (NULL == m_pViewer)
		return;
	CRect rect;
	GetClientRect(&rect);
	
	CMainFrame* pScrollFrm = (CMainFrame*)AfxGetMainWnd();
	const int nFrameInset = (int)((pScrollFrm != NULL && pScrollFrm->IsMaximized() ? 8 : 2)
	                              * CSkinMgr::GetScreenDPIScale());
	unsigned long nCanvasWidth = 0;
	unsigned long nCanvasHeight = 0;
	m_pViewer->GetScrollMaxRange(&nCanvasWidth, &nCanvasHeight);

	



	if (rect.Width() >= nCanvasWidth)
	{
		









		if (m_pHScrollBar) {
			delete m_pHScrollBar;
			m_pHScrollBar = NULL;

			
			if (m_pVScrollBar) {
				CRect rcV = m_pVScrollBar->GetRect();
				rcV.bottom = rect.bottom - nFrameInset;
				m_pVScrollBar->SetRect(rcV);
				InvalidateRect(&rcV);
			}
		}
	}
	else
	{
		









		CRect rcScroll;
		if (!m_pHScrollBar) {
			m_pHScrollBar = new CAmdEdt_ScrollBar(this, SB_HORZ);

		}
		CRect rcClient;
		GetClientRect(rcClient);
		rcScroll = rcClient;
		rcScroll.left += nFrameInset;
		rcScroll.bottom -= nFrameInset;
		rcScroll.top = rcScroll.bottom - 12;

		if (m_pVScrollBar) {
			CRect rcV = m_pVScrollBar->GetRect();
			rcScroll.right = rcV.left;      
		}
		else {
			rcScroll.right = rcClient.right - nFrameInset;
		}
		m_pHScrollBar->SetRect(rcScroll);

		m_pHScrollBar->SetScrollInfo(0, nCanvasWidth, rect.right + 1);
		m_pHScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosX());
		InvalidateRect(&rcScroll);
	}
	if (rect.Height() >= nCanvasHeight)
	{
		









		if (m_pVScrollBar) {
			CRect rcV = m_pVScrollBar->GetRect();
			delete m_pVScrollBar;
			m_pVScrollBar = NULL;

			if (m_pHScrollBar) {
				CRect rvH = m_pHScrollBar->GetRect();
				rvH.right = rect.right - nFrameInset;
				m_pHScrollBar->SetRect(rvH);
				InvalidateRect(&rvH);
			}
		}

	}
	else
	{
		










		CRect rcScroll;
		if (!m_pVScrollBar) {
			m_pVScrollBar = new CAmdEdt_ScrollBar(this, SB_VERT);

		}
		CRect rcClient;
		GetClientRect(rcClient);
		rcScroll = rcClient;
		
		if (m_pMainToolBar) {
			CRect rcBar;
			m_pMainToolBar->GetWindowRect(rcBar);
			int margin_v = 6;
			rcScroll.top += (rcBar.Height() + 2 * margin_v);
		}
		rcScroll.right = rcClient.right - nFrameInset;
		rcScroll.left = rcScroll.right - 12;
		if (m_pHScrollBar) {
			CRect rcH = m_pHScrollBar->GetRect();
			rcScroll.bottom = rcH.top;      
		}
		else {
			rcScroll.bottom = rcClient.bottom - nFrameInset;
		}
		m_pVScrollBar->SetRect(rcScroll);
		int nPage = rcScroll.Height() + 1;
		m_pVScrollBar->SetScrollInfo(0, nCanvasHeight, nPage);
		m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
		if (m_pHScrollBar) {
			CRect rcH = m_pHScrollBar->GetRect();
			rcH.right = rcScroll.left;      
			m_pHScrollBar->SetRect(rcH);
			InvalidateRect(&rcH);
		}
		InvalidateRect(&rcScroll);
	}

	double dbScale = m_pViewer->GetZoomFactor();
	m_nScrollStep_X = (int)((rect.Width() / 20)*dbScale);
	m_nScrollStep_Y = (int)((rect.Height() / 20)*dbScale);

	m_pViewer->SetRedrawFlag();
}
void  CAmdEdt_PDFView::AdjustLayoutData()
{
	CAmindPDFDoc* pDoc = (CAmindPDFDoc*)GetAmdEdtDoc();
	
	if (pDoc ){
		m_bCanRecord = TRUE;
	}
	int mode = 0;
	int facing = 0;
	m_pViewer->GetShowMode(&mode, &facing);
	if (pDoc->GetPageCount() <= 1)
	{	
		
		
		m_pViewer->SetShowMode(PDF_SHOWMODE_SINGLE, facing);
		
	}
	







	



	
}
void CAmdEdt_PDFView::GotoPage(PDSDK_Dest Dest) {



	if (Dest.page_index < 0) {
		Dest.page_index = 0;
	}
	else if (Dest.page_index >= this->GetPageViewCount()) {
		Dest.page_index = this->GetPageViewCount()-1;
	}
	m_bHasRenderData = TRUE;
	
	AdjustLayoutData();

	
	m_pViewer->GotoPage(Dest);
	m_iCurPageView = Dest.page_index;
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
	SetScrolls();
	
	

	Invalidate();
	
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	pMainFrm->SetZoomFactor(this->GetZoomFactor());

	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
		m_pFloatBar->SetZoomFactor(this->GetZoomFactor());
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
}
void CAmdEdt_PDFView::GotoPage(int page_index, BOOL bAdjustForFV)
{
	if (page_index < 0 || page_index >= this->GetPageViewCount()) {
		page_index = 0;
	}
	m_iCurPageView = page_index;
	m_bHasRenderData = TRUE;
	AdjustLayoutData();
	m_pViewer->GotoPage(page_index, bAdjustForFV);
	m_iCurPageView = page_index;
	SetScrolls();
	
	Invalidate();
	theApp.OnGotoPage(m_iCurPageView);
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	pMainFrm->SetZoomFactor(this->GetZoomFactor());
	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
		m_pFloatBar->SetZoomFactor(this->GetZoomFactor());
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
	
}
void CAmdEdt_PDFView::GotoPage(int page_index, float fLeft, float fTop)
{
	if (page_index < 0 || page_index >= GetPageViewCount())
	{
		page_index = 0;
	}
	m_iCurPageView = page_index;
	m_bHasRenderData = TRUE;

	AdjustLayoutData();

	m_pViewer->GotoPage(page_index, fLeft, fTop);
	m_iCurPageView = page_index;
	SetScrolls();
	
	theApp.OnGotoPage(m_iCurPageView);
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
	Invalidate();

	int nMode = 0;
	int nFacing = 0;
	m_pViewer->GetShowMode(&nMode, &nFacing);
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	pMainFrm->SetViewLayoutMode(nMode);
	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
		m_pFloatBar->SetZoomFactor(this->GetZoomFactor());
		
		m_pFloatBar->SetViewLayoutMode(nMode);
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
	
}
void CAmdEdt_PDFView::GotoPage(int page_index, PDSDK_FloatRect* pEnusureVisRect)
{
	CAmdEdt_PageViewImpl* pPageView = GetPageView(page_index);
	if (NULL == pPageView) {
		return;
	}
	if (!pPageView->IsVisible()) {

	}
	PDSDK_FloatRect rcOld;
	pPageView->GetEnuserRect(rcOld);
	pPageView->SetEnsureRect(*pEnusureVisRect);


	CRect rcEnsureWin;
	pPageView->PDFToView(*pEnusureVisRect, rcEnsureWin);
	CRect rcOldWin;
	pPageView->PDFToView(rcOld, rcOldWin);

	CRect rcVis;
	
	this->GetClientRect(rcVis);

	
	
	
	
	CRect rcInter;
	rcInter.IntersectRect(rcVis, rcEnsureWin);
	if (!rcInter.IsRectEmpty()) {
		if (rcInter.EqualRect(rcEnsureWin)) {
			CRect rcInv;
			rcInv.UnionRect(rcOldWin, rcEnsureWin);
			InvalidateRect(rcInv);
			return;
		}
	}

	
	int xOffset = 0;
	int yOffset = 0;
	if (rcEnsureWin.left < rcVis.left) {
		xOffset = rcVis.left - rcEnsureWin.left;
	}
	else if (rcEnsureWin.right > rcVis.right) {
		xOffset = rcEnsureWin.right - rcVis.right;
	}
	if (rcEnsureWin.top < rcVis.top) {
		yOffset = rcEnsureWin.top - rcVis.top;
	}
	else if (rcEnsureWin.bottom > rcVis.bottom) {
		yOffset = rcEnsureWin.bottom - rcVis.bottom/2;
	}
	m_pViewer->Scroll(xOffset, yOffset);
	m_iCurPageView = page_index;
	















	if (m_pHScrollBar) {
		m_pHScrollBar->SetScrollPos(int(m_pViewer->GetCurScrollPosX()));
	}
	if (m_pVScrollBar) {
		m_pVScrollBar->SetScrollPos(int(m_pViewer->GetCurScrollPosY()));
	}

	Invalidate();
	UpdateWindow();
	CalcCurPageView();
	theApp.OnGotoPage(m_iCurPageView);
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
		m_pFloatBar->SetZoomFactor(this->GetZoomFactor());
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
	return;
}
void CAmdEdt_PDFView::ZoomTo(ZOOMMODE nZoomToMode, double dbScale, BOOL bZoomToSelArea)
{
	if (nZoomToMode == ZOOM_MODE_NONE) {
		return;
	}
	ZoomTo(nZoomToMode, dbScale, -1, -1);
	
	if (bZoomToSelArea){
		
	}
	
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	pMainFrm->SetZoomFactor(this->GetZoomFactor());
	
	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
		m_pFloatBar->SetZoomFactor(this->GetZoomFactor());
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
}
void CAmdEdt_PDFView::ZoomTo(ZOOMMODE nZoomToMode, double dbScale, int nFitRcHeight, int nFitRcWidth) {
	m_bCanRecord = TRUE;

	if (!m_bHasRenderData) {
		return;
	}

	m_pViewer->ZoomTo(nZoomToMode, dbScale, nFitRcHeight, nFitRcWidth);
	
	SetScrolls();
	CalcCurPageView();
	theApp.OnGotoPage(m_iCurPageView);
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
	Invalidate();
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceViewChanged(pSurfaceView); }
	
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	pMainFrm->SetZoomFactor(this->GetZoomFactor());
	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
		m_pFloatBar->SetZoomFactor(this->GetZoomFactor());
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
}
void CAmdEdt_PDFView::ZoomIn(BOOL bScrol, BOOL bZoomToSelArea)
{
	double dbScale = m_pViewer->GetZoomFactor();
	CArray<double, double> array;
	GetTemplateZoomScaleArray(array);
	int nSize = array.GetSize();
	ZOOMMODE zoommode;
	if (dbScale < array[nSize - 1])
	{
		dbScale = GetTemplatePageScale(array, zoommode, dbScale, PAGE_ZOOM_IN);

		if (bScrol)
			ZoomTo(ZOOM_MODE_ACTUAL_SCALE, dbScale, bZoomToSelArea);
		else
			ZoomTo(zoommode, dbScale, bZoomToSelArea);

	}
}
void CAmdEdt_PDFView::ZoomOut(BOOL bScrol, BOOL bZoomToSelArea)
{
	double dbScale = m_pViewer->GetZoomFactor();
	CArray<double, double> array;
	GetTemplateZoomScaleArray(array);
	ZOOMMODE zoommode;
	if (dbScale > array[0])
	{
		dbScale = GetTemplatePageScale(array, zoommode, dbScale, PAGE_ZOOM_OUT);
		if (bScrol)
			ZoomTo(ZOOM_MODE_ACTUAL_SCALE, dbScale, bZoomToSelArea);
		else
			ZoomTo(zoommode, dbScale, bZoomToSelArea);
	}
}


void CAmdEdt_PDFView::GetTemplateZoomScaleArray(CArray<double, double>& array)
{
	int nFactors = sizeof(g_dbScaleSize) / sizeof(double);
	for (int i = 0; i < nFactors; i++) {
		array.Add(g_dbScaleSize[i]);
	}

	for (int j = 0; j < 4; j++) {
		double dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_PAGE);
		if (j == 1) {
			dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_WIDTH);
		}
		else if (j == 2) {
			dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_HEIGHT);
		}
		else if (j == 3) {
			dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_VISIBLE);
		}

		int nSize = array.GetSize();
		for (int i = 0; i < nSize; i++)
		{
			double dbTemp = array.GetAt(i);
			if (dbTemp > dbScale)
			{
				array.InsertAt(i, dbScale);
				break;
			}
		}
	}
}
double CAmdEdt_PDFView::GetTemplatePageScale(CArray<double, double>& array, ZOOMMODE& zoommode, double dbOldScale, DWORD dwFlag)
{
	double dbNewScale = 1.0;
	int nSize = array.GetSize();
	if (dwFlag == PAGE_ZOOM_OUT) {
		for (int i = nSize - 1; i >= 0; i--) {
			if (array[i] < dbOldScale) {
				dbNewScale = array[i];
				break;
			}
		}
	}
	else if (dwFlag == PAGE_ZOOM_IN) {
		for (int i = 0; i < nSize; i++) {
			if (array[i] > dbOldScale) {
				dbNewScale = array[i];
				break;
			}
		}
	}
	zoommode = ZOOM_MODE_ACTUAL_SCALE;

	double dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_PAGE);
	if (dbScale == dbNewScale) {
		zoommode = ZOOM_MODE_FIT_PAGE;
		return dbNewScale;
	}
	dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_WIDTH);
	if (dbScale == dbNewScale) {
		zoommode = ZOOM_MODE_FIT_WIDTH;
		return dbNewScale;
	}
	dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_HEIGHT);
	if (dbScale == dbNewScale) {
		zoommode = ZOOM_MODE_FIT_HEIGHT;
		return dbNewScale;
	}
	dbScale = m_pViewer->GetZoomFactorFromZoomMode(PDF_ZOOMEMODE_FIT_VISIBLE);
	if (dbScale == dbNewScale) {
		zoommode = ZOOM_MODE_FIT_VISIBLE;
		return dbNewScale;
	}
	if (dbNewScale == 1.0) {
		zoommode = ZOOM_MODE_ACTUAL_SIZE;
	}

	return dbNewScale;
}
void CAmdEdt_PDFView::CalcCurPageView()
{
	CRect rcClient;
	GetClientRect(rcClient);
	CPoint ptCenter(rcClient.left + rcClient.Width()/2, rcClient.top + rcClient.Height()/2);

	long offsetX, offsetY;
	offsetX = m_pViewer->GetCurScrollPosX();
	offsetY = m_pViewer->GetCurScrollPosY();

	CRect rcMax;
	int nPages = GetPageViewCount();
	for (int i = 0; i < nPages; i++) {
		
		PDSDK_Rect rcPage = m_pViewer->GetPageRectInCanvas(i);
		CRect rc(rcPage.left, rcPage.top, rcPage.right, rcPage.bottom);

		if (rc.PtInRect(ptCenter)) {
			m_iCurPageView = i;
			return;
		}
		CRect rcInter = rcClient;
		rcInter.IntersectRect(rcClient, rc);
		if (!rcInter.IsRectEmpty()) {
			if (rcMax.IsRectEmpty()) {
				rcMax = rcInter;
			}
			else {
				unsigned long max = rcMax.Width() * rcMax.Height();
				unsigned long inter = rcInter.Width() * rcInter.Height();
				if (max < inter) {
					rcMax = rcInter;
					m_iCurPageView = i;
				}
			}
		}

	}
}

void CAmdEdt_PDFView::DrawAnnots(CDC* pDC, IPDF_DIBitmap* pBmp)
{
	int nPages = this->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		iAmdEdt_PageView* pPageView = GetPageView(i);
		if (pPageView) {
			if (pPageView->IsVisible()) {
				CAmdEdt_PageViewImpl* pPageImpl = (CAmdEdt_PageViewImpl*)pPageView;
				pPageImpl->DisplayAnnots(pDC, 0);
			}
		}
	}
}
BOOL CAmdEdt_PDFView::OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll)
{
	

	return CView::OnScroll(nScrollCode, nPos, bDoScroll);
}


BOOL CAmdEdt_PDFView::OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{
	

	return CView::OnDrop(pDataObject, dropEffect, point);
}


DROPEFFECT CAmdEdt_PDFView::OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	

	return CView::OnDragOver(pDataObject, dwKeyState, point);
}


void CAmdEdt_PDFView::OnDragLeave()
{
	

	CView::OnDragLeave();
}


DROPEFFECT CAmdEdt_PDFView::OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	

	return CView::OnDragEnter(pDataObject, dwKeyState, point);
}


void CAmdEdt_PDFView::OnActivateFrame(UINT nState, CFrameWnd* pDeactivateFrame)
{
	

	CView::OnActivateFrame(nState, pDeactivateFrame);
}


void CAmdEdt_PDFView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	







	
	
	PostMessage(WM_AMD_SHADOW_SYNC);

	CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

LRESULT CAmdEdt_PDFView::OnShadowSync(WPARAM , LPARAM )
{
	
	
	if (m_pMainToolBar) m_pMainToolBar->ShowShadow();
	if (m_pFloatBar)    m_pFloatBar->ShowShadow();
	if (m_pNumPane)     m_pNumPane->ShowShadow();
	softshadow::Tick(TRUE);
	return 0;
}


void CAmdEdt_PDFView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	

	CView::OnPrint(pDC, pInfo);
}


int CAmdEdt_PDFView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	

	
	
	softshadow::RegisterViewShadowHost(GetSafeHwnd());


	m_pFloatBar = new CAmdEdt_FloatBar;
	int w = 0;
	int h = 0;
	m_pFloatBar->CalcSize(w, h);
	{
		if (!m_pFloatBar->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, w, h), this, 0)) {
			delete m_pFloatBar;
			m_pFloatBar = NULL;
			return -1;
		}
	}

	m_pFloatBar->ShowWindow(SW_HIDE);

	m_pNumPane = new CAmdEdt_FloatPageNumPane;
	m_pNumPane->CalcSize(w, h);
	{
		if (!m_pNumPane->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, w, h), this, 0)) {
			delete m_pNumPane;
			m_pNumPane = NULL;
			return -1;
		}
	}

	
	
	
	
	m_pNumPane->ShowWindow(CUiConfigState::PageBarHidden() ? SW_HIDE : SW_SHOW);
	return 0;
}


void CAmdEdt_PDFView::OnClose()
{
	

	CView::OnClose();
}


void CAmdEdt_PDFView::OnDestroy()
{
	
	amdfloatbars::DetachFromView(GetSafeHwnd());
	m_bTransCanceled = TRUE;
	
	
	softshadow::UnregisterViewShadowHost(GetSafeHwnd());
	CView::OnDestroy();
	if (m_pVScrollBar) {
		delete m_pVScrollBar;
		m_pVScrollBar = NULL;
	}
	if (m_pHScrollBar) {
		delete m_pHScrollBar;
		m_pHScrollBar = NULL;
	}
	if (m_pMainToolBar) {
		m_pMainToolBar->DestroyWindow();
		delete m_pMainToolBar;
		m_pMainToolBar = NULL;
	}
	
	CAmdEdt_HistoryMgr* pMgr = theApp.GetHistoryMgr();
	if (pMgr) {
		CString csFile = this->GetAmdEdtDoc()->GetPath();
		if (m_pViewer) {
			int iPage = 0;
			float zoom, x, y;
			
			int nVis = CountVisible();
			if (nVis > 0) {
				iPage = GetVisible(0);
			}
			BOOL bCover = FALSE;
			GetPageStates(iPage, zoom, x, y, bCover);
			int nShowMode = 0;
			int nFacing = 0;
			m_pViewer->GetShowMode(&nShowMode, &nFacing);
			_FileHistoryItem item(csFile, iPage, nShowMode, nFacing, x, y, zoom);
			pMgr->AddHistory(item);
		}
		
	}

	theApp.RemovePPOEvent(this);
	theApp.RemoveMainToolGroupEvent(this);
	
	if (m_pCaret) {
		m_pCaret->Hide();
		delete m_pCaret;
		m_pCaret = NULL;
	}
	
	int nPages = m_arrPageViews.GetSize();
	for (int i = nPages - 1; i >= 0; i--) {
		CAmdEdt_PageViewImpl* pView = m_arrPageViews[i];
		delete pView;
	}
	m_arrPageViews.RemoveAll();
	
	ReleaseFormFill();
	if (m_pFloatBar) {
		m_pFloatBar->DestroyWindow();
		delete m_pFloatBar;
		m_pFloatBar = NULL;
	}
	if (m_pNumPane) {
		m_pNumPane->DestroyWindow();
		delete m_pNumPane;
		m_pNumPane = NULL;
	}
	
	if (m_pViewer) {
		m_pViewer->Release();
		m_pViewer = NULL;
	}
	if (m_pRenderEventHandler) {
		delete m_pRenderEventHandler;
		m_pRenderEventHandler = NULL;
	}
	
	
	if (m_pFindTextDlg) {
		m_pFindTextDlg->DestroyWindow();
		delete m_pFindTextDlg;
		m_pFindTextDlg = NULL;
	}
	if (m_pTransDocThread) {
		m_bTransCanceled = TRUE;
	
		TerminateThread(m_pTransDocThread->m_hThread, 0);
		m_pTransDocThread = NULL;
	}
}


void CAmdEdt_PDFView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	





	unsigned long nCanvasWidth = 0;
	unsigned long nCanvasHeight = 0;
	m_pViewer->GetScrollMaxRange(&nCanvasWidth, &nCanvasHeight);

	CRect rc;
	GetClientRect(&rc);
	int nOldPosX = m_pViewer->GetCurScrollPosX();

	switch (nSBCode)
	{
	case SB_LINEDOWN:
		m_pViewer->Scroll(m_nScrollStep_X, 0);
		break;
	case SB_LINEUP:
		m_pViewer->Scroll(-m_nScrollStep_X, 0);
		break;
	case SB_PAGEDOWN:
		m_pViewer->Scroll(rc.Width(), 0);
		break;
	case SB_PAGEUP:
		m_pViewer->Scroll(-rc.Width(), 0);
		break;
	case SB_BOTTOM:
		m_pViewer->ScrollToPosX(nCanvasWidth - rc.Width());
		break;
	case SB_TOP:
		m_pViewer->ScrollToPosX(0);
		break;
	case SB_THUMBTRACK:
	{
		
		unsigned long nPos = m_pHScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosX(nPos);
		break;
	}
	case SB_THUMBPOSITION:
	{
		
		unsigned long nPos = m_pVScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosX(nPos);
		break;
	}
	default:
		break;
	}

	
	if (nOldPosX == m_pViewer->GetCurScrollPosX())
		return;

	m_bCanRecord = TRUE;

	






	Invalidate();
	UpdateWindow();
	CalcCurPageView();
	theApp.OnGotoPage(m_iCurPageView);
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
	CView::OnHScroll(nSBCode, nPos, pScrollBar);
}


class CAmdEdt_ObjPara : public iAmdEdt_HandlerParam
{
public:
	CAmdEdt_ObjPara(void* pObj, const CStringA csType, iAmdEdt_PageView* pPageView) {
		m_pObj = pObj;
		m_csType = csType;
		m_pPageView = pPageView;
	}
	~CAmdEdt_ObjPara() {}

	virtual void Release() { delete this; }
	
	virtual CStringA GetType() {
		return m_csType;
	}
	virtual void* GetPrivate() {
		return m_pObj;
	}
	virtual int GetSubType() {
		if (0 == m_csType.CompareNoCase(MPTH_OBJTYPE_ANNOT)) {
			IPDF_Annot* pAnnot = (IPDF_Annot*)m_pObj;
			return pAnnot->GetSubType();
		}
		return ANNOT_TYPE_UNKNOW;
	}
	virtual CStringA GetSelectionType() { return m_csSelType; }
	virtual iAmdEdt_HandlerParam* Clone() {
		return new CAmdEdt_ObjPara(m_pObj, m_csType, m_pPageView);
	}
	virtual iAmdEdt_PageView* GetPageView() {
		return m_pPageView;
	}
private:
	void* m_pObj;
	iAmdEdt_PageView* m_pPageView;
	CStringA m_csType;
	CStringA m_csSelType;
};
void CAmdEdt_PDFView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (m_pFloatBar && m_pFloatBar->IsWindowVisible()) {
		m_pFloatBar->OnKeyDown(nChar, nRepCnt, nFlags);
	}
	
	if (m_bFormEditing && m_pFormFill && m_pFormPage) {
		int nMod = 0;
		if (::GetKeyState(VK_SHIFT) & 0x8000) nMod |= PDSDK_FORM_MOD_SHIFT;
		if (::GetKeyState(VK_CONTROL) & 0x8000) nMod |= PDSDK_FORM_MOD_CONTROL;
		if (::GetKeyState(VK_MENU) & 0x8000) nMod |= PDSDK_FORM_MOD_ALT;
		if (m_pFormFill->OnKeyDown(m_pFormPage, nChar, nMod)) {
			Invalidate(FALSE);
			return;
		}
		if (nChar == VK_ESCAPE) {
			m_pFormFill->ForceToKillFocus();
			m_bFormEditing = FALSE;
			m_pFormPage = NULL;
			Invalidate(FALSE);
			return;
		}
	}
	int nRet = 0;
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool && pCurTool->GetName() == TNAME_HAND) {
		if (nChar == VK_UP || nChar == VK_DOWN || nChar == VK_LEFT || nChar == VK_RIGHT 
			|| nChar == VK_SPACE || nChar == VK_PRIOR || nChar == VK_NEXT
			|| nChar ==VK_HOME || nChar == VK_END) {
			if (nChar == VK_UP || nChar == VK_DOWN || nChar == VK_SPACE) {
				CRect rc;
				GetClientRect(&rc);
				unsigned long h = 0; unsigned long w = 0;
				m_pViewer->GetScrollMaxRange(&w, &h);
				if (h <= rc.Height() && w <= rc.Width())
					return;
				int cy = (nChar == VK_SPACE) ? -rc.Height() : (nChar == VK_UP ? 16 : -16);
				
				int cx = 0;
				Scroll(-cx, -cy, TRUE);
				
			}
			if (nChar == VK_LEFT || nChar == VK_PRIOR) {
				OnPrevPageView();
			}
			else if (nChar == VK_RIGHT || nChar == VK_NEXT) {
				OnNextPageView();
			}
			else if (nChar == VK_HOME) {
				m_iCurPageView = 0;
				GotoPage(m_iCurPageView);
			}
			else if (nChar == VK_END) {
				m_iCurPageView = m_arrPageViews.GetSize() - 1;
				GotoPage(m_iCurPageView);
			}
			return;
		}
		
	}
	if (pCurTool && pCurTool->IsProcessing()) {
		nRet = pCurTool->OnKeyDown(nChar, nFlags);
		
	}
	else {
		nRet = this->GetAmdEdtDoc()->Selection_OnKeyDown(GetPageView(m_iCurPageView), nChar, nRepCnt, nFlags);
	}
	if (nRet == 0) {
		nRet = pCurTool->OnKeyDown(nChar, nFlags);
	}
	if (nRet == 0) {
		if (nChar == VK_F11) {
			CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
			if (!pMFrm->IsFullScreen()) {
				pMFrm->ShowFullScreen();
			}
		}
		else if (nChar == VK_ESCAPE) {
			CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
			if (pMFrm->IsFullScreen()) {
				pMFrm->ExitFullScreen();
			}
		}
		if (nChar == L'P') {
			BOOL bC = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
			if (bC) {
				OnFilePrint();
			}
		}
	}
	
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CAmdEdt_PDFView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (m_bFormEditing && m_pFormFill && m_pFormPage) {
		int nMod = 0;
		if (::GetKeyState(VK_SHIFT) & 0x8000) nMod |= PDSDK_FORM_MOD_SHIFT;
		if (::GetKeyState(VK_CONTROL) & 0x8000) nMod |= PDSDK_FORM_MOD_CONTROL;
		if (::GetKeyState(VK_MENU) & 0x8000) nMod |= PDSDK_FORM_MOD_ALT;
		if (m_pFormFill->OnKeyUp(m_pFormPage, nChar, nMod)) {
			Invalidate(FALSE);
			return;
		}
	}
	int nRet = 0;
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		nRet = pCurTool->OnKeyUp(nChar, nFlags);
	}
	else {
		nRet = this->GetAmdEdtDoc()->Selection_OnKeyUp(GetPageView(m_iCurPageView), nChar, nRepCnt, nFlags);
	}
	if (nRet == 0) {
		pCurTool->OnKeyUp(nChar, nFlags);
	}
	
	CView::OnKeyUp(nChar, nRepCnt, nFlags);
}


void CAmdEdt_PDFView::OnLButtonDblClk(UINT nFlags, CPoint point)
{

	CAmdEdt_PageViewImpl* pPageView = GetPageView(point);
	if (pPageView) {
		m_iCurPageView = GetPageViewIndex(pPageView);

		int nRet = 0;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool) {
			nRet = pCurTool->OnLButtonDblClk(pPageView, nFlags, point);
		}
		if (!nRet) {
			CStringA csType;
			void* pObj = pPageView->GetObjectAtPoint(point, csType);
			if (pObj) {
				CAmdEdt_ObjPara param(pObj, csType, pPageView);
				nRet = theApp.MousePoint_LButtonDblClk(pPageView, &param, nFlags, point);
			}
		}

	}
	CView::OnLButtonDblClk(nFlags, point);
}

void CAmdEdt_PDFView::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	
	
	CAnnotContextPane::HideAllContextPanes();
	if (m_pFloatBar&& m_pFloatBar->IsWindowVisible()) {
		m_pFloatBar->KillFocus();
	}
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnDown(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnDown(point)) {
		return;
	}
	
	int nVis = CountVisible();
	for (int i = 0; i < nVis; i++) {
		int iVis = GetVisible(i);
		CAmdEdt_PageViewImpl* pVisView = GetPageView(iVis);
		if (pVisView) {
			pVisView->ClosePopup();
			pVisView->ClosePopupTip(NULL);
		}
	}
	m_pFocusedPopup = NULL;
	
	CAmdEdt_PageViewImpl* pPageView = GetPageView(point);

	
	ClearAllEnsureRect();

	CPoint ptPrevDown = m_ptLBtnDown;
	m_ptLBtnDown = point;
	DWORD dw = ::GetTickCount();
	if (m_dwTickCount != 0) {
		DWORD d = dw - m_dwTickCount;
		







		int dx = abs(point.x - ptPrevDown.x);
		int dy = abs(point.y - ptPrevDown.y);
		





		iAmdEdt_Tool* pToolNow = theApp.GetCurTool();
		BOOL bToolDrawing = (pToolNow != NULL && pToolNow->IsProcessing());
		if (d < 500 && dx <= 4 && dy <= 4 && !bToolDrawing) {
			m_dwTickCount = ::GetTickCount();
			OnLButtonDblClk(nFlags, point);
			return;
		}
	}
	m_dwTickCount = ::GetTickCount();
	
	if (pPageView) {
		if (pPageView->NeedShowBlank()) {
			return;
		}
		PDSDK_FloatPoint pt_doc;
		pPageView->ViewToPDF(point, pt_doc);
		if (pPageView->GetPDPage()->PonitInTrailmark(pt_doc.x, pt_doc.y)) {
			theApp.DoBuyNow();
			return;
		}
		m_iCurPageView = GetPageViewIndex(pPageView);
		
		if (HandleFormMouseDown(pPageView, point, nFlags))
			return;
		int nRet = 0;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool && pCurTool->IsProcessing()) {
			nRet = pCurTool->OnLButtonDown(pPageView, nFlags, point);
		}
		else {

			
			

			
			CStringA csType;
			void* pObj = pPageView->GetObjectAtPoint(point, csType);
			if (pObj) {
				
				BOOL bInv = FALSE;
				int nSels = this->GetAmdEdtDoc()->GetSelectionCount();
				for (int i = nSels - 1; i >= 0; i--) {
					iAmdEdt_HandlerParam* pParam = this->GetAmdEdtDoc()->GetSelection(i);
					if (pParam) {
						int n = pParam->GetSelectionType().Find("Annot_");
						if(n == -1){
							this->GetAmdEdtDoc()->RemoveSelection(pParam);
							bInv = TRUE;
						}
						
					}
				}
				CAmdEdt_ObjPara param(pObj, csType, pPageView);
				nRet = theApp.MousePoint_LButtonDown(pPageView, &param, nFlags, point);
				
				if (bInv)
					this->Invalidate();
			}
			else {
				
				
				BOOL bInv = FALSE;
				int nSels = this->GetAmdEdtDoc()->GetSelectionCount();
				for (int i = nSels-1; i >= 0; i--) {
					iAmdEdt_HandlerParam* pParam = this->GetAmdEdtDoc()->GetSelection(i);
					if (pParam) {
						int n = pParam->GetSelectionType().Find("Annot_");
						if (n == 0) {
							this->GetAmdEdtDoc()->RemoveSelection(pParam);
							bInv = TRUE;
						}

					}
				}
				pPageView->GetDocument()->SetFocusAnnot(NULL);
				m_pFocusedPopup = NULL;
				this->SetDemoAnnot(pPageView, NULL, TRUE);
				this->GetAmdEdtDoc()->SetCaptureObj(NULL);
				if(bInv)
					this->Invalidate();
			}
			if (pCurTool && nRet == 0) {
				nRet = pCurTool->OnLButtonDown(pPageView, nFlags, point);
			}
		}

	}

	
	CView::OnLButtonDown(nFlags, point);
}


void CAmdEdt_PDFView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_pVScrollBar && m_pVScrollBar->OnLBtnUp(point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnLBtnUp(point)) {
		return;
	}

	if (HandleFormMouseUp(point, nFlags))
		return;

	DWORD dwTickCount = ::GetTickCount();
	DWORD dw = dwTickCount - m_dwTickCount;
	CPoint pt = point - m_ptLBtnDown;
	
	CAmdEdt_PageViewImpl* pPageView = GetPageView(point);
	if (pPageView) {
		if (pPageView->NeedShowBlank()) {
			return;
		}

		m_iCurPageView = GetPageViewIndex(pPageView);

		if (pt.x == 0 && pt.y == 0) {
			pPageView->GetDocument()->SetCaptureObj(NULL);
		}

		int nRet = 0;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool && pCurTool->IsProcessing()) {
			nRet = pCurTool->OnLButtonUp(pPageView, nFlags, point);
		}
		else {
			
			
			if (pPageView->GetDocument()->GetCurCaptureObj()) {
				pPageView->GetDocument()->Selection_OnMoved(pPageView, pPageView->GetCurDraggingType(), m_ptLBtnDown, point);
				nRet = 1;
			}
			else {
				
				CStringA csType;
				void* pObj = pPageView->GetObjectAtPoint(point, csType);
				if (pObj) {
					CAmdEdt_ObjPara param(pObj, csType, pPageView);
					nRet = theApp.MousePoint_LButtonUp(pPageView, &param, nFlags, point);
				}
			}

			if (pCurTool && nRet == 0) {
				nRet = pCurTool->OnLButtonUp(pPageView, nFlags, point);
			}
		}
		m_ptOldMoving = m_ptLBtnDown = CPoint(0, 0);
	}

	CView::OnLButtonUp(nFlags, point);
}


void CAmdEdt_PDFView::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
	CView::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);

	
}


void CAmdEdt_PDFView::OnMouseLeave()
{
	

	CView::OnMouseLeave();
}


void CAmdEdt_PDFView::OnMouseHWheel(UINT nFlags, short zDelta, CPoint pt)
{
	
	
	

	CView::OnMouseHWheel(nFlags, zDelta, pt);
}


void CAmdEdt_PDFView::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_pVScrollBar && m_pVScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	if (m_pHScrollBar && m_pHScrollBar->OnMouseMove(nFlags, point)) {
		return;
	}
	
	if (m_bFormEditing && m_pFormFill && m_pFormPage) {
		CAmdEdt_PageViewImpl* pEditView = NULL;
		int nViews = m_arrPageViews.GetSize();
		for (int i = 0; i < nViews; i++) {
			CAmdEdt_PageViewImpl* pView = m_arrPageViews[i];
			if (pView && pView->GetPDPage() == m_pFormPage) {
				pEditView = pView;
				break;
			}
		}
		if (pEditView) {
			PDSDK_FloatPoint pt_doc;
			pEditView->ViewToPDF(point, pt_doc);
			m_pFormFill->OnMouseMove(m_pFormPage, _FormModifiers(nFlags), pt_doc.x, pt_doc.y);
			return;
		}
	}
	
	
	iAmdEdt_Tool* pFormTool = theApp.GetCurTool();
	BOOL bFormTool = (!pFormTool || pFormTool->GetName() == TNAME_HAND);
	if (bFormTool && !m_bFormEditing && m_bDocHasFormFields && m_pFormFill) {
		CAmdEdt_PageViewImpl* pHoverView = GetPageView(point);
		if (pHoverView && pHoverView->GetPDPage()) {
			PDSDK_FloatPoint pt_doc;
			pHoverView->ViewToPDF(point, pt_doc);
			if (m_pFormFill->OnMouseMove(pHoverView->GetPDPage(),
					_FormModifiers(nFlags), pt_doc.x, pt_doc.y)) {
				return;
			}
		}
	}
	CAmdEdt_PageViewImpl* pPageView = GetPageView(point);
	
	if (pPageView) {
		if (pPageView->NeedShowBlank()) {
			return;
		}
		int nRet = 0;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool) {
			CStringA csTool = pCurTool->GetName();
			
			PDSDK_FloatPoint pt_doc;
			pPageView->ViewToPDF(point, pt_doc);
			if (pPageView->GetPDPage()->PonitInTrailmark(pt_doc.x, pt_doc.y)) {
				HCURSOR hCursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_CURSOR_POINTLINK));
				::SetCursor(hCursor);
				::DestroyCursor(hCursor);
				return;
			}
			
		}
		
		if (pCurTool && pCurTool->IsProcessing()) {
			nRet = pCurTool->OnMouseMove(pPageView, nFlags, point);
		}
		else {
			
			

			if (pPageView->GetDocument()->GetCurCaptureObj() && (MK_LBUTTON == nFlags)) {
				
				if (m_ptOldMoving.x == 0 && m_ptOldMoving.y == 0) {
					m_ptOldMoving = m_ptLBtnDown;
				}
				pPageView->GetDocument()->Selection_OnMoving(pPageView, pPageView->GetCurDraggingType(), m_ptLBtnDown, m_ptOldMoving, point, m_bFirstMoving);
				m_ptOldMoving = point;
				m_bFirstMoving = FALSE;
				nRet = TRUE;
				


			}
			else {
				
				CStringA csType;
				void* pObj = pPageView->GetObjectAtPoint(point, csType);
				if (pObj) {
					CAmdEdt_ObjPara param(pObj, csType, pPageView);
					if (0 == csType.CompareNoCase("Annot")) {
						




						IPDF_Annot* pAnnotNow = (IPDF_Annot*)param.GetPrivate();
						if (pAnnotNow != m_pCurMouseOverAnnot) {
							if (m_pCurMouseOverAnnot) {
								CAmdEdt_ObjPara paramOld(m_pCurMouseOverAnnot, csType, pPageView);
								theApp.MousePoint_OnMouseExit(pPageView, &paramOld);
							}
							m_pCurMouseOverAnnot = pAnnotNow;
							if (pAnnotNow) {
								theApp.MousePoint_OnMouseEnter(pPageView, &param);
							}
						}
					}
					else {
						pPageView->ClosePopupTip((IPDF_Annot*)param.GetPrivate());

					}
					
					nRet = theApp.MousePoint_MouseMove(pPageView, &param, nFlags, point);
				}
				else {
					pPageView->ClosePopupTip(NULL);

					
					if (m_pCurMouseOverAnnot) {
						CStringA csOld("Annot");
						CAmdEdt_ObjPara paramOld(m_pCurMouseOverAnnot, csOld, pPageView);
						theApp.MousePoint_OnMouseExit(pPageView, &paramOld);
						m_pCurMouseOverAnnot = NULL;
					}
				}
			}

			if (pCurTool && nRet == 0) {
				nRet = pCurTool->OnMouseMove(pPageView, nFlags, point);
			}
		}
	}
	
	CView::OnMouseMove(nFlags, point);
}


BOOL CAmdEdt_PDFView::OnMouseWheel(UINT nFlags, short zDelta, CPoint point)
{
	BOOL bControl = (HIBYTE(::GetKeyState(VK_CONTROL)) != 0);
	int nRet = 0;
	ScreenToClient(&point);
	
	CAmdEdt_PageViewImpl* pPageView = GetPageView(point);
	if (pPageView) {
		pPageView->ClosePopup();
		pPageView->ClosePopupTip(NULL);

		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool && pCurTool->IsProcessing()) {
			nRet = pCurTool->OnMouseWheel(pPageView, nFlags, zDelta, point);
		}
		else {
			
			
			int nSelObj = pPageView->GetDocument()->GetSelectionCount();
			for (int i = nSelObj - 1; i >= 0; i--) {
				iAmdEdt_HandlerParam* pSelObj = pPageView->GetDocument()->GetSelection(i);
				if (pSelObj) {
					CStringA csType = pSelObj->GetType();
					if (csType != "Annot") {
						continue;
					}
					IPDF_Annot* pSelAnnot = (IPDF_Annot*)pSelObj->GetPrivate();
					if(pSelAnnot){
						iAmdEdt_AnnotHandler* pAnnotHandler = theApp.GetAnnotHandlerByAnnotType(pSelAnnot->GetType());
						if (pAnnotHandler) {
							pAnnotHandler->Annot_OnMouseWheel(pPageView, pSelAnnot, nFlags, zDelta, point);
						}
					}
				}
			}
			
			CStringA csType;
			void* pObj = pPageView->GetObjectAtPoint(point, csType);
			if (pObj) {
				CAmdEdt_ObjPara param(pObj, csType, pPageView);
				nRet = theApp.MousePoint_MouseWheel(pPageView, &param, nFlags, zDelta, point);
			}
			if (pCurTool && nRet == 0) {
				nRet = pCurTool->OnMouseWheel(pPageView, nFlags, zDelta, point);
			}
		}
	}
	if (0 == nRet) {
		
		if (bControl){
			if (m_iCurPageView >= 0) {
				CAmdEdt_PageViewImpl* pPageView = GetPageView(m_iCurPageView);
				if (pPageView) {
					PDSDK_FloatPoint ptDoc;
					pPageView->ViewToPDF(point, ptDoc);
					float scale = m_pViewer->GetZoomFactor();
					if (zDelta > 0){
						ZoomIn();
						if (scale < g_dbScaleSize[PAGE_SCALE_COUNT - 1]){
							CPoint ptSrc;
							pPageView->PDFToView(ptDoc, ptSrc);
							MovePage(point, ptSrc);
						}
					}
					else{
						ZoomOut(TRUE, FALSE);
						if (scale > g_dbScaleSize[0]){
							CPoint ptSrc;
							pPageView->PDFToView(ptDoc, ptSrc);
							MovePage(point, ptSrc);
						}
					}
					return TRUE;
				}	
			}
		}

		if (m_pViewer){
			int nOldPosY = m_pViewer->GetCurScrollPosY();
			m_pViewer->Scroll(0, -zDelta);
			






			if (m_pVScrollBar) {
				m_pVScrollBar->SetScrollPos(m_pViewer->GetCurScrollPosY());
			}
			Invalidate();
			UpdateWindow();;
			CalcCurPageView();
			theApp.OnGotoPage(m_iCurPageView);
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
			CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
			pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
			if (m_pFloatBar) {
				m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
			}
			if (m_pNumPane) {
				m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
			}
		}
	}
	return CView::OnMouseWheel(nFlags, zDelta, point);
}


void CAmdEdt_PDFView::OnRButtonDown(UINT nFlags, CPoint point)
{
	CAmdEdt_PageViewImpl* pPageView = GetPageView(point);
	if (pPageView) {
		if (pPageView->NeedShowBlank()) {
			return;
		}
		m_iCurPageView = GetPageViewIndex(pPageView);
		m_pFocusedPopup = NULL;

		int nRet = 0;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool && pCurTool->IsProcessing()) {
			nRet = pCurTool->OnRButtonDown(pPageView, nFlags, point);
		}
		else {
			
			

			
			CStringA csType;
			void* pObj = pPageView->GetObjectAtPoint(point, csType);
			if (pObj) {
				CAmdEdt_ObjPara param(pObj, csType, pPageView);
				nRet = theApp.MousePoint_RButtonDown(pPageView, &param, nFlags, point);
			}
			if (pCurTool && nRet == 0) {
				nRet = pCurTool->OnRButtonDown(pPageView, nFlags, point);
			}
		}
	}

	
}
void CAmdEdt_PDFView::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	CAmdEdt_PageViewImpl* pPageView = GetPageView(point);
	if (pPageView) {
		if (pPageView->NeedShowBlank()) {
			return;
		}
		m_iCurPageView = GetPageViewIndex(pPageView);

		int nRet = 0;
		iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
		if (pCurTool && pCurTool->IsProcessing()) {
			nRet = pCurTool->OnRButtonUp(pPageView, nFlags, point);
		}
		else {
			
			

			
			CStringA csType;
			void* pObj = pPageView->GetObjectAtPoint(point, csType);
			if (pObj) {
				CAmdEdt_ObjPara param(pObj, csType, pPageView);
				nRet = theApp.MousePoint_RButtonUp(pPageView, &param, nFlags, point);
			}
			if (pCurTool && nRet == 0) {
				nRet = pCurTool->OnRButtonUp(pPageView, nFlags, point);
			}
		}
		
		if (0 == nRet) {
			ShowViewContextMenu(nFlags, point);
		}
	}

}










static UINT _AnnotLabelIdForCmd(UINT uCmd)
{
	switch (uCmd) {
	case ID_MBTN_ANNOT_HILIGHT:  return IDS_MBTN_ANNOT_HILIGHT;
	case ID_MBTN_ANNOT_UNDERLINE:return IDS_MBTN_ANNOT_UNDERLINE;
	case ID_MBTN_ANNOT_STRIKEOUT:return IDS_MBTN_ANNOT_STRIKEOUT;
	case ID_MBTN_ANNOT_PENCIL:   return IDS_MBTN_ANNOT_PENCIL;
	case ID_MBTN_ANNOT_RUBBER:   return IDS_MBTN_ANNOT_RUBBER;
	case ID_MBTN_ANNOT_NOTE:     return IDS_MBTN_ANNOT_NOTE;
	case ID_MBTN_ANNOT_LINE:     return IDS_MBTN_ANNOT_LINE_TIP;
	case ID_MBTN_ANNOT_RECT:     return IDS_MBTN_ANNOT_RECT_TIP;
	case ID_MBTN_ANNOT_ECLLIPSE: return IDS_MBTN_ANNOT_ECLLIPSE_TIP;
	case ID_MBTN_ANNOT_POLYLINE: return IDS_MBTN_ANNOT_POLYLINE_TIP;
	case ID_MBTN_ANNOT_POLYGON:  return IDS_MBTN_ANNOT_POLYGON_TIP;
	default:
		return 0;
	}
}








static BOOL _AnnotMenuIconIndexForCmd(UINT uCmd, int* pnIcon)
{
	if (pnIcon == NULL) return FALSE;
	int nIcon = 0;
	switch (uCmd) {
	case ID_MBTN_ANNOT_HILIGHT:  nIcon = ICON_MAINTOOLS_ANNOT_HILIGHT;  break;
	case ID_MBTN_ANNOT_UNDERLINE:nIcon = ICON_MAINTOOLS_ANNOT_UNDERLINE;break;
	case ID_MBTN_ANNOT_STRIKEOUT:nIcon = ICON_MAINTOOLS_ANNOT_STRIKEOUT;break;
	case ID_MBTN_ANNOT_PENCIL:   nIcon = ICON_MAINTOOLS_ANNOT_PENCIL;   break;
	case ID_MBTN_ANNOT_RUBBER:   nIcon = ICON_MAINTOOLS_ANNOT_EREASER;  break;
	case ID_MBTN_ANNOT_NOTE:     nIcon = ICON_MAINTOOLS_ANNOT_STICKENOTE;break;
	case ID_MBTN_ANNOT_LINE:     nIcon = ICON_MAINTOOLS_ANNOT_LINE;     break;
	case ID_MBTN_ANNOT_RECT:     nIcon = ICON_MAINTOOLS_ANNOT_RECT;     break;
	case ID_MBTN_ANNOT_ECLLIPSE: nIcon = ICON_MAINTOOLS_ANNOT_OVAL;     break;
	case ID_MBTN_ANNOT_POLYLINE: nIcon = ICON_MAINTOOLS_ANNOT_POLYLINE; break;
	case ID_MBTN_ANNOT_POLYGON:  nIcon = ICON_MAINTOOLS_ANNOT_POLYGON;  break;
	default:
		return FALSE;
	}
	*pnIcon = nIcon;
	return TRUE;
}












struct _CtxMenuCommandDef
{
	const char* pszName;         
	UINT        uCmd;            
	int         nIconFamily;     
	int         nIcon;           
	BOOL        bRouteByCommand; 
};

static const _CtxMenuCommandDef kCtxMenuCommands[] =
{
	{ "CTX_COPY",         ID_EDIT_COPY,                    -1, 0,                            TRUE  },
	{ "CTX_SELECT_ALL",   ID_EDIT_SELECT_ALL,              -1, 0,                            TRUE  },
	{ "CTX_ZOOM_IN",      ID_VIEWCONTEXT_ZOOMIN,            0, ICON_MAINTOOLS_READ_ZOOMIN,    FALSE },
	{ "CTX_ZOOM_OUT",     ID_VIEWCONTEXT_ZOOMOUT,           0, ICON_MAINTOOLS_READ_ZOOMOUT,   FALSE },
	{ "CTX_FIT_PAGE",     ID_VIEWCONTEXT_FITPAGE,          -1, 0,                            FALSE },
	{ "CTX_ROTATE_LEFT",  ID_VIEWCONTEXT_ROTATEUNCLOCKWISE, 0, ICON_MAINTOOLS_READ_ROTATELEFT,  FALSE },
	{ "CTX_ROTATE_RIGHT", ID_VIEWCONTEXT_ROTATECLOCK,       0, ICON_MAINTOOLS_READ_ROTATERIGHT, FALSE },
	{ "CTX_PROPERTIES",   ID_VIEWCONTEXT_DOCPROPERTIES,    -1, 0,                            FALSE },
	
	{ "CTX_SINGLE_PAGE",           ID_VIEWCONTEXT_SINGLEPAGE,          0, ICON_MAINTOOLS_READ_SINGLEPAGE,   FALSE },
	{ "CTX_SINGLE_SCROLLING",      ID_VIEWCONTEXT_SINGLESCROLLING,     0, ICON_MAINTOOLS_READ_CONTINUE,     FALSE },
	{ "CTX_TWO_PAGE",              ID_VIEWCONTEXT_TWOPAGE,             0, ICON_MAINTOOLS_READ_TWOPAGE,      FALSE },
	{ "CTX_TWO_PAGE_SCROLLING",    ID_VIEWCONTEXT_TWOPAGESCROLLING,    0, ICON_MAINTOOLS_READ_TWOPAGECONTINUE, FALSE },
	{ "CTX_COVER_PAGE",            ID_VIEWCONTEXT_COVERPAGE,           0, ICON_MAINTOOLS_READ_COVERPAGE,    FALSE },
	{ "CTX_ACTUAL_SIZE",           ID_VIEWCONTEXT_ACTUALSIZE,         -1, 0,                            FALSE },
	{ "CTX_FIT_WIDTH",             ID_VIEWCONTEXT_FITWIDTH,           -1, 0,                            FALSE },
	{ "CTX_FIT_HEIGHT",            ID_VIEWCONTEXT_FITHEIGHT,          -1, 0,                            FALSE },
	{ "CTX_PREV_VIEW",             ID_VIEWCONTEXT_PREVIOUSEVIEW,      -1, 0,                            FALSE },
	{ "CTX_NEXT_VIEW",             ID_VIEWCONTEXT_NEXTVIEW,           -1, 0,                            FALSE },
	{ "CTX_SAVE_AS",               ID_VIEWCONTEXT_SAVEAS,             -1, 0,                            FALSE },
	{ "CTX_PRINT",                 ID_VIEWCONTEXT_PRINT,              -1, 0,                            FALSE },
	{ "CTX_OPEN_FOLDER",           ID_VIEWCONTEXT_OPENFOLDER,         -1, 0,                            FALSE },
	{ "CTX_CROSS_READING",         ID_VIEWCONTEXT_CROSSREADING,        0, ICON_MAINTOOLS_READ_CROSSREAD,    FALSE },
	{ "CTX_TRANSLATE_DOC",         ID_VIEWCONTEXT_TRANSDOC,            0, ICON_MAINTOOLS_READ_TRANCDOC,     FALSE },
};








struct _CtxMenuNativeGroupDef
{
	const char* pszName;     
	int         nPopupIndex; 
	const UINT* pMembers;
	int         nMembers;
};

static const UINT kCtxPageDisplayMembers[] =
{
	ID_VIEWCONTEXT_SINGLEPAGE, ID_VIEWCONTEXT_SINGLESCROLLING,
	ID_VIEWCONTEXT_TWOPAGE, ID_VIEWCONTEXT_TWOPAGESCROLLING,
	0, 
	ID_VIEWCONTEXT_COVERPAGE,
};
static const UINT kCtxZoomModeMembers[] =
{
	ID_VIEWCONTEXT_ACTUALSIZE, ID_VIEWCONTEXT_FITPAGE,
	ID_VIEWCONTEXT_FITWIDTH, ID_VIEWCONTEXT_FITHEIGHT,
};

static const _CtxMenuNativeGroupDef kCtxMenuNativeGroups[] =
{
	{ "CTX_PAGE_DISPLAY", 0, kCtxPageDisplayMembers, _countof(kCtxPageDisplayMembers) },
	{ "CTX_ZOOM_MODE",    1, kCtxZoomModeMembers,    _countof(kCtxZoomModeMembers)    },
};

struct _CtxMenuGroupDef
{
	const char* pszName;   
	UINT        uCmd;      
	const UINT* pMembers;
	int         nMembers;
};

static const UINT kCtxMenuMeasureMembers[] =
{
	ID_MBTN_ANNOT_DISTANCE, ID_MBTN_ANNOT_PERIMETER, ID_MBTN_ANNOT_AREA,
};
static const UINT kCtxMenuFreeTextMembers[] =
{
	ID_MBTN_ANNOT_TYPEWRITER, ID_MBTN_ANNOT_TEXTBOX, ID_MBTN_ANNOT_CALLOUT,
};
static const UINT kCtxMenuDrawMembers[] =
{
	ID_MBTN_ANNOT_PENCIL, ID_MBTN_ANNOT_LINE, ID_MBTN_ANNOT_RECT,
	ID_MBTN_ANNOT_ECLLIPSE, ID_MBTN_ANNOT_POLYLINE, ID_MBTN_ANNOT_POLYGON,
};



static const _CtxMenuGroupDef kCtxMenuGroups[] =
{
	{ "ID_MBTN_ANNOT_MEASURE_GRP",  ID_MBTN_ANNOT_MEASURE_GRP,  kCtxMenuMeasureMembers,  _countof(kCtxMenuMeasureMembers)  },
	{ "ID_MBTN_ANNOT_FREETEXT_GRP", ID_MBTN_ANNOT_FREETEXT_GRP, kCtxMenuFreeTextMembers, _countof(kCtxMenuFreeTextMembers) },
	{ "ID_MBTN_ANNOT_DRAW",         ID_MBTN_ANNOT_DRAW,         kCtxMenuDrawMembers,     _countof(kCtxMenuDrawMembers)     },
};

static const _CtxMenuCommandDef* _FindCtxMenuCommand(LPCSTR pszName)
{
	if (pszName == NULL) return NULL;
	for (int i = 0; i < _countof(kCtxMenuCommands); ++i) {
		if (strcmp(kCtxMenuCommands[i].pszName, pszName) == 0) return &kCtxMenuCommands[i];
	}
	return NULL;
}

static const _CtxMenuGroupDef* _FindCtxMenuGroup(LPCSTR pszName)
{
	if (pszName == NULL) return NULL;
	for (int i = 0; i < _countof(kCtxMenuGroups); ++i) {
		if (strcmp(kCtxMenuGroups[i].pszName, pszName) == 0) return &kCtxMenuGroups[i];
	}
	return NULL;
}

static const _CtxMenuNativeGroupDef* _FindCtxMenuNativeGroup(LPCSTR pszName)
{
	if (pszName == NULL) return NULL;
	for (int i = 0; i < _countof(kCtxMenuNativeGroups); ++i) {
		if (strcmp(kCtxMenuNativeGroups[i].pszName, pszName) == 0) return &kCtxMenuNativeGroups[i];
	}
	return NULL;
}


static int _CtxMenuMemberIconIndex(UINT uCmd)
{
	switch (uCmd) {
	case ID_VIEWCONTEXT_SINGLEPAGE:        return ICON_MAINTOOLS_READ_SINGLEPAGE;
	case ID_VIEWCONTEXT_SINGLESCROLLING:   return ICON_MAINTOOLS_READ_CONTINUE;
	case ID_VIEWCONTEXT_TWOPAGE:           return ICON_MAINTOOLS_READ_TWOPAGE;
	case ID_VIEWCONTEXT_TWOPAGESCROLLING:  return ICON_MAINTOOLS_READ_TWOPAGECONTINUE;
	case ID_VIEWCONTEXT_COVERPAGE:         return ICON_MAINTOOLS_READ_COVERPAGE;
	default:                               return 0;
	}
}








static void _CollectMenuLabelsRec(CMenu* pMenu, std::map<UINT, CString>& out)
{
	if (pMenu == NULL) return;
	const int nItems = pMenu->GetMenuItemCount();
	for (int i = 0; i < nItems; ++i) {
		MENUITEMINFO mii = { 0 };
		mii.cbSize = sizeof(MENUITEMINFO);
		mii.fMask = MIIM_FTYPE | MIIM_ID | MIIM_SUBMENU;
		if (!pMenu->GetMenuItemInfo(i, &mii, TRUE)) continue;
		if (mii.fType & MFT_SEPARATOR) continue;
		if (mii.hSubMenu != NULL) {
			_CollectMenuLabelsRec(CMenu::FromHandle(mii.hSubMenu), out);
			continue;
		}
		if (mii.wID == 0) continue;
		CString cs;
		pMenu->GetMenuString(i, cs, MF_BYPOSITION);
		if (!cs.IsEmpty()) out[mii.wID] = cs;
	}
}






static void _CollectMenuLabels(UINT uMenuID, std::map<UINT, CString>& out,
                               std::vector<CString>* pPopupLabels = NULL)
{
	CMenu menu;
	if (!menu.LoadMenu(uMenuID)) return;
	CAmdEdt_LanguageMgr::TranslateMenu(AfxGetResourceHandle(), "AmindPDF",
		menu.GetSafeHmenu(), MAKEINTRESOURCE(uMenuID));
	CMenu* pChild = menu.GetSubMenu(0);
	if (pChild != NULL && pPopupLabels != NULL) {
		const int n = pChild->GetMenuItemCount();
		for (int i = 0; i < n; ++i) {
			MENUITEMINFO mii = { 0 };
			mii.cbSize = sizeof(MENUITEMINFO);
			mii.fMask = MIIM_SUBMENU;
			if (!pChild->GetMenuItemInfo(i, &mii, TRUE)) continue;
			if (mii.hSubMenu == NULL) continue;
			CString cs;
			pChild->GetMenuString(i, cs, MF_BYPOSITION);
			pPopupLabels->push_back(cs);
		}
	}
	_CollectMenuLabelsRec(pChild, out);
	menu.DestroyMenu();
}





static BOOL _NavMenuLabel(UINT uCmd, CString& csOut)
{
	UINT uStr = 0;
	switch (uCmd) {
	case ID_NAVBTN_PAGES:      uStr = IDS_TITLE_NAV_PAGES;          break;
	case ID_NAVBTN_CATALOG:    uStr = IDS_TITLE_NAV_CATALOG;        break;
	case ID_NAVBTN_ANNOTS:     uStr = IDS_TITLE_NAV_ANNOTS;         break;
	case ID_NAVBTN_ATTACHMENT: uStr = IDS_TIP_NAVBTN_ATTACHMENT;    break;
	case ID_NAVBTN_SEARCH:     uStr = IDS_TIP_NAVBTN_SEARCH;        break;
	case ID_NAVBTN_LAYER:      uStr = IDS_TITLE_NAVBTN_LAYER;        break;
	default:
		return FALSE;
	}
	csOut = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStr);
	return !csOut.IsEmpty();
}

void CAmdEdt_PDFView::ShowViewContextMenu(UINT nFlags, CPoint point)
{
	CPoint pt = point;
	ClientToScreen(&pt);

	CAmdEdt_Menu m(this, IDR_MENU_VIEWCONTEXT);
	m.SetMinWidth(CSkinMgr::Get()->m_nContextMenuMinWidth);
	m.SetSubItemMinWidth(CSkinMgr::Get()->m_nContextSubMenuMinWidth);
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	m.UseIcon(TRUE);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	CSkinMgr::Get()->GetContextMenuIcons(ls);
	UINT arrIDs[17] = { ID_VIEWCONTEXT_ZOOMIN,ID_VIEWCONTEXT_ZOOMOUT,ID_VIEWCONTEXT_ROTATECLOCK,
	ID_VIEWCONTEXT_ROTATEUNCLOCKWISE,ID_VIEWCONTEXT_SINGLEPAGE,ID_VIEWCONTEXT_SINGLESCROLLING,
	ID_VIEWCONTEXT_TWOPAGE,ID_VIEWCONTEXT_TWOPAGESCROLLING,ID_VIEWCONTEXT_COVERPAGE,
		ID_VIEWCONTEXT_ACTUALSIZE,ID_VIEWCONTEXT_FITPAGE,ID_VIEWCONTEXT_FITWIDTH,
		ID_VIEWCONTEXT_FITHEIGHT,ID_VIEWCONTEXT_CROSSREADING,ID_VIEWCONTEXT_TRANSDOC,
	ID_VIEWCONTEXT_SAVEAS,ID_VIEWCONTEXT_PRINT };
	UINT arrBmps[17] = { ICON_MAINTOOLS_READ_ZOOMIN,ICON_MAINTOOLS_READ_ZOOMOUT,ICON_MAINTOOLS_READ_ROTATERIGHT,
	ICON_MAINTOOLS_READ_ROTATELEFT,ICON_MAINTOOLS_READ_SINGLEPAGE,ICON_MAINTOOLS_READ_CONTINUE,
	ICON_MAINTOOLS_READ_TWOPAGE,ICON_MAINTOOLS_READ_TWOPAGECONTINUE,ICON_MAINTOOLS_READ_COVERPAGE,
		0,0,0,
		0,ICON_MAINTOOLS_READ_CROSSREAD,ICON_MAINTOOLS_READ_TRANCDOC,
	ICON_CONTEXT_MENU_SAVEAS,ICON_CONTEXT_MENU_PRINT };
	for (int i = 0; i < 17; i++) {
		IPDF_DIBitmap* p = (arrBmps[i] > 0) ?  ls[arrBmps[i] - 1] : NULL;
		m.SetItemIcon(arrIDs[i], p, TRUE);
	}
	

	
	if (m_pViewer) {
		BOOL bPrevView = m_pViewer->ExistPrevView();
		m.EnableMenuItem(ID_VIEWCONTEXT_PREVIOUSEVIEW, bPrevView ? MF_ENABLED : MF_GRAYED);
		BOOL bNextView = m_pViewer->ExistNextView();
		m.EnableMenuItem(ID_VIEWCONTEXT_NEXTVIEW, bNextView ? MF_ENABLED : MF_GRAYED);
		BOOL bTransing = (GetAmdEdtDoc()->GetOpenMemFlags() == OPEN_MEMDOC_FLAG_TRANSDOC_ONLY
			|| GetAmdEdtDoc()->GetOpenMemFlags() == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS);
		if (bTransing) {
			m.EnableMenuItem(ID_VIEWCONTEXT_CROSSREADING, MF_GRAYED);
			m.EnableMenuItem(ID_VIEWCONTEXT_TRANSDOC, MF_GRAYED);
			m.EnableMenuItem(ID_VIEWCONTEXT_SAVEAS, MF_GRAYED);
			m.EnableMenuItem(ID_VIEWCONTEXT_DOCPROPERTIES, MF_GRAYED);
			m.EnableMenuItem(ID_VIEWCONTEXT_PRINT, MF_GRAYED);
		}
		int mode = 0; int facing_count = 0;
		m_pViewer->GetShowMode(&mode, &facing_count);
		if (PDF_SHOWMODE_SINGLE == mode) {
			m.SetItemCheck(ID_VIEWCONTEXT_SINGLEPAGE, TRUE);
		}
		else if (PDF_SHOWMODE_CONTINUOUS == mode) {
			m.SetItemCheck(ID_VIEWCONTEXT_SINGLESCROLLING, TRUE);
		}else if (PDF_SHOWMODE_SINGLE_FACING == mode) {
			m.SetItemCheck(ID_VIEWCONTEXT_TWOPAGE, TRUE);
		}
		else if (PDF_SHOWMODE_CONTINUOUS_FACING == mode) {
			m.SetItemCheck(ID_VIEWCONTEXT_TWOPAGESCROLLING, TRUE);
		}
		int zoom = m_pViewer->GetZoomMode();
		if (ZOOM_MODE_FIT_PAGE == zoom) {
			m.SetItemCheck(ID_VIEWCONTEXT_FITPAGE, TRUE);
		}
		else if (ZOOM_MODE_ACTUAL_SIZE == zoom) {
			m.SetItemCheck(ID_VIEWCONTEXT_ACTUALSIZE, TRUE);
		}
		else if (ZOOM_MODE_FIT_WIDTH == zoom) {
			m.SetItemCheck(ID_VIEWCONTEXT_FITWIDTH, TRUE);
		}
		else if (ZOOM_MODE_FIT_HEIGHT == zoom) {
			m.SetItemCheck(ID_VIEWCONTEXT_FITHEIGHT, TRUE);
		}
		else if (ZOOM_MODE_FIT_VISIBLE == zoom) {
		}
	}
	
	m.AddReleaseCaptureWnd(m_pMainToolBar);
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	m.AddReleaseCaptureWnd(pMFrm->GetToolPane());
	CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)GetParent();
	if (pShowView) {
		CWnd* pNavView = (CWnd*)pShowView->GetNavPanelView();
		if (pNavView && pNavView->IsWindowVisible()) {
			m.AddReleaseCaptureWnd(pNavView);
		}
	}
	
	












	std::vector<UINT> arrInserted;   
	std::vector<UINT> arrAnnotIds;   

	
	auto labelFor = [](UINT uCmd, CString& csOut) -> bool {
		csOut.Empty();
		const UINT uAnnotStr = _AnnotLabelIdForCmd(uCmd);
		if (uAnnotStr > 0) {
			csOut = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uAnnotStr);
			if (!csOut.IsEmpty()) return true;
		}
		if (AmdToolbarLabelFromCmd(uCmd, csOut)) return true;
		if (AmdFileGroupLabelFromCmd(uCmd, csOut)) return true;
		return false;
	};
	auto already = [](const std::vector<UINT>& v, UINT id) {
		return std::find(v.begin(), v.end(), id) != v.end();
	};

	
	
	auto iconFor = [](UINT uCmd) -> IPDF_DIBitmap* {
		int nFam = 0;
		int nIcon = 0;
		if (_AnnotMenuIconIndexForCmd(uCmd, &nIcon)) {
			nFam = 1;
		}
		else if (!AmdToolbarMenuIconFromCmd(uCmd, &nFam, &nIcon) &&
		         !AmdFileGroupMenuIconFromCmd(uCmd, &nFam, &nIcon)) {
			return NULL;   
		}
		CSkinMgr* pSkin = CSkinMgr::Get();
		return (pSkin != NULL) ? pSkin->GetMenuItemIconFor(nFam, nIcon) : NULL;
	};
	auto addSubItem = [&](CAmdEdt_DropItem* pParent, UINT uCmd) {
		CString cs;
		if (!labelFor(uCmd, cs)) {
			
			LPCSTR pszName = AmdUiNameFromCmdID(uCmd);
			if (pszName != NULL) cs = CString(pszName);
		}
		if (cs.IsEmpty()) return;
		CAmdEdt_MenuItem* pSub = (CAmdEdt_MenuItem*)pParent->AddSubItems(cs, uCmd);
		if (pSub == NULL) return;
		IPDF_DIBitmap* pIcon = iconFor(uCmd);
		if (pIcon != NULL) pSub->SetIcon(pIcon, TRUE);   
		arrInserted.push_back(uCmd);
	};

	const BOOL bHasMenuItems = CUiConfigState::HasContextMenuItems();
	if (bHasMenuItems) {
		
		
		std::map<UINT, CString> mapCtxLabels;
		std::vector<CString> arrPopupLabels;   
		_CollectMenuLabels(IDR_MENU_VIEWCONTEXT, mapCtxLabels, &arrPopupLabels);
		_CollectMenuLabels(IDR_POPUP_SELTEXT, mapCtxLabels);

		



		std::set<UINT> emitted;
		std::set<CString> emittedGroups;

		m.RemoveAllTopItems();
		int nIdx = 0;
		BOOL bLastWasSep = FALSE;
		const CStringArray& arrItems = CUiConfigState::ContextMenuItems();
		for (INT_PTR i = 0; i < arrItems.GetSize(); ++i)
		{
			CStringA aName(arrItems.GetAt(i));
			CString csName(aName);
			csName.Trim();
			if (csName.IsEmpty()) continue;

			if (csName == _T("-")) {
				
				if (nIdx == 0 || bLastWasSep) continue;
				m.InsertItem(nIdx++, L"")->SetSep(TRUE);
				bLastWasSep = TRUE;
				continue;
			}
			bLastWasSep = FALSE;

			
			const _CtxMenuNativeGroupDef* pNative = _FindCtxMenuNativeGroup((LPCSTR)aName);
			if (pNative != NULL) {
				if (!emittedGroups.insert(csName).second) continue;
				CString csGroupLabel = csName;
				if (pNative->nPopupIndex >= 0 &&
				    pNative->nPopupIndex < (int)arrPopupLabels.size()) {
					csGroupLabel = arrPopupLabels[pNative->nPopupIndex];
				}
				CAmdEdt_MenuItem* pParent =
					(CAmdEdt_MenuItem*)m.InsertItem(nIdx++, csGroupLabel);
				if (pParent == NULL) continue;
				for (int k = 0; k < pNative->nMembers; ++k) {
					const UINT uMember = pNative->pMembers[k];
					if (uMember == 0) {   
						pParent->AddSubItems(L"", 0)->SetSep(TRUE);
						continue;
					}
					if (!emitted.insert(uMember).second) continue;   
					CString csMember;
					std::map<UINT, CString>::const_iterator it = mapCtxLabels.find(uMember);
					if (it != mapCtxLabels.end()) csMember = it->second;
					if (csMember.IsEmpty()) csMember = csName;
					CAmdEdt_MenuItem* pSub =
						(CAmdEdt_MenuItem*)pParent->AddSubItems(csMember, uMember);
					if (pSub == NULL) continue;
					const int nIcon = _CtxMenuMemberIconIndex(uMember);
					if (nIcon > 0 && CSkinMgr::Get() != NULL) {
						IPDF_DIBitmap* pSubIcon =
							CSkinMgr::Get()->GetMenuItemIconFor(0, nIcon);
						if (pSubIcon != NULL) pSub->SetIcon(pSubIcon, TRUE);
					}
				}
				continue;
			}

			
			const _CtxMenuGroupDef* pGroup = _FindCtxMenuGroup((LPCSTR)aName);
			if (pGroup != NULL) {
				if (!emittedGroups.insert(csName).second) continue;
				CString csGroupLabel;
				if (!labelFor(pGroup->uCmd, csGroupLabel)) csGroupLabel = csName;
				CAmdEdt_MenuItem* pParent =
					(CAmdEdt_MenuItem*)m.InsertItem(nIdx++, csGroupLabel);
				if (pParent == NULL) continue;
				pParent->SetCmdID(pGroup->uCmd);
				emitted.insert(pGroup->uCmd);
				IPDF_DIBitmap* pGroupIcon = iconFor(pGroup->uCmd);
				if (pGroupIcon != NULL) pParent->SetIcon(pGroupIcon, TRUE);

				for (int k = 0; k < pGroup->nMembers; ++k) {
					const UINT uMember = pGroup->pMembers[k];
					if (!emitted.insert(uMember).second) continue;   
					CString csMember;
					int nMemberIcon = 0;
					
					if (!AmdAnnotSubMenuInfo(uMember, csMember, &nMemberIcon) ||
					    csMember.IsEmpty()) {
						if (!labelFor(uMember, csMember)) continue;
					}
					CAmdEdt_MenuItem* pSub =
						(CAmdEdt_MenuItem*)pParent->AddSubItems(csMember, uMember);
					if (pSub == NULL) continue;
					int nFam = 1;
					int nIcon = nMemberIcon;
					if (nIcon <= 0 && !_AnnotMenuIconIndexForCmd(uMember, &nIcon)) {
						if (!AmdToolbarMenuIconFromCmd(uMember, &nFam, &nIcon)) nIcon = 0;
					}
					IPDF_DIBitmap* pSubIcon = (nIcon > 0 && CSkinMgr::Get() != NULL)
						? CSkinMgr::Get()->GetMenuItemIconFor(nFam, nIcon) : NULL;
					if (pSubIcon != NULL) pSub->SetIcon(pSubIcon, TRUE);
					arrInserted.push_back(uMember);
					arrAnnotIds.push_back(uMember);
				}
				continue;
			}

			
			const _CtxMenuCommandDef* pCtx = _FindCtxMenuCommand((LPCSTR)aName);
			if (pCtx != NULL) {
				if (!emitted.insert(pCtx->uCmd).second) continue;   
				CString csLabel = csName;
				std::map<UINT, CString>::const_iterator it = mapCtxLabels.find(pCtx->uCmd);
				if (it != mapCtxLabels.end()) csLabel = it->second;
				CAmdEdt_DropItem* pItem = m.InsertItem(nIdx++, csLabel);
				if (pItem == NULL) continue;
				pItem->SetCmdID(pCtx->uCmd);
				if (pCtx->nIcon > 0 && pCtx->nIconFamily >= 0 && CSkinMgr::Get() != NULL) {
					IPDF_DIBitmap* pIcon = CSkinMgr::Get()->GetMenuItemIconFor(
						pCtx->nIconFamily, pCtx->nIcon);
					if (pIcon != NULL) ((CAmdEdt_MenuItem*)pItem)->SetIcon(pIcon, TRUE);
				}
				
				
				if (pCtx->bRouteByCommand) arrInserted.push_back(pCtx->uCmd);
				continue;
			}

			
			UINT uCmd = 0;
			if (!AmdUiCmdIDFromName((LPCSTR)aName, uCmd)) continue;
			if (!emitted.insert(uCmd).second) continue;   
			CString csLabel;
			if (!labelFor(uCmd, csLabel) && !_NavMenuLabel(uCmd, csLabel)) {
				LPCSTR pszFallback = AmdUiNameFromCmdID(uCmd);
				if (pszFallback != NULL) csLabel = CString(pszFallback);
			}
			if (csLabel.IsEmpty()) continue;
			CAmdEdt_DropItem* pItem = m.InsertItem(nIdx++, csLabel);
			if (pItem == NULL) continue;
			pItem->SetCmdID(uCmd);
			IPDF_DIBitmap* pIcon = iconFor(uCmd);
			if (pIcon != NULL) ((CAmdEdt_MenuItem*)pItem)->SetIcon(pIcon, TRUE);
			arrInserted.push_back(uCmd);

			int nAnnotIcon = 0;
			CString csSubLabel;
			if (_AnnotMenuIconIndexForCmd(uCmd, &nAnnotIcon) ||
			    AmdAnnotSubMenuInfo(uCmd, csSubLabel, NULL)) {
				arrAnnotIds.push_back(uCmd);
			}
		}

		
		if (m_pViewer) {
			const int zoom = m_pViewer->GetZoomMode();
			if (ZOOM_MODE_FIT_PAGE == zoom) m.SetItemCheck(ID_VIEWCONTEXT_FITPAGE, TRUE);
			else if (ZOOM_MODE_ACTUAL_SIZE == zoom) m.SetItemCheck(ID_VIEWCONTEXT_ACTUALSIZE, TRUE);
			else if (ZOOM_MODE_FIT_WIDTH == zoom) m.SetItemCheck(ID_VIEWCONTEXT_FITWIDTH, TRUE);
			else if (ZOOM_MODE_FIT_HEIGHT == zoom) m.SetItemCheck(ID_VIEWCONTEXT_FITHEIGHT, TRUE);
			if (GetAmdEdtDoc() != NULL) {
				const int nOpenFlags = GetAmdEdtDoc()->GetOpenMemFlags();
				if (nOpenFlags == OPEN_MEMDOC_FLAG_TRANSDOC_ONLY
				    || nOpenFlags == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS) {
					m.EnableMenuItem(ID_VIEWCONTEXT_DOCPROPERTIES, MF_GRAYED);
				}
			}
		}
	}
	else if (CUiConfigState::ContextMenuAnnotateFirst() ||
	         CUiConfigState::ContextMenuButtons().GetSize() > 0) {
		int nIdx = 0;
		if (CUiConfigState::ContextMenuAnnotateFirst()) {
			const UINT kTop[] = {
				ID_MBTN_ANNOT_HILIGHT, ID_MBTN_ANNOT_UNDERLINE, ID_MBTN_ANNOT_STRIKEOUT,
			};
			for (int i = 0; i < (int)(sizeof(kTop) / sizeof(kTop[0])); ++i) {
				CString cs;
				labelFor(kTop[i], cs);
				CAmdEdt_DropItem* pItem = m.InsertItem(nIdx++, cs);
				pItem->SetCmdID(kTop[i]);
				IPDF_DIBitmap* pIcon = iconFor(kTop[i]);
				if (pIcon != NULL) m.SetItemIcon(kTop[i], pIcon, TRUE);   
				arrInserted.push_back(kTop[i]);
				arrAnnotIds.push_back(kTop[i]);
			}
		}

		
		if (CUiConfigState::ContextMenuAnnotateFirst()) {
			const UINT kExtras[] = {
				ID_MBTN_ANNOT_PENCIL, ID_MBTN_ANNOT_RUBBER, ID_MBTN_ANNOT_NOTE,
				ID_MBTN_ANNOT_LINE, ID_MBTN_ANNOT_RECT, ID_MBTN_ANNOT_ECLLIPSE,
				ID_MBTN_ANNOT_POLYLINE, ID_MBTN_ANNOT_POLYGON,
			};
			const CString csMore =
				CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UICONFIG_MORE_ANNOT);
			CAmdEdt_DropItem* pMore = m.InsertItem(nIdx++, csMore);
			for (int i = 0; i < (int)(sizeof(kExtras) / sizeof(kExtras[0])); ++i) {
				addSubItem(pMore, kExtras[i]);
				arrAnnotIds.push_back(kExtras[i]);
			}
		}

		
		
		
		std::vector<UINT> arrTools;
		const CStringArray& arrCfg = CUiConfigState::ContextMenuButtons();
		for (INT_PTR i = 0; i < arrCfg.GetSize(); ++i) {
			UINT uCmd = 0;
			CStringA aName(arrCfg.GetAt(i));
			if (!AmdUiCmdIDFromName((LPCSTR)aName, uCmd)) continue;
			if (already(arrInserted, uCmd)) continue;   
			if (already(arrTools, uCmd)) continue;
			arrTools.push_back(uCmd);
		}
		if (!arrTools.empty()) {
			const CString csMoreTools =
				CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UICONFIG_MORE_TOOLS);
			CAmdEdt_DropItem* pMoreTools = m.InsertItem(nIdx++, csMoreTools);
			for (size_t i = 0; i < arrTools.size(); ++i) {
				addSubItem(pMoreTools, arrTools[i]);
			}
		}

		if (!arrInserted.empty()) {
			m.InsertItem(nIdx++, L"")->SetSep(TRUE);
		}
	}

	





	if (!arrInserted.empty() && GetAmdEdtDoc() != NULL) {
		BOOL bModify = FALSE, bInsertDelRotate = FALSE, bCommentSign = FALSE;
		BOOL bFillFormSign = FALSE, bCopyText = FALSE, bContentAccess = FALSE;
		BOOL bAnyExceptExtractPages = FALSE;
		GetAmdEdtDoc()->GetPerms(bModify, bInsertDelRotate, bCommentSign,
		                         bFillFormSign, bCopyText, bContentAccess,
		                         bAnyExceptExtractPages);
		if (!bCommentSign) {
			for (size_t i = 0; i < arrAnnotIds.size(); ++i) {
				m.EnableMenuItem(arrAnnotIds[i], MF_GRAYED);
			}
		}
	}

	
	
	
	
	amdui::AppendPluginMenuItems(m, AMDUI_CTX_DOCVIEW);

	
	m.AppendMenuItem(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RUN_MENU),
	                 ID_VIEWCONTEXT_RUNBPLUGIN);

	UINT uCmd = m.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);
	
	
	if (uCmd > 0 && !amdui::InvokeMenuById(uCmd)) {
		if (std::find(arrInserted.begin(), arrInserted.end(), uCmd) != arrInserted.end()) {
			
			SendMessage(WM_COMMAND, uCmd);
		}
		else switch (uCmd)
		{
		case ID_VIEWCONTEXT_RUNBPLUGIN:
		{
			CString csPath = GetAmdEdtDoc()->GetPath();
			if (GetAmdEdtDoc()->IsMemDoc() || csPath.IsEmpty())
			{
				AfxMessageBox(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RUN_NEED_SAVE),
				              MB_ICONINFORMATION | MB_OK);
				break;
			}
			amdplugin::RunTaskPluginForFile(this, csPath);
			break;
		}
		case ID_VIEWCONTEXT_CROSSREADING:
			OnCrossReading();
			break;
		case ID_VIEWCONTEXT_TRANSDOC:
			OnTransDoc();
			break;
		case ID_VIEWCONTEXT_ZOOMIN:
			OnZoomIn();
			break;
		case ID_VIEWCONTEXT_ZOOMOUT:
		{
			OnZoomOut();
			break;
		}

		case ID_VIEWCONTEXT_ROTATECLOCK:
		{
			m_nRotate = (++m_nRotate) % 4;
			m_pViewer->SetRotate(m_nRotate);
			GotoPage(m_iCurPageView);
			
			break;
		}
		case ID_VIEWCONTEXT_ROTATEUNCLOCKWISE:
		{
			int n = --m_nRotate;
			if (n < 0) {
				n = 3;
			}
			m_nRotate = (n) % 4;
			m_pViewer->SetRotate(m_nRotate);
			GotoPage(m_iCurPageView);
			
			break;
		}
		case ID_VIEWCONTEXT_SINGLEPAGE:
		{
			ChangeShowMode(PDF_SHOWMODE_SINGLE, 1);
			break;
		}
		case ID_VIEWCONTEXT_SINGLESCROLLING:
		{
			ChangeShowMode(PDF_SHOWMODE_CONTINUOUS, 1);
			break;
		}
		case ID_VIEWCONTEXT_TWOPAGE:
		{
			ChangeShowMode(PDF_SHOWMODE_SINGLE_FACING, 2);
			break;
		}
		case ID_VIEWCONTEXT_TWOPAGESCROLLING:
		{
			ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
			break;
		}
		case ID_VIEWCONTEXT_COVERPAGE:
		{
			SetCoverPage(TRUE);
			ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
			break;
		}
		case ID_VIEWCONTEXT_FITPAGE:
		{
			ZoomTo(ZOOM_MODE_FIT_PAGE, 1);
			break;
		}
		case ID_VIEWCONTEXT_ACTUALSIZE:
		{
			ZoomTo(ZOOM_MODE_ACTUAL_SIZE, 1);
			break;
		}
		case ID_VIEWCONTEXT_FITWIDTH:
		{
			ZoomTo(ZOOM_MODE_FIT_WIDTH, 1);
			break;
		}
		case ID_VIEWCONTEXT_FITHEIGHT:
		{
			ZoomTo(ZOOM_MODE_FIT_HEIGHT, 1);
			break;
		}
		case ID_VIEWCONTEXT_NEXTVIEW:
		{
			if (m_pViewer) {
				m_pViewer->NextView();
				SetScrolls();
				this->Invalidate();
			}
		}
		break;
		case ID_VIEWCONTEXT_PREVIOUSEVIEW:
		{
			if (m_pViewer) {
				m_pViewer->PrevView();
				SetScrolls();
				this->Invalidate();
			}
			break;
		}
		case ID_VIEWCONTEXT_SAVEAS:
		{
			GetAmdEdtDoc()->SaveAs();
			break;
		}
		case ID_VIEWCONTEXT_OPENFOLDER:
		{
			CString csFile = GetAmdEdtDoc()->GetPath();
			int nPos = csFile.ReverseFind(L'\\');
			if (nPos > 0) {
				CString csParam(L"/select,");
				csParam += csFile;
				ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);
			}
			break;
		}
		case ID_VIEWCONTEXT_DOCPROPERTIES:
		{
			OnTabmenuProperties();
			break;
		}
		case ID_VIEWCONTEXT_PRINT:
			OnFilePrint();
			break;
		default:
			break;
		}
	}








	





























































































































































}
static CString _GetDocTitle(CString csPath) {
	CString cs;
	int nPos = csPath.ReverseFind(L'.');
	int nPos2 = csPath.ReverseFind(L'\\');
	if (nPos > 0 && nPos2 > 0) {
		cs = csPath.Mid(nPos2 + 1, nPos - nPos2 - 1);
	}
	return cs;
}

void CAmdEdt_PDFView::OnCrossReading()
{
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	CSelectCrossingFile dlg;
	if (IDOK == dlg.DoModal()) {
		CString csLeft, csRight;
		CStringA csPwd1, csPwd2;
		dlg.GetSelFiles(csLeft, csPwd1, csRight, csPwd2);
		if (!csLeft.IsEmpty() && !csRight.IsEmpty() && 0 != csLeft.Compare(csRight)) {
			int nTimes = 0;
			int nRet = -1;
			IPDF_Document* pLeftPDDoc = PDSDK_NewDocument();
			if (pLeftPDDoc) {
				nRet = pLeftPDDoc->Open(csLeft);
				if (PDF_OPEN_ERROR_PASSWORD == nRet) {
					if (!csPwd1.IsEmpty()) {
						pLeftPDDoc->InputPassword(csPwd1);
					}
					else {
						pLeftPDDoc->Close();
						PDSDK_ReleaseDocument(pLeftPDDoc);
						return;
					}
				}
				int nLeftPages = pLeftPDDoc->GetPageCount();
				if (0 == nLeftPages) {
					pLeftPDDoc->Close();
					PDSDK_ReleaseDocument(pLeftPDDoc);
					return;
				}
				IPDF_Document* pRPDDoc = PDSDK_NewDocument();
				if (pRPDDoc) {
					nRet = pRPDDoc->Open(csRight);
					if (PDF_OPEN_ERROR_PASSWORD == nRet) {
						if (!csPwd1.IsEmpty()) {
							pRPDDoc->InputPassword(csPwd2);
						}
						else {
							pRPDDoc->Close();
							PDSDK_ReleaseDocument(pRPDDoc);
							return;
						}
					}
					int nRPages = pRPDDoc->GetPageCount();
					if (0 == nRPages) {
						pRPDDoc->Close();
						PDSDK_ReleaseDocument(pRPDDoc);
						return;
					}
					
					CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CROSS);
					CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
					uiProgress.SetRange(0, nRPages, 1);
					uiProgress.SetText(csTip);
					uiProgress.GoModal();
					
					
					IPDF_PageOrganizer* pPPO = pLeftPDDoc->GetPageOrganizer();
					if (pPPO) {
						BOOL bCancelled = FALSE;
						for (int i = 0; i < nRPages; i++) {
							if (uiProgress.Cancelled()) {
								bCancelled = TRUE;
								break;
							}
							uiProgress.SetPos(i + 1);

							int pPages[1];
							pPages[0] = i;
							int nInsertAt = 2 * i + 1;
							if (nInsertAt >= nLeftPages) {
								nInsertAt = 2 * i;
							}
							pPPO->InsertPagesFrom(nInsertAt, pRPDDoc, pPages, 1);
						}
						pPPO->Release();

						pRPDDoc->Close();
						PDSDK_ReleaseDocument(pRPDDoc);
						if (bCancelled) {
							return;
						}
						CString csT1 = _GetDocTitle(csLeft);
						CString csT2 = _GetDocTitle(csRight);
						CString csTwo;
						csTwo.Format(L"-%s-%s", csT1, csT2);
						CString csT = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CROSS);
						csT += csTwo;
				
						theApp.OpenMemDoc(pLeftPDDoc, csT);
				
						
						
						if (pMFrm) {
							CMDIChildWnd* pChildWnd = pMFrm->MDIGetActive();
							if (NULL == pChildWnd) {
								return;
							}
							CDocument* pDoc = pChildWnd->GetActiveDocument();
							if (pDoc) {
								CAmdEdt_PDFView* pFindView = NULL;
								POSITION pos = pDoc->GetFirstViewPosition();
								while (pos) {
									CView* pView = pDoc->GetNextView(pos);
									if (pView && pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
										CAmindPDFView* p = (CAmindPDFView*)pView;
										CAmdEdt_PDFView* pPDFView = p->GetPDFView();
										if (pPDFView) {
											pFindView = pPDFView;
											break;
										}
									}
								}
								if (pFindView) {
									pFindView->ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
								}
							}

						}
						
					}
					
				}
			}
		}
	}
}


static void _TrimDocToPageRange(IPDF_Document* pDoc, int nFrom, int nTo)
{
	if (!pDoc) {
		return;
	}
	int nTotal = pDoc->GetPageCount();
	if (nTotal <= 0) {
		return;
	}
	if (nFrom < 1) nFrom = 1;
	if (nTo > nTotal) nTo = nTotal;
	if (nFrom > nTo) return;
	if (nFrom == 1 && nTo == nTotal) return;
	IPDF_PageOrganizer* pPPO = pDoc->GetPageOrganizer();
	if (!pPPO) {
		return;
	}
	if (nTo < nTotal) {
		pPPO->DeletePages(nTo, nTotal - nTo);      
	}
	if (nFrom > 1) {
		pPPO->DeletePages(0, nFrom - 1);            
	}
	pPPO->Release();
}

void CAmdEdt_PDFView::OnTransDoc()
{

	if (!theApp.IsLogin()) {
		theApp.DoLogin();
		return;
	}
	
	
	if (m_pAmdEdtDoc->IsMemDoc()) {
		CString csT = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MBTN_VIEW_TRANSDOC_TIP);
		CString csPrompt;
		if (OPEN_MEMDOC_FLAG_NONE != m_pAmdEdtDoc->GetOpenMemFlags()) {
			csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TRANSLATED_PDF);
		}
		else {
			csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TRANSLATED_SAVE_MEMPDF);
		}
		CAmdEdt_PromptDlg dlg(csT, csPrompt, this);
		dlg.DoModal();
		return;
	}



	int nPages = m_pAmdEdtDoc->GetPageCount();
	CString csPath = m_pAmdEdtDoc->GetPath();
	CString csTitle = m_pAmdEdtDoc->GetTitle();

	
	CAmdEdt_TransModeDlg dlg;
	dlg.SetFile(csPath, nPages);
	if (IDOK != dlg.DoModal()) {
		return;
	}
	int nMode = dlg.GetOutputMode();
	m_nTransDocSession = dlg.GetTransDocSessionLeft();
	{
		CAmdEdt_RegisterMgr regLang;
		regLang.WriteProfileInt(L"TransSession", L"nLangTo", dlg.GetTranslateLang());
	}
	
	int nPageFrom = dlg.GetPageFrom();
	int nPageTo = dlg.GetPageTo();
	if (nPages > 0) {
		if (nPageFrom < 1) nPageFrom = 1;
		if (nPageFrom > nPages) nPageFrom = nPages;
		if (nPageTo < nPageFrom) nPageTo = nPageFrom;
		if (nPageTo > nPages) nPageTo = nPages;
	}
	

	IPDF_Document* pDestDoc = PDSDK_NewDocument();
	if (!csPath.IsEmpty()) {
		CString csPwd = m_pAmdEdtDoc->GetPassword();
		if (!csPwd.IsEmpty()) {
			pDestDoc->InputPassword(_UnicodeToUtf8(csPwd));
		}
		pDestDoc->Open(csPath);
		_TrimDocToPageRange(pDestDoc, nPageFrom, nPageTo);
	}
	else {
		IPDF_PageOrganizer* pPPO = pDestDoc->GetPageOrganizer();
		if (pPPO) {
			int nCount = (nPages > 0) ? (nPageTo - nPageFrom + 1) : 0;
			if (nCount > 0) {
				int* pages = new int[nCount];
				for (int i = 0; i < nCount; i++) {
					pages[i] = nPageFrom - 1 + i;
				}
				pPPO->InsertPagesFrom(0, m_pAmdEdtDoc->GetPDDoc(), pages, nCount);
				delete[] pages;
			}
			pPPO->Release();
		}
	}

	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (nMode == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS) {
		
		IPDF_Document* pRDoc = PDSDK_NewDocument();
		IPDF_PageOrganizer* pCopyOrg = pRDoc->GetPageOrganizer();
		if (pCopyOrg) {
			int nSrcPages = pDestDoc->GetPageCount();
			if (nSrcPages > 0) {
				int* pages = new int[nSrcPages];
				for (int i = 0; i < nSrcPages; i++) {
					pages[i] = i;
				}
				pCopyOrg->InsertPagesFrom(0, pDestDoc, pages, nSrcPages);
				delete[] pages;
			}
			pCopyOrg->Release();
		}

		int nLeftPages = pDestDoc->GetPageCount();
		int nRPages = pRDoc->GetPageCount();
		
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CROSS);
		CAmdEdt_ProgressPanel uiProgress(pMFrm, csTip);
		uiProgress.SetRange(0, nRPages, 1);
		uiProgress.SetText(csTip);
		uiProgress.GoModal();

		
		IPDF_PageOrganizer* pPPO = pDestDoc->GetPageOrganizer();
		if (pPPO) {
			BOOL bCancelled = FALSE;
			for (int i = 0; i < nRPages; i++) {
				if (uiProgress.Cancelled()) {
					bCancelled = TRUE;
					break;
				}
				uiProgress.SetPos(i + 1);

				int pPages[1];
				pPages[0] = i;
				int nInsertAt = 2 * i + 1;
				if (nInsertAt >= nLeftPages) {
					nInsertAt = 2 * i;
				}
				pPPO->InsertPagesFrom(nInsertAt, pRDoc, pPages, 1);
			}
			pPPO->Release();

			pRDoc->Close();
			PDSDK_ReleaseDocument(pRDoc);
			if (bCancelled) {
				return;
			}
		}

	}
	CString csPrefix = L"[Traslated]";
	CString csT = csPrefix + csTitle;
	theApp.OpenMemDoc(pDestDoc, csT, nMode);

	
	if (nMode == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS) {
		if (pMFrm) {
			CMDIChildWnd* pChildWnd = pMFrm->MDIGetActive();
			if (NULL == pChildWnd) {
				return;
			}
			CDocument* pDoc = pChildWnd->GetActiveDocument();
			if (pDoc) {
				CAmdEdt_PDFView* pFindView = NULL;
				POSITION pos = pDoc->GetFirstViewPosition();
				while (pos) {
					CView* pView = pDoc->GetNextView(pos);
					if (pView && pView->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
						CAmindPDFView* p = (CAmindPDFView*)pView;
						CAmdEdt_PDFView* pPDFView = p->GetPDFView();
						if (pPDFView) {
							pFindView = pPDFView;
							break;
						}
					}
				}
				if (pFindView) {
					pFindView->ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
				}
			}

		}
	}

	
}

void CAmdEdt_PDFView::TransDoc()
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"TransSession";
	
	m_nTransDocSession = Reg.GetProfileInt(csSeg, L"nLeftSession", 100);

	
	BOOL bCross = FALSE;
	if ((((CAmindPDFDoc*)GetAmdEdtDoc())->GetOpenMemFlags()) == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS){
		bCross = TRUE;
	}

	BOOL bNoSess = FALSE;
	ITranslateService* pTrans = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Translate() : NULL;
	if (pTrans == NULL) {
		PostMessage(MSG_FINISH_TRANS_DOC, (WPARAM)0, (LPARAM)0);
		return;
	}
	int nPages = m_pAmdEdtDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		if (m_nTransDocSession <= 0) {
			bNoSess = TRUE;
			break;
		}
		if (m_bTransCanceled) {
			break;
		}
		if (bCross && (i % 2) == 0) {
			continue;
		}
		CAmdEdt_PageViewImpl* pPV = GetPageView(i);
		IPDF_Page* pDestPage = pPV->GetPDPage();
		pDestPage->ParseContent();
		int iLanTo = (int)CAmdEdt_LanguageMgr::GetCurrrentLanguage();
		iLanTo = Reg.GetProfileInt(L"TransSession", L"nLangTo", iLanTo);

		if (pTrans->TranslateDocumentPage(m_pAmdEdtDoc->GetPDDoc(), i, m_pAmdEdtDoc->GetPDDoc(), pDestPage, ENGINE_TRANS_AI, 0, iLanTo)) {
			PostMessage(MSG_FINISH_TRANS_PAGE, (WPARAM)pPV, (LPARAM)pPV);
			
			
			
			
			if (--m_nTransDocSession > 0) {
				Reg.WriteProfileInt(csSeg, L"nLeftSession", m_nTransDocSession);
			}
			else {
				bNoSess = TRUE;
				break;
			}
			
		}
		else {
			
			m_iTransFailedStart = i;
			break;
		}
		if (m_bTransCanceled) {
			break;
		}
	}
	
	

	if (bNoSess) {
		
	}

	PostMessage(MSG_FINISH_TRANS_DOC, (WPARAM)0, (LPARAM)0);

}

LRESULT CAmdEdt_PDFView::OnFinishTransDoc(WPARAM wParam, LPARAM lParam)
{
	KillTimer(TIMER_DRAW_PROG);
	

	
	
	if (m_iTransFailedStart >= 0) {
	}

	return 1L;
}

LRESULT CAmdEdt_PDFView::OnFinishTransPage(WPARAM wParam, LPARAM lParam){

	CAmdEdt_PageViewImpl* pPV = (CAmdEdt_PageViewImpl*)wParam;
	if (pPV) {
		pPV->SetShowBlank(FALSE);
		m_pViewer->SetRedrawFlag();
		
		GotoPage(GetPageViewIndex(pPV));
	}

	return 1L;
}
BOOL CAmdEdt_PDFView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) {
	
	if (m_bDocHasFormFields) {
		LPCTSTR idCursor = IDC_ARROW;
		switch (m_nFormCursorType) {
		case 1: idCursor = IDC_SIZENESW; break;
		case 2: idCursor = IDC_SIZENWSE; break;
		case 3: idCursor = IDC_IBEAM; break;
		case 4: idCursor = IDC_SIZEWE; break;
		case 5: idCursor = IDC_HAND; break;
		default: break;
		}
		::SetCursor(::LoadCursor(NULL, idCursor));
		return TRUE;
	}

	
	
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	
	
	CAmdEdt_FreeTextTool* pFt = AmdEdt_AsFreeTextTool(pCurTool);
	if (pFt != NULL && pFt->IsEditing()) {
		::SetCursor(::LoadCursor(NULL, IDC_IBEAM));
		return TRUE;
	}
	if (pCurTool != NULL && 0 == strcmp(pCurTool->GetName(), TNAME_HAND)) {
		








		CPoint pt;
		::GetCursorPos(&pt);
		ScreenToClient(&pt);
		CAmdEdt_PageViewImpl* pPageView = GetPageView(pt);
		if (pPageView != NULL) {
			iAmdEdt_MousePointHandler* pAnnotMgr =
				theApp.GetMousePointHandlerByType(MPTH_NAME_ANNOT);
			if (pAnnotMgr != NULL && pAnnotMgr->GetObjectAtPoint(pPageView, pt) != NULL) {
				return TRUE;
			}
		}
		::SetCursor(AfxGetApp()->LoadCursor(IDC_CUR_HAND));
		return TRUE;
	}
	return 0;
	
}
void CAmdEdt_PDFView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	if (0 == cx || 0 == cy) {
		return;
	}
	CRect rcClient;
	this->GetClientRect(&rcClient);
	
	if (m_pViewer) {
		m_pViewer->SetSize(rcClient.Width(), rcClient.Height());
	}
	this->SetScrolls();

	CenterMainToolbar();

	

















	if (m_pMainToolBar != NULL) {
		CMainFrame* pFrm = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
		if (pFrm != NULL && pFrm->GetActivePDFView() == this) {
			pFrm->CenterToolGroupTabsToView(this);
		}
	}

	if (m_pFloatBar) {
		int w, h;
		m_pFloatBar->CalcSize(w, h);
		CRect rcBar = rcClient;
		rcBar.bottom -= 12;
		rcBar.top = rcBar.bottom - h;
		rcBar.right = rcBar.right - 12;
		rcBar.left = rcBar.right - w;
		m_pFloatBar->MoveWindow(rcBar);
		m_rcFloatBar = rcBar;
	}
	if (m_pNumPane) {
		int w, h;
		m_pNumPane->CalcSize(w, h);
		CRect rcBar = rcClient;
		rcBar.bottom -= 12;
		rcBar.top = rcBar.bottom - h;
		rcBar.right = rcBar.right - 12;
		rcBar.left = rcBar.right - w;
		
		m_pNumPane->MoveWindow(rcBar);
	}

	













	amdfloatbars::SyncToMainFrame();
	
	CenterMainToolbar();
}


void CAmdEdt_PDFView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 0x5A70) {
		KillTimer(nIDEvent);
		if (m_bSigNoticePending && m_pAmdEdtDoc && m_pAmdEdtDoc->GetPDDoc()) {
			std::vector<DigitalSignatureItem> items;
			CollectDocumentSignatures(m_pAmdEdtDoc->GetPDDoc(), items);
			m_bSigNoticePending = FALSE;
			CSignatureOpenNoticeDlg dlg(items, this);
			if (dlg.DoModal() == IDOK) OnDigitalSignPanel();
		}
		m_bSigNoticePending = FALSE;
		return;
	}
	if (nIDEvent == PROGRASIVERENDERTIMER) {
		
		
		
		
		
		
			m_pViewer->ContinueRendering();
		
		
		Invalidate();
		UpdateWindow();
	}
	else if (nIDEvent == TIMER_CARET) {
		if (m_pCaret) {
			m_pCaret->Update();
		}
	}
	else if (nIDEvent == ADDVIEWRECODETIMER) {
		if (m_bCanRecord) {
			if (m_pViewer) {
				m_pViewer->AddViewRecords();
			}	
			m_bCanRecord = FALSE;
		}
		
		KillTimer(ADDVIEWRECODETIMER);
	}
	else if (nIDEvent == TIMER_SHOWWELCOMEDLG) {







	}
	else if (nIDEvent == TIMER_DRAW_PROG) {
		m_nProgAngle += 10;
		m_nProgAngle %= 360;
		Invalidate();
	}
	else if (nIDEvent == TIMER_FT_CARET) {
		




		iAmdEdt_Tool* pTool = theApp.GetCurTool();
		CAmdEdt_FreeTextTool* pFT = AmdEdt_AsFreeTextTool(pTool);
		if (pFT) {
			pFT->OnCaretTimer();
		}
	}
	CView::OnTimer(nIDEvent);
}



void CAmdEdt_PDFView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	






	unsigned long nCanvasWidth = 0;
	unsigned long nCanvasHeight = 0;
	m_pViewer->GetScrollMaxRange(&nCanvasWidth, &nCanvasHeight);
	CRect rc;
	GetClientRect(&rc);

	int nOldPosY = m_pViewer->GetCurScrollPosY();
	switch (nSBCode) {
	case SB_LINEDOWN:
		m_pViewer->Scroll(0, m_nScrollStep_Y);

		break;
	case SB_LINEUP:
		m_pViewer->Scroll(0, -m_nScrollStep_Y);

		break;
	case SB_PAGEDOWN:
		

		break;
	case SB_PAGEUP:
		

		break;
	case SB_BOTTOM:

		m_pViewer->ScrollToPosY(nCanvasHeight - rc.Height());
		break;

	case SB_TOP:

		m_pViewer->ScrollToPosY(0);
		break;
	case SB_THUMBTRACK:
	{


		
		unsigned long pos = m_pVScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosY(pos);
		break;
	}
	case SB_THUMBPOSITION:
	{

		
		unsigned long pos = m_pVScrollBar->GetScrollPos();
		m_pViewer->ScrollToPosY(pos);
		break;
	}
	default:
		break;
	}


	if (nOldPosY == m_pViewer->GetCurScrollPosY())
		return;

	m_bCanRecord = TRUE;
	





	Invalidate();
	UpdateWindow();
	CalcCurPageView();
	theApp.OnGotoPage(m_iCurPageView);
	{ iAmdEdt_PageView* pSurfaceView = GetPageView(m_iCurPageView); if (pSurfaceView) theApp.NotifySurfaceActiveViewChanged(pSurfaceView); }
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	pMainFrm->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
	CView::OnVScroll(nSBCode, nPos, pScrollBar);
}


void CAmdEdt_PDFView::OnEditCopy()
{
	if (m_iCurPageView < 0) {
		return;
	}
	if (m_pFocusedPopup && m_pFocusedPopup->IsWindowVisible()) {
		m_pFocusedPopup->OnEditCopy();
		return;
	}
	
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		const char* pszName = pCurTool->GetName();
		if (0 == strcmp(pszName, TNAME_SELECTTEXT)) {
			unsigned int per = this->GetAmdEdtDoc()->GetPDDoc()->GetPermission();
			BOOL bCanExtract = (USER_PERM_EXTRACT & per) == USER_PERM_EXTRACT;
			if (!bCanExtract) {
				
				return;
			}
			
			
			CAmdEdt_PageViewImpl* pCurPageView = GetPageView(m_iCurPageView);
			if (pCurPageView) {
				int iStart, iEnd;
				pCurPageView->GetSelText(iStart, iEnd);
				if (iStart >= 0 && iEnd >= 0) {
					CString csText;
					pCurPageView->GetSelText(csText);
					if (!csText.IsEmpty()) {
						SetClipBoardText(csText);
					}
				}
			}
			return;
		}
		else {
			int nRet = 0;
			CAmdEdt_PageViewImpl* pCurPageView = GetPageView(m_iCurPageView);
			if (pCurPageView) {
				nRet = pCurTool->DoCopy(pCurPageView);
			}
			if (nRet == 0) {
				int nSels = this->GetAmdEdtDoc()->GetSelectionCount();
				for (int i = 0; i < nSels; i++) {
					iAmdEdt_HandlerParam* pParam = this->GetAmdEdtDoc()->GetSelection(i);
					if (NULL == pParam) {
						continue;
					}
					CStringA csType = pParam->GetSelectionType();
					iAmdEdt_SelectionHandler* pHandler = theApp.GetSelectionHandlerByType(csType);
					if (pHandler && pHandler->CanCopy(this->GetAmdEdtDoc(), pParam)) {
						pHandler->DoCopy(this->GetAmdEdtDoc(), pParam);
					}
				}
				
			}
		}
	}

}


void CAmdEdt_PDFView::OnUpdateEditCopy(CCmdUI *pCmdUI)
{
	











}


void CAmdEdt_PDFView::OnEditCut()
{
	if (m_pFocusedPopup && m_pFocusedPopup->IsWindowVisible()) {
		m_pFocusedPopup->OnEditCut();
		return;
	}

	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		const char* pszName = pCurTool->GetName();
		if (0 == strcmp(pszName, TNAME_SELECTTEXT)) {
		}
		else {
			int nRet = 0;
			CAmdEdt_PageViewImpl* pCurPageView = GetPageView(m_iCurPageView);
			if (pCurPageView) {
				nRet = pCurTool->DoCut(pCurPageView);
			}
			if (nRet == 0) {
				int nSels = this->GetAmdEdtDoc()->GetSelectionCount();
				for (int i = 0; i < nSels; i++) {
					iAmdEdt_HandlerParam* pParam = this->GetAmdEdtDoc()->GetSelection(i);
					if (NULL == pParam) {
						continue;
					}
					CStringA csType = pParam->GetSelectionType();
					iAmdEdt_SelectionHandler* pHandler = theApp.GetSelectionHandlerByType(csType);
					if (pHandler && pHandler->CanCut(this->GetAmdEdtDoc(), pParam)) {
						pHandler->DoCut(this->GetAmdEdtDoc(), pParam);
					}
				}

			}
			
		}
	}
}


void CAmdEdt_PDFView::OnUpdateEditCut(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnEditFind()
{
	if (NULL == m_pFindTextDlg) {
		m_pFindTextDlg = new CFindTextDlg(this);
		m_pFindTextDlg->Create(IDD_FINDTEXT, this);
		CRect rcClient;
		
		GetClientRect(rcClient);
		CRect rcDlg;
		m_pFindTextDlg->GetWindowRect(&rcDlg);
		ScreenToClient(&rcDlg);
		int dx = rcClient.right - rcDlg.right - 20;
		int dy = rcClient.top - rcDlg.top;
		if (m_pMainToolBar) {
			CRect rcTool;
			m_pMainToolBar->GetWindowRect(&rcTool);
			ScreenToClient(&rcTool);
			dy += rcTool.bottom + 1;
		}
		rcDlg.OffsetRect(dx, dy);
		m_pFindTextDlg->MoveWindow(&rcDlg);
	}
	m_pFindTextDlg->InitFind(GetCurPageView());
	m_pFindTextDlg->ShowWindow(SW_SHOW);
	m_pFindTextDlg->SetWindowPos(&CWnd::wndTopMost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}


void CAmdEdt_PDFView::OnEditPaste()
{
	if (m_pFocusedPopup && m_pFocusedPopup->IsWindowVisible()) {
		m_pFocusedPopup->OnEditPaste();
		return;
	}
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		const char* pszName = pCurTool->GetName();
		if (0 == strcmp(pszName, TNAME_SELECTTEXT)) {
		}
		else {
			int nRet = 0;
			CAmdEdt_PageViewImpl* pCurPageView = GetPageView(m_iCurPageView);
			if (pCurPageView) {
				nRet = pCurTool->DoPaste(pCurPageView);
			}
			if (nRet == 0) {
				













				
				int nHandlers = theApp.GetSelectionHandlerCount();
				for (int i = 0; i < nHandlers; i++) {
					iAmdEdt_SelectionHandler* pHandler = theApp.GetSelectionHandler(i);
					if (pHandler) {
						CStringA csType = pHandler->GetSelectionType();
						if (csType.Find("Annot_") > -1) {
							if (pHandler->CanPaste(this->GetAmdEdtDoc())){
								pHandler->DoPaste(this->GetAmdEdtDoc());
								break;
							}
						}
						
					}
				}

			}
		}
	}
}



void CAmdEdt_PDFView::OnEditReplace()
{
	
}


void CAmdEdt_PDFView::OnUpdateEditReplace(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnEditSelectAll()
{
	
	if (m_iCurPageView >= 0) {
		theApp.GetCurTool()->DoSelectAll(m_arrPageViews[m_iCurPageView]);
	}
}


void CAmdEdt_PDFView::OnUpdateEditSelectAll(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnEditUndo()
{
	if (m_pFocusedPopup && m_pFocusedPopup->IsWindowVisible()) {
		m_pFocusedPopup->OnEditUndo();
		return;
	}
	if (m_pAmdEdtDoc) {
		m_pAmdEdtDoc->GetUndo()->Undo();
		
		iAmdEdt_Tool* pTool = theApp.GetCurTool();
		if (pTool) {
			pTool->OnAfterUndoRedo();
		}
	}

}


void CAmdEdt_PDFView::OnUpdateEditUndo(CCmdUI *pCmdUI)
{
	if (m_pAmdEdtDoc) {
		pCmdUI->Enable(m_pAmdEdtDoc->GetUndo()->CanUndo());
	}
}

void CAmdEdt_PDFView::OnEditRedo()
{
	if (m_pFocusedPopup && m_pFocusedPopup->IsWindowVisible()) {
		m_pFocusedPopup->OnEditRedo();
		return;
	}
	if (m_pAmdEdtDoc) {
		m_pAmdEdtDoc->GetUndo()->Redo();
		iAmdEdt_Tool* pTool = theApp.GetCurTool();
		if (pTool) {
			pTool->OnAfterUndoRedo();
		}
	}
}


void CAmdEdt_PDFView::OnUpdateEditRedo(CCmdUI *pCmdUI)
{
	if (m_pAmdEdtDoc) {
		pCmdUI->Enable(m_pAmdEdtDoc->GetUndo()->CanRedo());
	}
}


void CAmdEdt_PDFView::OnFileClose()
{
	
}


void CAmdEdt_PDFView::OnFileEmail()
{
	
	GetAmdEdtDoc()->EmailPDFFile();
}


void CAmdEdt_PDFView::OnFilePrint()
{
	IReader_PrintMgr* pPrintMgr = IReader_PrintMgr::CreatePrintMgr(GetPrintProvider(), FALSE);
	
	

	if (pPrintMgr) {
		pPrintMgr->DoModal();
		pPrintMgr->DestroyPrinMgr();
	}

}


void CAmdEdt_PDFView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	
}

void CAmdEdt_PDFView::OnFileSave()
{
	GetAmdEdtDoc()->Save();
}
void CAmdEdt_PDFView::OnUpdateFileSave(CCmdUI *pCmdUI)
{
	
	
	pCmdUI->Enable(GetAmdEdtDoc()->IsChanged());
	
}
void CAmdEdt_PDFView::OnFileSaveAs()
{
	GetAmdEdtDoc()->SaveAs();
}
void CAmdEdt_PDFView::OnUpdateFileSaveAs(CCmdUI *pCmdUI)
{

}


void CAmdEdt_PDFView::OnSelecttextAddbookmaek()
{
	if (m_iCurPageView < 0) {
		return;
	}
	CAmdEdt_PageViewImpl* pCurPageView = GetPageView(m_iCurPageView);
	if (pCurPageView) {
		CString csText;
		pCurPageView->GetSelText(csText);
		if (!csText.IsEmpty()) {
			
			
			
		}
	}
}


void CAmdEdt_PDFView::OnUpdateSelecttextAddbookmaek(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnSelecttextCaret()
{
	
	int x = 0;
	x++;
}


void CAmdEdt_PDFView::OnUpdateSelecttextCaret(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnSelecttextHilight()
{
	
	int x = 0;
	x++;
}


void CAmdEdt_PDFView::OnUpdateSelecttextHilight(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnSelecttextNote()
{
	
}


void CAmdEdt_PDFView::OnSelecttextSquiggly()
{
	
}


void CAmdEdt_PDFView::OnUpdateSelecttextSquiggly(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnUpdateSelecttextNote(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnSelecttextStrikeout()
{
	
}


void CAmdEdt_PDFView::OnUpdateSelecttextStrikeout(CCmdUI *pCmdUI)
{
	
}


void CAmdEdt_PDFView::OnSelecttextUnderline()
{
	
}


void CAmdEdt_PDFView::OnUpdateSelecttextUnderline(CCmdUI *pCmdUI)
{
	
}



void CAmdEdt_PDFView::OnTool_PencilAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_INK)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_INK, FALSE);
}
void CAmdEdt_PDFView::OnTool_EraserAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_ERASER)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_ERASER, TRUE);
}
void CAmdEdt_PDFView::OnTool_StickNoteAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_NOTE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_NOTE, FALSE);
}
void CAmdEdt_PDFView::OnTool_LineAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_LINE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_LINE, FALSE);
}
void CAmdEdt_PDFView::OnTool_RectAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_RECTANGLE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_RECTANGLE, FALSE);
}
void CAmdEdt_PDFView::OnTool_EllipseAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_ELLIPSE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_ELLIPSE, FALSE);
}
void CAmdEdt_PDFView::OnTool_PolygonAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_POLYGON)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_POLYGON, FALSE);
}
void CAmdEdt_PDFView::OnTool_PolylineAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_POLYLINE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_POLYLINE, FALSE);
}



static void _ToggleMeasureTool(const char* pszToolName)
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(pszToolName)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(pszToolName, FALSE);
}

void CAmdEdt_PDFView::OnTool_StampAnnot()		{ EnsureStampPreview(); _ToggleMeasureTool(TNAME_STAMP); }
void CAmdEdt_PDFView::OnUpdateStampAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) { CStringA cs(pTool->GetName()); pCmdUI->SetCheck(0 == cs.Compare(TNAME_STAMP)); }
}

void CAmdEdt_PDFView::OnTool_TextBoxAnnot()		{ _ToggleMeasureTool(TNAME_TEXTBOX); }
void CAmdEdt_PDFView::OnTool_TypeWriterAnnot()	{ _ToggleMeasureTool(TNAME_TYPEWRITER); }
void CAmdEdt_PDFView::OnTool_CalloutAnnot()		{ _ToggleMeasureTool(TNAME_CALLOUT); }

void CAmdEdt_PDFView::OnUpdateTextBoxAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) { CStringA cs(pTool->GetName()); pCmdUI->SetCheck(0 == cs.Compare(TNAME_TEXTBOX)); }
}
void CAmdEdt_PDFView::OnUpdateTypeWriterAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) { CStringA cs(pTool->GetName()); pCmdUI->SetCheck(0 == cs.Compare(TNAME_TYPEWRITER)); }
}
void CAmdEdt_PDFView::OnUpdateCalloutAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) { CStringA cs(pTool->GetName()); pCmdUI->SetCheck(0 == cs.Compare(TNAME_CALLOUT)); }
}

void CAmdEdt_PDFView::OnTool_DistanceAnnot()	{ _ToggleMeasureTool(TNAME_DISTANCE); }
void CAmdEdt_PDFView::OnTool_PerimeterAnnot()	{ _ToggleMeasureTool(TNAME_PERIMETER); }
void CAmdEdt_PDFView::OnTool_AreaAnnot()		{ _ToggleMeasureTool(TNAME_AREA); }

void CAmdEdt_PDFView::OnUpdateDistanceAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_DISTANCE));
	}
}
void CAmdEdt_PDFView::OnUpdatePerimeterAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_PERIMETER));
	}
}
void CAmdEdt_PDFView::OnUpdateAreaAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_AREA));
	}
}

void CAmdEdt_PDFView::OnTool_HilightAnnot()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_HIGHLIGHT)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_HIGHLIGHT, TRUE);
}

void CAmdEdt_PDFView::OnTool_UnderlineAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_UNDERLINE)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_UNDERLINE, TRUE);
}
void CAmdEdt_PDFView::OnTool_SquigglyAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_SQUIGGLY)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_SQUIGGLY, TRUE);
}
void CAmdEdt_PDFView::OnTool_StrikeoutAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_STRIKEOUT)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_STRIKEOUT, TRUE);
}
void CAmdEdt_PDFView::OnTool_CaretAnnot() {
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_CARET)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}
	theApp.SetCurTool(TNAME_CARET, TRUE);
}
void CAmdEdt_PDFView::OnUpdatePencilAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_INK));
	}
}
void CAmdEdt_PDFView::OnUpdateEraserAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_ERASER));
	}
}
void CAmdEdt_PDFView::OnUpdateStickNoteAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_ANNOT));
	}
}
void CAmdEdt_PDFView::OnUpdateLineAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_LINE));
	}
}
void CAmdEdt_PDFView::OnUpdateRectAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_RECTANGLE));
	}
}
void CAmdEdt_PDFView::OnUpdateEllipseAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_ELLIPSE));
	}
}
void CAmdEdt_PDFView::OnUpdatePolygonAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_POLYGON));
	}
}
void CAmdEdt_PDFView::OnUpdatePolylineAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_POLYLINE));
	}
}
void CAmdEdt_PDFView::OnUpdateHilightAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_HIGHLIGHT));
	}
}
void CAmdEdt_PDFView::OnUpdateUnderlineAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_UNDERLINE));
	}
}
void CAmdEdt_PDFView::OnUpdateSquigglyAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_SQUIGGLY));
	}
}
void CAmdEdt_PDFView::OnUpdateStrikeoutAnnot(CCmdUI *pCmdUI)
{
	iAmdEdt_Tool* pTool = theApp.GetCurTool();
	if (pTool) {
		CStringA cs(pTool->GetName());
		pCmdUI->SetCheck(0 == cs.Compare(TNAME_STRIKEOUT));
	}
}

void CAmdEdt_PDFView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	if (m_bFormEditing && m_pFormFill && m_pFormPage) {
		int nMod = 0;
		if (::GetKeyState(VK_SHIFT) & 0x8000) nMod |= PDSDK_FORM_MOD_SHIFT;
		if (::GetKeyState(VK_CONTROL) & 0x8000) nMod |= PDSDK_FORM_MOD_CONTROL;
		if (::GetKeyState(VK_MENU) & 0x8000) nMod |= PDSDK_FORM_MOD_ALT;
		if (m_pFormFill->OnChar(m_pFormPage, nChar, nMod)) {
			Invalidate(FALSE);
			return;
		}
	}
	
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		pCurTool->OnChar(nChar, nFlags);
	}
	__super::OnChar(nChar, nRepCnt, nFlags);
}


void CAmdEdt_PDFView::AddVisible(int iPage)
{
	int iInsertAt = -1;
	int nVis = m_arrVisPages.GetSize();
	for (int i = 0; i < nVis; i++) {
		UINT iVis = m_arrVisPages[i];
		if (iPage == i) {
			return;
		}
		else {
			if (iPage < iVis) {
				iInsertAt = i;
				break;
			}
		}
	}
	if (iInsertAt == -1) {
		m_arrVisPages.Add(iPage);
	}
	else {
		m_arrVisPages.InsertAt(iInsertAt, iPage);
	}
}
void CAmdEdt_PDFView::RemoveVisible(int iPage)
{
	int nVis = m_arrVisPages.GetSize();
	for (int i = 0; i < nVis; i++) {
		UINT iVis = m_arrVisPages[i];
		if (iPage == iVis) {
			m_arrVisPages.RemoveAt(i);
			break;
		}
	}
}
int CAmdEdt_PDFView::CountVisible()
{
	return m_arrVisPages.GetSize();
}
int CAmdEdt_PDFView::GetVisible(int i)
{
	return m_arrVisPages[i];
}
void CAmdEdt_PDFView::ClearAllEnsureRect() 
{
	int nPages = GetPageViewCount();
	for (int i = 0; i < nPages; i++) {
		CAmdEdt_PageViewImpl* pPageView = GetPageView(i);
		if (pPageView) {
			PDSDK_FloatRect rcEmpty(0, 0, 0, 0);
			pPageView->SetEnsureRect(rcEmpty);
		}
	}
	this->Invalidate();
}

void CAmdEdt_PDFView::ResetPDPage(int iPage, IPDF_Page* pPDPage)
{
	CAmdEdt_PageViewImpl* pPageView = m_arrPageViews[iPage];
	if (pPageView) {
		if (pPageView->GetPDPage()) {
			IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
			pAnnots->Release();
			pPageView->SetAnnotListEmpty();
			IPDF_Page* pOld = pPageView->GetPDPage();
			NotifyPageClosing(pOld);
			pPageView->SetPDPage(pPDPage);
			NotifyPageLoaded(pPDPage);
			if (pOld) {
				pOld->Release();
			}
		}
		
	}
}
void CAmdEdt_PDFView::EmptyPDPages()
{
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		ResetPDPage(i, NULL);
	}
}
void CAmdEdt_PDFView::RefreshRenderData()
{
	if (m_pRenderEventHandler) {
		m_pRenderEventHandler->OnRenderDataChange();
	}
	Invalidate();
}

void CAmdEdt_PDFView::ReloadPages()
{
	
	
	
	if (m_pCaret) {
		m_pCaret->Reset();
	}
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++) {
		CAmdEdt_PageViewImpl* pPageView = m_arrPageViews[i];
		if (pPageView) {
			delete pPageView;
			m_arrPageViews[i] = NULL;
		}
	}
	m_arrPageViews.RemoveAll();

	IPDF_Document* pPDDoc = this->GetAmdEdtDoc()->GetPDDoc();
	if (!pPDDoc) {
		return;
	}
	
	nPages = pPDDoc->GetPageCount();
	CAmindPDFDoc* pDoc = this->GetAmdEdtDoc();
	for (int i = 0; i < nPages; i++) {
		CAmdEdt_PageViewImpl* pPageView = new CAmdEdt_PageViewImpl((iAmdEdt_Document*)pDoc);
		pPageView->SetShowView(this);
		m_arrPageViews.Add(pPageView);
	}
}
void CAmdEdt_PDFView::DeletePages(int iStart, int nCount)
{
	for (int i = 0; i < nCount; i++) {
		CAmdEdt_PageViewImpl* pPageView = m_arrPageViews[iStart+i];
		if (pPageView) {
			delete pPageView;
		}
	}
	m_arrPageViews.RemoveAt(iStart, nCount);

	int iEnd = iStart + nCount - 1;
	int nVis = m_arrVisPages.GetSize();
	for (int i = nVis - 1; i >= 0; i--) {
		int iVis = m_arrVisPages[i];
		if (iVis >= iStart && iVis <= iEnd) {
			m_arrVisPages.RemoveAt(i);
		}
	}
}
void CAmdEdt_PDFView::UpdateAnnotPopupContents() {
	int nPages = m_arrPageViews.GetSize();
	for (int i = 0; i < nPages; i++){
		CAmdEdt_PageViewImpl* pPageView = m_arrPageViews[i];
		if (pPageView) {
			pPageView->UpdateAnnotPopupContents();
		}
	}
}


void CAmdEdt_PDFView::OnBeforeInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		
		
		
		
		
		AmdMeasureBar_Hide();
	}
}
void CAmdEdt_PDFView::OnAfterInsertPages(iAmdEdt_Document *pDoc, int nInsertAt, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		ReloadPages();
		SetScrolls();
		m_pViewer->SetPDFPagesChanged();
		GotoPage(nInsertAt);
		Invalidate();
	
	}
}
void CAmdEdt_PDFView::OnBeforeDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		
		
		
		AmdMeasureBar_Hide();
		pDoc->ClearSelection();
		for (int i = 0; i < nCount; i++) {
			CAmdEdt_PageViewImpl* pPageView = this->GetPageView(nStart + i);
			if (pPageView) {
				BOOL bModifyPara = PAGE_MODIFY_PARA == (pPageView->GetModifyFlags() & PAGE_MODIFY_PARA);
				BOOL bModifyImg = PAGE_MODIFY_PAGEOBJ == (pPageView->GetModifyFlags() & PAGE_MODIFY_PAGEOBJ);
				if (bModifyPara || bModifyImg) {
					pPageView->GetPDPage()->GenerateContent();
					
					pPageView->GetDocument()->UpdateUndoData();
				}
			}
		}
	}
}
void CAmdEdt_PDFView::OnAfterDeletePages(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
	
		DeletePages(nStart, nCount);
		if (m_iCurPageView > nStart && m_iCurPageView <= (nStart + nCount - 1)) {
			if (nStart + nCount < m_pAmdEdtDoc->GetPageCount()) {
				m_iCurPageView = nStart + nCount;
			}
			else if (nStart < m_pAmdEdtDoc->GetPageCount()) {
				m_iCurPageView = nStart;
			}
			else {
				m_iCurPageView = 0;
			}
		}
		
		SetScrolls();
		m_pViewer->SetPDFPagesChanged();
		GotoPage(m_iCurPageView);

		
		CMainFrame* pMF = (CMainFrame*)AfxGetMainWnd();
		if (pMF) {
			pMF->SetCurPageToToolPane(m_iCurPageView, m_pAmdEdtDoc->GetPageCount());
		}
	}
}
void CAmdEdt_PDFView::OnBeforeReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages)
{
	if (pDoc == m_pAmdEdtDoc) {
		
		
		AmdMeasureBar_Hide();
		pDoc->ClearSelection();
		int nPages = arrSrcPages.GetSize();
		for (int i = 0; i < nPages; i++) {
			CAmdEdt_PageViewImpl* pPageView = this->GetPageView(nStart + i);
			if (pPageView) {
				BOOL bModifyPara = PAGE_MODIFY_PARA == (pPageView->GetModifyFlags() & PAGE_MODIFY_PARA);
				BOOL bModifyImg = PAGE_MODIFY_PAGEOBJ == (pPageView->GetModifyFlags() & PAGE_MODIFY_PAGEOBJ);
				if (bModifyPara || bModifyImg) {
					pPageView->GetPDPage()->GenerateContent();
					
					pPageView->GetDocument()->UpdateUndoData();
				}
			}
		}
		
		
	}
}
void CAmdEdt_PDFView::OnAfterReplacePages(iAmdEdt_Document *pDoc, int nStart, const IPDF_Document* pSrcDoc, const CUIntArray &arrSrcPages)
{
	if (pDoc == m_pAmdEdtDoc) {
		ReloadPages();
		SetScrolls();
		m_pViewer->SetPDFPagesChanged();
		GotoPage(nStart);
		Invalidate();
	}
}
void CAmdEdt_PDFView::OnBeforeSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2)
{
	if (pDoc == m_pAmdEdtDoc) {

	}
}
void CAmdEdt_PDFView::OnAfterSwapTwoPage(iAmdEdt_Document *pDoc, int iPage1, int iPage2)
{
	if (pDoc == m_pAmdEdtDoc) {
		EmptyPDPages();
		m_pViewer->SetPDFPagesChanged();
		Invalidate();
	}
}
void CAmdEdt_PDFView::OnBeforeRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate)
{
	if (pDoc == m_pAmdEdtDoc) {

	}
}
void CAmdEdt_PDFView::OnAfterRotatePage(iAmdEdt_Document *pDoc, int iPage, int nRotate)
{
	if (pDoc == m_pAmdEdtDoc) {
		
		m_iCurPageView = iPage;
		ResetPDPage(iPage, m_pAmdEdtDoc->GetPDDoc()->GetPage(iPage));
		m_pViewer->SetPDFPagesChanged();
		GotoPage(m_iCurPageView);
		SetScrolls();
		Invalidate();

		pDoc->SetChanged(TRUE);
	}
}
void CAmdEdt_PDFView::OnBeforeResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox)
{
	if (pDoc == m_pAmdEdtDoc) {
		this->GetPageView(iPage)->SetSelText(-1, -1);
	
		
	}
}
void CAmdEdt_PDFView::OnAfterResizePage(iAmdEdt_Document *pDoc, int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox)
{
	if (pDoc == m_pAmdEdtDoc) {
		EmptyPDPages();
	
		m_pViewer->SetPDFPagesChanged();
		GotoPage(m_iCurPageView);
		SetScrolls();
		Invalidate();
	}
}
void CAmdEdt_PDFView::OnBeforeExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc)
{
	if (pDoc == m_pAmdEdtDoc) {

	}
}
void CAmdEdt_PDFView::OnAfterExtractPage(iAmdEdt_Document *pDoc, const CUIntArray &arrSrcPages, IPDF_Document* pDstDoc)
{
	if (pDoc == m_pAmdEdtDoc) {
		
	}
}
void CAmdEdt_PDFView::OnBeforeModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		
		
	}
}
void CAmdEdt_PDFView::OnAfterModifyPageAttr(iAmdEdt_Document *pDoc, int nStart, int nCount)
{
	if (pDoc == m_pAmdEdtDoc) {
		EmptyPDPages();
		m_pViewer->SetPDFPagesChanged();
		SetScrolls();
		Invalidate();
	}
}
void CAmdEdt_PDFView::OnBeforeMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove) {
	if (pDoc == m_pAmdEdtDoc) {

	}
}
void CAmdEdt_PDFView::OnAfterMovePages(iAmdEdt_Document *pDoc, int nMoveTo, const CUIntArray& pArrToMove)
{
	if (pDoc == m_pAmdEdtDoc) {
		
		int nMoves = pArrToMove.GetSize();
		int nFirst = pArrToMove[0];
		int nLast = pArrToMove[nMoves - 1];
		for (int i = 0; i < nMoves; i++) {
			nFirst = min(nFirst, pArrToMove[i]);
			nLast = max(nLast, pArrToMove[i]);
		}
		int iResetStart = min(nMoveTo, nFirst);
		int iResetEnd = max(nMoveTo, nLast);
		if (iResetEnd >= pDoc->GetPageCount()) {
			iResetEnd = pDoc->GetPageCount() - 1;
		}
		for (int i = iResetStart; i <= iResetEnd; i++) {
			ResetPDPage(i, NULL);
		}
		m_pViewer->SetPDFPagesChanged();
		SetScrolls();
		this->GotoPage(nMoveTo);
		Invalidate();
	}
}
void CAmdEdt_PDFView::OnAfterPageDictInserted(IPDF_Document *pDestDoc, int nInsertAt, IPDF_Document *pSrcDoc, const CUIntArray &arrSrcPages, BOOL bEntireDoc)
{
	if (pDestDoc == m_pAmdEdtDoc->GetPDDoc()) {
		
	}
}

void CAmdEdt_PDFView::AddDragedImages(const CStringArray& arrImages)
{
	int nImgs = arrImages.GetSize();
	if (0 == nImgs) {
		return;
	}
	int iCurPage = this->GetCurPageView();
	CAmdEdt_PageViewImpl* pCurPageView = GetPageView(iCurPage);
	if (NULL == pCurPageView) {
		return;
	}
	pCurPageView->GetDocument()->ClearSelection();
	CRect rcPage;
	pCurPageView->GetPageRect(rcPage, TRUE);
	int xPos = rcPage.left + rcPage.Width() / 2;
	int yPos = rcPage.top + rcPage.Height() / 2;
	CRect rcClient;
	this->GetClientRect(rcClient);
	int xClient = rcClient.left + rcClient.Width() / 2;
	int yClient = rcClient.top + rcClient.Height() / 2;
	if (xPos > xClient) {
		xPos = xClient;
	}
	if (yPos > yClient) {
		yPos = yClient;
	}
	for (int i = 0; i < nImgs; i++) {
		CPoint pt(xPos, yPos);
		PDSDK_FloatPoint ptDoc;
		pCurPageView->ViewToPDF(pt, ptDoc);

		CString csImg = arrImages.GetAt(i);
		IPDF_DIBitmap* pBmp = PDSDK_LoadDIBitmap(csImg);
		int nImgW = 200;
		int nImgH = 200;
		if (pBmp) {
			nImgW = pBmp->GetWidth();
			nImgH = pBmp->GetHeight();
			float rate = 1.0f;
			if (nImgW > 200)
			{
				int t = nImgW;
				nImgW = 200;
				rate = ((float)nImgW) / (float)t;
				nImgH *= rate;
			}
			if (nImgH > 200)
			{
				int t = nImgH;
				nImgH = 200;
				rate = ((float)nImgH) / (float)t;
				nImgW *= rate;
			}
			pBmp->Release();

			IPDF_PageObject* pImgObj = pCurPageView->GetPDPage()->AddImage(csImg, ptDoc.x, ptDoc.y - nImgH, nImgW, nImgH, 255);
			if (pImgObj) {
				yPos += nImgH;
				
				int iObj = pCurPageView->GetPDPage()->GetZOrder(pImgObj);
				
				if (0 == pImgObj->GetObjID()) {
					int nID = pCurPageView->GenerateObjID();
					pImgObj->SetObjID(nID);
				}
				CAmdEdt_PageObjUndo_Create* pUndoItem = new CAmdEdt_PageObjUndo_Create(pCurPageView->GetDocument(), pCurPageView->GetPageViewIndex(), iObj, pImgObj);
				pCurPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);


				
				theApp.SetCurTool(TNAME_EDITPARA, TRUE);
				pCurPageView->GetContainView()->SetDemoImgObj(pCurPageView, pImgObj, TRUE);
				
				CAmdEdt_PageObjHandlerParam param(pImgObj, pCurPageView);
				pCurPageView->GetDocument()->AddSelection(&param);
				

				
			}
		}
		
		
	}
	DWORD dwFlag = pCurPageView->GetModifyFlags();
	pCurPageView->SetModifyFlags(dwFlag | PAGE_MODIFY_PAGEOBJ);
	pCurPageView->GetContainView()->SetViewContentChanged();
	pCurPageView->GetContainView()->InvalidateView();
	pCurPageView->GetDocument()->SetChanged(TRUE);
}
void CAmdEdt_PDFView::DeleteAnnot(int iPage, IPDF_Annot* pAnnot)
{
	
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	m_pAmdEdtDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bModify) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		AfxMessageBox(csTip, MB_OK);
		return;
	}


	CAmdEdt_PageViewImpl* pPageView = this->GetPageView(iPage);
	if (pPageView) {
		m_pAmdEdtDoc->GetUndo()->BeginGroup(L"Delete Annots");

		IPDF_Annot* pPopup = pAnnot->GetPopup();
		CAmdEdt_AnnotUndo_Delete* pUndoItem = new CAmdEdt_AnnotUndo_Delete(m_pAmdEdtDoc, pPageView->GetPageViewIndex(),
			pPageView->GetPDPage()->GetHandler(), pAnnot->GetAnnotHandler(), pPopup ? pPopup->GetAnnotHandler() : NULL);
		m_pAmdEdtDoc->GetUndo()->AddItem(pUndoItem);

		pPageView->ClosePopup();
		pPageView->GetAnnotList()->RemoveAnnot(pAnnot);
		if (pPopup) {
			pPageView->GetAnnotList()->RemoveAnnot(pPopup);
		}

		m_pAmdEdtDoc->SetChanged(TRUE);
		InvalidateView();
		SetDemoAnnot(NULL, NULL, TRUE);

		m_pAmdEdtDoc->GetUndo()->EndGroup();
	}
}
void CAmdEdt_PDFView::ShowSelTextToolPane(const CPoint& pt, iAmdEdt_PageView* pPageView)
{
	





















































}
void CAmdEdt_PDFView::HideSelTextToolPane()
{
	







}
static void _SplitParaTextByReturn(const CString& cs, CStringArray& arrParas) {
	int nPos = cs.ReverseFind(L'\n');
	if (-1 == nPos) {
		arrParas.Add(cs);
		return;
	}
	CString csTemp = cs;
	int iLast = csTemp.GetLength();
	while (nPos > 0) {
		CString csSub = csTemp.Right(iLast - nPos - 1);
		arrParas.InsertAt(0, csSub);
		iLast = nPos;
		csTemp = csTemp.Left(nPos);
		nPos = csTemp.ReverseFind(L'\n');
	}
	if (iLast > 0) {
		CString csSub = csTemp.Left(iLast);
		arrParas.InsertAt(0, csSub);
	}
}

void CAmdEdt_PDFView::ShowTranslatePane(iAmdEdt_PageView* pPageView)
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"Common\\TransMode";
	BOOL bShow = Reg.GetProfileInt(csSeg, L"bShowPrompt", 1);
	if (bShow) {
		CTransPromptDlg dlg;
		dlg.DoModal();
		Reg.WriteProfileInt(csSeg, L"bShowPrompt", 0);
	}
	if (!theApp.IsLogin()) {
		theApp.DoLogin();
		return;
	}

	CRect rect;
	this->GetParent()->GetClientRect(rect);
	int nMode = theApp.GetTranslateMode();
	if ((nMode&TRANS_MODE_RIGHTPANEL) == TRANS_MODE_RIGHTPANEL) {
		if (m_pRightView && m_pRightView->IsWindowVisible()) {
			
			CStringArray arrSrcParas;
			IPDF_PageText* pPageText = pPageView->GetPageText();
			if (pPageText) {
				IPDF_LogicalStructAnalyser* pAnalyser = pPageView->GetLogicalStructAnalyser();
				if (pAnalyser) {
					int iStart = -1;
					int iEnd = -1;
					pPageView->GetSelText(iStart, iEnd);
					if (iStart != -1 && iEnd != -1 && iEnd != iStart) {
						PDSDK_FloatPoint pt_start_top;
						pt_start_top.x = pt_start_top.y = -1;
						PDSDK_FloatPoint pt_start_bottom;
						pt_start_bottom.x = pt_start_bottom.y = -1;
						pPageText->GetCaretPos(iStart, &pt_start_top, &pt_start_bottom);

						PDSDK_FloatPoint pt_end_top;
						pt_end_top.x = pt_end_top.y = -1;
						PDSDK_FloatPoint pt_end_bottom;
						pt_end_bottom.x = pt_end_bottom.y = -1;
						pPageText->GetCaretPos(iEnd, &pt_end_top, &pt_end_bottom);

						BOOL bParaStart = FALSE;
						int nParas = pAnalyser->GetParagraphCount();
						for (int i = 0; i < nParas; i++) {
							IPDF_Paragraph* pPara = pAnalyser->GetParagraph(i);
							if (pPara) {
								PDSDK_FloatBox box;
								pPara->GetBBox(&box);
								PDSDK_FloatRect rcBox(box.left_bottom_x, box.left_bottom_y, box.right_top_x, box.right_top_y);
								rcBox.Normalize();
								int iCaretStart = -1; int iCaretEnd = -1;
								BOOL bInStart = FALSE;
								PDSDK_FloatPoint ptStart;
								ptStart.x = pt_start_top.x;
								ptStart.y = pt_start_top.y - (pt_start_top.y - pt_start_bottom.y) / 2.f;
								if (rcBox.IsPointIn(ptStart.x, ptStart.y)) {
									bInStart = TRUE;
									if (!bParaStart) {
										bParaStart = TRUE;
									}
									iCaretStart = pPara->GetCaretAt(&ptStart);
								}
								BOOL bInEnd = FALSE;
								PDSDK_FloatPoint ptEnd;
								ptEnd.x = pt_end_top.x;
								ptEnd.y = pt_end_top.y - (pt_end_top.y - pt_end_bottom.y) / 2.f;
								if (rcBox.IsPointIn(ptEnd.x, ptEnd.y)) {
									bInEnd = TRUE;
									iCaretEnd = pPara->GetCaretAt(&ptEnd);
								}
								BOOL bBreak = FALSE;
								CString csSel;
								if (bInStart&&bInEnd) {
									csSel = pPara->GetText(iCaretStart, iCaretEnd);
									bBreak = TRUE;
								}
								else if (bInStart) {
									int iSelEnd = pPara->CountCarets() - 1;
									csSel = pPara->GetText(iCaretStart, iSelEnd);
								}
								else if (bInEnd) {
									if (bParaStart) {
										if (iCaretEnd > 0) {
											csSel = pPara->GetText(0, iCaretEnd);
										}

										bBreak = TRUE;
									}

								}
								else {
									if (bParaStart) {
										int iSelEnd = pPara->CountCarets() - 1;
										if (iSelEnd > 0) {
											csSel = pPara->GetText(0, iSelEnd);
										}
									}
								}
								if (!csSel.IsEmpty()) {
									CStringArray arrP;
									_SplitParaTextByReturn(csSel, arrP);
									arrSrcParas.Append(arrP);
								}
								if (bBreak) {
									break;
								}
							}
						}
					}

				}
			}
			CString csTotal;
			int nParas = arrSrcParas.GetSize();
			for (int i = 0; i < nParas; i++) {
				csTotal += arrSrcParas[i];
				if (i < nParas - 1) {
					csTotal += L"\r\n";
				}
			}
			ShowRightPanel(TRUE, TYPE_RIGHT_PANE_TRANSLATE, pPageView, theApp.GetTool(TNAME_SELECTTEXT));
			m_pRightView->DoTranslate(pPageView, csTotal);
		}
	}
	else {
		CPDFTransPane pane;
		pane.SetToolAndPageView(theApp.GetTool(TNAME_SELECTTEXT), pPageView);
		pane.DoModal();
	}
	
	
	
}
void CAmdEdt_PDFView::HideTranslatePane()
{
	
}


void CAmdEdt_PDFView::OnAddAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	int iPage = GetPageViewIndex(pPageView);
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->OnAddAnnot(iPage, pAnnot);
		}
	}
	
}
void CAmdEdt_PDFView::OnDelAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	int iPage = GetPageViewIndex(pPageView);
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->OnDelAnnot(iPage, pAnnot);
		}
	}
}
void CAmdEdt_PDFView::OnUpdateAnnotContent(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot)
{
	int iPage = GetPageViewIndex(pPageView);
	CWnd* pParent = this->GetParent();
	if (pParent) {
		if (pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_ShowView* pShowView = (CAmdEdt_ShowView*)pParent;
			pShowView->OnUpdateAnnotContent(iPage, pAnnot);
		}
	}
}


void CAmdEdt_PDFView::OnPDF2Word()
{
	
	CString csToolName = L"pdf-to-docx";
	if (!theApp.HasLicense()) {
		if (!theApp.CanTryTool(csToolName)) {
			CWelcomeDlg dlg;
			CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
			dlg.SetWelcomeTitle(csWel);
			CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_TRAILDESCESC);
			dlg.SetWelcomeDesc(csDesc);
			dlg.DoModal();

		}
		else {
			if (!theApp.IsLogin()) {
				CLoginPromptDlg dlg;
				dlg.DoModal();
				return;
			}
		}

	}
	
	
	if (m_pAmdEdtDoc) {
		CString csFile = m_pAmdEdtDoc->GetPath();
		CAmdEdt_OCRProgressDlg dlg;
		dlg.m_nCurTaskType = TYPE_TAST_PDF2WORD;
		dlg.m_csFile = csFile;
		dlg.m_csPwd = m_pAmdEdtDoc->GetPassword();

		dlg.DoModal();
		theApp.AddAnTry(csToolName);
	}
}
void CAmdEdt_PDFView::OnPDF2Excel()
{

	CString csToolName = L"pdf-to-excel";
	if (!theApp.HasLicense()) {
		if (!theApp.CanTryTool(csToolName)) {
			CWelcomeDlg dlg;
			CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
			dlg.SetWelcomeTitle(csWel);
			CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_TRAILDESCESC);
			dlg.SetWelcomeDesc(csDesc);
			dlg.DoModal();
			return;
		}
		else {
			if (!theApp.IsLogin()) {
				CLoginPromptDlg dlg;
				dlg.DoModal();
				return;
			}
		}
	}
	

	if (m_pAmdEdtDoc) {
		CString csFile = m_pAmdEdtDoc->GetPath();
		CAmdEdt_OCRProgressDlg dlg;
		dlg.m_nCurTaskType = TYPE_TAST_PDF2EXCEL;
		dlg.m_csFile = csFile;
		dlg.m_csPwd = m_pAmdEdtDoc->GetPassword();

		dlg.DoModal();
		theApp.AddAnTry(csToolName);
	}
}
void CAmdEdt_PDFView::OnPDF2PPT()
{
	CString csToolName = L"pdf-to-ppt";
	if (!theApp.HasLicense()) {
		if (!theApp.CanTryTool(csToolName)) {
			CWelcomeDlg dlg;
			CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
			dlg.SetWelcomeTitle(csWel);
			CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_TRAILDESCESC);
			dlg.SetWelcomeDesc(csDesc);
			dlg.DoModal();

		}
		else {
			if (!theApp.IsLogin()) {
				CLoginPromptDlg dlg;
				dlg.DoModal();
				return;
			}
		}

	}
	
	if (m_pAmdEdtDoc) {
		CString csFile = m_pAmdEdtDoc->GetPath();
		CAmdEdt_OCRProgressDlg dlg;
		dlg.m_nCurTaskType = TYPE_TAST_PDF2PPT;
		dlg.m_csFile = csFile;
		dlg.m_csPwd = m_pAmdEdtDoc->GetPassword();

		dlg.DoModal();
		theApp.AddAnTry(csToolName);
	}
}
void CAmdEdt_PDFView::Convert2Imgs(int nType)
{
	if (m_pAmdEdtDoc) {
		CString csFile = m_pAmdEdtDoc->GetPath();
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
void CAmdEdt_PDFView::OnPDF2Png()
{
	Convert2Imgs(2);

}
void CAmdEdt_PDFView::OnPDF2Jpeg()
{
	Convert2Imgs(1);
}
void CAmdEdt_PDFView::OnPDF2Bmp()
{
	Convert2Imgs(0);
}
void CAmdEdt_PDFView::OnPDF2Tiff()
{
	Convert2Imgs(3);
}
void CAmdEdt_PDFView::OnPDF2Gif()
{
	Convert2Imgs(4);
}



void CAmdEdt_PDFView::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	




}

void CAmdEdt_PDFView::_CalcMenuItemSize(LPMEASUREITEMSTRUCT lpMIS)
{
	if (!m_pContextMenu) {
		return;
	}
	CString csText;
	if (lpMIS->itemID >0) 
	{
		m_pContextMenu->GetMenuString(lpMIS->itemID, csText, MF_BYCOMMAND);
		if (csText.IsEmpty()) {
			return;
		}
		CString csItem, csAcc;
		int nPos = csText.ReverseFind(L'\t');
		if (nPos == -1) {
			csItem = csText;
		}
		else {
			csItem = csText.Left(nPos);
			csItem.TrimRight(L'\t');
			csAcc = csText.Right(csText.GetLength() - nPos);
		}

		CDC* pDC = GetDC();
		Gdiplus::Graphics g(pDC->GetSafeHdc());
		g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
		CSkinMgr* pSkinMgr = CSkinMgr::Get();
		int w1 = 0, h1 = 0;
		CSkinMgr::MeasureText(g, csItem, pSkinMgr->m_csFontMain, 11.f*0.75f, FontStyleRegular, w1, h1);
		int w2 = 0, h2 = 0;
		if (!csAcc.IsEmpty()) {
			CSkinMgr::MeasureText(g, csAcc, pSkinMgr->m_csFontMain, 11.f*0.75f, FontStyleRegular, w2, h2);
		}
		
		ReleaseDC(pDC);

		int nMarginX = 8;
		int nCheckAndIconSpace = 4;
		int nCheckStateWidth = 20;
		int nIconWidth = 24;
		int nTextAndAccSpace = 20;
		int nBtnWidth= 30;
		int nTrangle = 12;
		lpMIS->itemWidth = nMarginX + nCheckStateWidth + nCheckAndIconSpace + nIconWidth + nCheckAndIconSpace + w1 + nTextAndAccSpace + w2 + nTrangle + nMarginX;
		if (h1 < nBtnWidth) {
			h1 = nBtnWidth;
		}
		lpMIS->itemHeight = h1;
	}
	else
	{
		
		lpMIS->itemHeight = 4;
		return;
	}
}

void CAmdEdt_PDFView::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	
	






	__super::OnMeasureItem(nIDCtl, lpMeasureItemStruct);
	
}
void CAmdEdt_PDFView::OnInitMenuPopup(CMenu* pPopupMenu, UINT nIndex, BOOL bSysMenu)
{
	CView::OnInitMenuPopup(pPopupMenu, nIndex, bSysMenu);

	if (bSysMenu || !pPopupMenu) return;

	


	
}
LRESULT CAmdEdt_PDFView::OnMenuPopupCreated(WPARAM wParam, LPARAM lParam)
{
	
	
















	return 0;
}
void CAmdEdt_PDFView::OnTabmenuProperties()
{
	CDocumentPropertiesDlg dlg;
	dlg.m_pAmdDoc = (iAmdEdt_Document*)m_pAmdEdtDoc;
	dlg.DoModal();
}
LRESULT CAmdEdt_PDFView::OnFinishRendering(WPARAM wParam, LPARAM lParam)
{
	
	
	































	return 0;
}

void CAmdEdt_PDFView::OnPassword()
{
	if (!m_pMainToolBar) {
		return;
	}
	CAmdEdt_MainToolBtn* pBtn = m_pMainToolBar->GetBtnByCmdID(ID_MBTN_PROTECT_ADDPWD);
	if (!pBtn) {
		return;
	}
	CRect rcBtn;
	pBtn->GetRect(&rcBtn);
	m_pMainToolBar->ClientToScreen(&rcBtn);
	CSecurityPane dlg(this);
	dlg.m_ptShow = CPoint(rcBtn.left + rcBtn.Width() / 2, rcBtn.bottom + 1);
	int nM = dlg.DoModal();
	if (IDC_STATIC_OPENPWD == nM || IDC_STATIC_PERMPWD == nM) {
		CString csPwd = m_pAmdEdtDoc->GetPassword();
		if (!csPwd.IsEmpty()) {
			CAmdEdt_PwdExistDlg dlg;
			if (IDCANCEL == dlg.DoModal()) {
				return;
			}
		}
		CPasswordProtectionDlg dlg(IDC_STATIC_PERMPWD == nM);
		if (m_pAmdEdtDoc->GetPDDoc()->IsOwner()) {
			dlg.m_csOwnerPwd = csPwd;
		}
		else {
			dlg.m_csUserPwd = csPwd;
		}
		dlg.Init(m_pAmdEdtDoc->GetPDDoc());
		if (IDOK == dlg.DoModal()) {

			ENCRYPT_INFO* pInfo = m_pAmdEdtDoc->GetEncryptInfo();
			if (pInfo) {
				pInfo->m_nType = ENCRYPTE_TYPE_ADD;
				
				pInfo->m_bEncryptMetaData = dlg.m_eEncryptFlag == ENCRYPT_ALL;
				pInfo->m_bDocOpenPwd = dlg.m_bDocOpen;
				pInfo->m_csUserPwd = dlg.m_csUserPwd;
				pInfo->m_bPermPwd = dlg.m_bDocRestriction;
				pInfo->m_csOwnerPwd = dlg.m_csOwnerPwd;
				pInfo->m_nPerm = dlg.m_nPermission;
				pInfo->m_nCipher = dlg.m_nCipher;
				pInfo->m_nKeyLen = dlg.m_nKeyBytes;


				m_pAmdEdtDoc->SetChanged(TRUE);
				CPasswordSaveHintDlg dlg2;
				if (dlg.m_bDocOpen) {
					dlg2.m_csTip1 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_OPENPWD_SUCCESS);
				}

				if (IDOK == dlg2.DoModal()) {
					m_pAmdEdtDoc->Save();
				}
			}

		}
	}
	else if (IDC_STATIC_SECATTR == nM) {
		CDocumentPropertiesDlg dlg;
		dlg.m_nCurSel = 1;
		dlg.m_pAmdDoc = m_pAmdEdtDoc;
		dlg.DoModal();
	}
}
void CAmdEdt_PDFView::OnRemovePwd()
{
	CRemovePasswordPromptDlg dlgPrompt;
	if (IDCANCEL == dlgPrompt.DoModal()) {
		return;
	}

	CPasswordSaveHintDlg dlg2;
	dlg2.m_csTip1 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SEC_REMOVE_SUCCESS);



	if (m_pAmdEdtDoc && m_pAmdEdtDoc->GetPDDoc()) {
		if (m_pAmdEdtDoc->GetPDDoc()->IsOwner())
		{
			ENCRYPT_INFO* pInfo = m_pAmdEdtDoc->GetEncryptInfo();
			if (pInfo) {
				pInfo->m_nType = ENCRYPTE_TYPE_REMOVE;
				m_pAmdEdtDoc->SetChanged(TRUE);
				if (IDOK == dlg2.DoModal()) {
					m_pAmdEdtDoc->Save();
				}
			}
		}
		else {
			m_pAmdEdtDoc->GetPermissionPwd();
			if (m_pAmdEdtDoc->IsOwner()) {
				ENCRYPT_INFO* pInfo = m_pAmdEdtDoc->GetEncryptInfo();
				if (pInfo) {
					pInfo->m_nType = ENCRYPTE_TYPE_REMOVE;
					m_pAmdEdtDoc->SetChanged(TRUE);

					if (IDOK == dlg2.DoModal()) {
						m_pAmdEdtDoc->Save();
					}
				}
			}
			else {
				CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
				AfxMessageBox(csTip, MB_OK);
			}
		}

	}

}

void CAmdEdt_PDFView::OnPlaceSign()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_PLACESIGN)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	iAmdEdt_Document* pAmdDoc = m_pAmdEdtDoc;
	if (NULL == pAmdDoc) {
		return;
	}
	
	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	pAmdDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bModify) {
		pAmdDoc->GetPermissionPwd();
		if (!pAmdDoc->IsOwner()) {
			CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
			AfxMessageBox(csTip, MB_OK);
			return;
		}
	}

	
	
	
	iAmdEdt_Tool* pPlaceTool = theApp.GetTool(TNAME_PLACESIGN);
	if (pPlaceTool) {
		pPlaceTool->OnActivate(TRUE);
	}
}
void CAmdEdt_PDFView::OnUpdatePlaceSign(CCmdUI *pCmdUI)
{
	CStringA csName = theApp.GetCurTool()->GetName();
	BOOL bSignTool = 0 == csName.Compare(TNAME_PLACESIGN);
	pCmdUI->SetCheck(bSignTool);
}

void CAmdEdt_PDFView::OnRedactMark()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool) {
		CStringA csName = pCurTool->GetName();
		if (0 == csName.Compare(TNAME_REDACT)) {
			theApp.SetCurTool(TNAME_HAND, TRUE);
			return;
		}
	}

	iAmdEdt_Document* pAmdDoc = m_pAmdEdtDoc;
	if (NULL == pAmdDoc) {
		return;
	}

	BOOL bModify = TRUE;
	BOOL bInsertDelRotate = TRUE; BOOL bCommentSign = TRUE;
	BOOL bFillFormSign = TRUE; BOOL bCopyText = TRUE; BOOL bContentAccess = TRUE;
	BOOL bAnyExceptExtractPages = TRUE;
	pAmdDoc->GetPerms(bModify, bInsertDelRotate, bCommentSign, bFillFormSign, bCopyText,
		bContentAccess, bAnyExceptExtractPages);
	if (!bCommentSign) {
		CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PERMISSION_RESTRICTION);
		AfxMessageBox(csTip, MB_OK);
		return;
	}

	theApp.SetCurTool(TNAME_REDACT, TRUE);
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_REDACT, GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));
}

static CRedactPanelDlg* _GetRedactPanel(CAmdEdt_PDFView* pView)
{
	if (NULL == pView || NULL == pView->GetRightView()) return NULL;
	CAmdEdt_RedactView* pRedact = pView->GetRightView()->GetRedactView();
	return pRedact ? pRedact->GetPanel() : NULL;
}

void CAmdEdt_PDFView::OnRedactMenuPage()
{
	iAmdEdt_Document* pAmdDoc = m_pAmdEdtDoc;
	if (NULL == pAmdDoc) return;
	theApp.SetCurTool(TNAME_REDACT, TRUE);
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_REDACT, GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));
	if (CRedactPanelDlg* pPanel = _GetRedactPanel(this)) {
		pPanel->MarkWholePage();
	}
}

void CAmdEdt_PDFView::OnRedactMenuApply()
{
	iAmdEdt_Document* pAmdDoc = m_pAmdEdtDoc;
	if (NULL == pAmdDoc) return;
	theApp.SetCurTool(TNAME_REDACT, TRUE);
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_REDACT, GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));
	if (CRedactPanelDlg* pPanel = _GetRedactPanel(this)) {
		pPanel->Refresh(TRUE);
		pPanel->DoApply();
	}
}

void CAmdEdt_PDFView::OnRedactMenuSearch()
{
	iAmdEdt_Document* pAmdDoc = m_pAmdEdtDoc;
	if (NULL == pAmdDoc) return;
	theApp.SetCurTool(TNAME_REDACT, TRUE);
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_REDACT, GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));
	if (CRedactPanelDlg* pPanel = _GetRedactPanel(this)) {
		pPanel->DoSearch();
	}
}

void CAmdEdt_PDFView::OnRedactMenuAppearance()
{
	iAmdEdt_Document* pAmdDoc = m_pAmdEdtDoc;
	if (NULL == pAmdDoc) return;
	theApp.SetCurTool(TNAME_REDACT, TRUE);
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_REDACT, GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));
	if (CRedactPanelDlg* pPanel = _GetRedactPanel(this)) {
		pPanel->DoAppearance();
	}
}

void CAmdEdt_PDFView::OnRedactMenuToggle()
{
	
	
	
	if (RightPanelIsVisible(TYPE_RIGHT_PANE_REDACT)) {
		ShowRightPanel(FALSE, TYPE_RIGHT_PANE_REDACT, GetPageView(0),
			theApp.GetTool(TNAME_SELECTTEXT));
	}
	else {
		iAmdEdt_Document* pAmdDoc = m_pAmdEdtDoc;
		if (NULL == pAmdDoc) return;
		theApp.SetCurTool(TNAME_REDACT, TRUE);
		ShowRightPanel(TRUE, TYPE_RIGHT_PANE_REDACT, GetPageView(0),
			theApp.GetTool(TNAME_SELECTTEXT));
	}
}


static PDSDK_FloatRect _SignatureDefaultRect(iAmdEdt_PageView* pv, int mode)
{
	float w = 0, h = 0;
	pv->GetSize(w, h);
	PDSDK_FloatRect rect;
	if (mode == 2) {
		rect.left = 40; rect.bottom = 40; rect.right = 60; rect.top = 50;
	}
	else {
		rect.left = w - 360; rect.right = w - 40;
		rect.bottom = 50; rect.top = 160;
	}
	if (rect.left < 10) rect.left = 10;
	if (rect.right > w - 10) rect.right = w - 10;
	if (rect.top > h - 10) rect.top = h - 10;
	return rect;
}

static void _OpenSignatureDialog(CAmdEdt_PDFView* pView, iAmdEdt_PageView* pv, int mode, const PDSDK_FloatRect& rect)
{
	if (NULL == pView || NULL == pv) return;
	iAmdEdt_Document* pDoc = pv->GetDocument();
	if (NULL == pDoc) return;
	if (pDoc->IsChanged()) {
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SIG_SAVE_FIRST), pView);
		dlg.DoModal();
		return;
	}
	
	
	
	IPDF_Document* pCopy = PDSDK_NewDocument();
	const wchar_t* path = pDoc->GetPath();
	if (NULL == pCopy || NULL == path || pCopy->Open(path, 0) != 0) {
		if (pCopy) PDSDK_ReleaseDocument(pCopy);
		CString csTitle;
		CAmdEdt_PromptDlg dlg(csTitle, CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SIG_COPY_OPEN_FAIL), pView);
		dlg.DoModal();
		return;
	}
	IPDF_Page* pPage = pCopy->GetPage(pv->GetPageViewIndex());
	if (NULL == pPage) {
		PDSDK_ReleaseDocument(pCopy);
		return;
	}

	CSignatureSignDlg dlg(pCopy, pPage, rect, mode, path, pView);
	if (dlg.DoModal() == IDOK && dlg.m_bSigned) {
		
		
		CAmindPDFDoc* pAmdDoc = pView->GetAmdEdtDoc();
		if (pAmdDoc && !dlg.m_signedPath.IsEmpty()
			&& pAmdDoc->GetPathName().CompareNoCase(dlg.m_signedPath) == 0) {
			pAmdDoc->SetNeedReOpenAfterSave(TRUE);
		}
		theApp.OpenDocumentFile(dlg.m_signedPath);
	}
	PDSDK_ReleaseDocument(pCopy);
}

void CAmdEdt_PDFView::OnDigitalSignPlace()
{
	iAmdEdt_Tool* pCurTool = theApp.GetCurTool();
	if (pCurTool && 0 == CStringA(pCurTool->GetName()).Compare(TNAME_SIGNATURE)) {
		theApp.SetCurTool(TNAME_HAND, TRUE);
		return;
	}
	iAmdEdt_Document* pDoc = m_pAmdEdtDoc;
	if (NULL == pDoc) return;
	m_nSigMode = 0;
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_SIGNATURE, GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));
	if (CAmdEdt_RightPanelView* pRight = GetRightView()) {
		if (CAmdEdt_SignatureView* pSig = pRight->GetSignatureView()) pSig->Refresh(TRUE);
	}
	theApp.SetCurTool(TNAME_SIGNATURE, TRUE);
}

void CAmdEdt_PDFView::OnSignaturePlaced(iAmdEdt_PageView* pPageView, const CRect& rcView)
{
	if (NULL == pPageView) return;
	PDSDK_FloatRect rect;
	pPageView->ViewToPDF(rcView, rect);
	_OpenSignatureDialog(this, pPageView, m_nSigMode, rect);
	theApp.SetCurTool(TNAME_HAND, TRUE);
	if (CAmdEdt_RightPanelView* pRight = GetRightView()) {
		if (CAmdEdt_SignatureView* pSig = pRight->GetSignatureView()) pSig->Refresh(TRUE);
	}
}

void CAmdEdt_PDFView::OnDigitalSignSignDoc()
{
	iAmdEdt_Document* pDoc = m_pAmdEdtDoc;
	if (NULL == pDoc) return;
	iAmdEdt_PageView* pv = pDoc->GetCurPageView();
	if (NULL == pv) return;
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_SIGNATURE, pv, theApp.GetTool(TNAME_SELECTTEXT));
	_OpenSignatureDialog(this, pv, 0, _SignatureDefaultRect(pv, 0));
}

void CAmdEdt_PDFView::OnDigitalSignCertifyVisible()
{
	iAmdEdt_Document* pDoc = m_pAmdEdtDoc;
	if (NULL == pDoc) return;
	iAmdEdt_PageView* pv = pDoc->GetCurPageView();
	if (NULL == pv) return;
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_SIGNATURE, pv, theApp.GetTool(TNAME_SELECTTEXT));
	_OpenSignatureDialog(this, pv, 1, _SignatureDefaultRect(pv, 1));
}

void CAmdEdt_PDFView::OnDigitalSignCertifyInvisible()
{
	iAmdEdt_Document* pDoc = m_pAmdEdtDoc;
	if (NULL == pDoc) return;
	iAmdEdt_PageView* pv = pDoc->GetCurPageView();
	if (NULL == pv) return;
	_OpenSignatureDialog(this, pv, 2, _SignatureDefaultRect(pv, 2));
}

void CAmdEdt_PDFView::OnDigitalSignValidate()
{
	iAmdEdt_Document* pDoc = m_pAmdEdtDoc;
	if (NULL == pDoc || NULL == pDoc->GetPDDoc()) return;
	std::vector<DigitalSignatureItem> items;
	CollectDocumentSignatures(pDoc->GetPDDoc(), items);
	int valid = 0, invalid = 0, expired = 0, unknown = 0;
	for (size_t i = 0; i < items.size(); i++) {
		if (items[i].status == DSIG_VALID) valid++;
		else if (items[i].status == DSIG_INVALID) invalid++;
		else if (items[i].status == DSIG_EXPIRED) expired++;
		else unknown++;
	}
	CString cs;
	cs.Format(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SIG_VALIDATE_SUMMARY),
		(int)items.size(), valid, invalid, expired, unknown);
	CString csTitle;
	CAmdEdt_PromptDlg dlg(csTitle, cs, this);
	dlg.DoModal();
	ShowRightPanel(TRUE, TYPE_RIGHT_PANE_SIGNATURE, pDoc->GetCurPageView(), theApp.GetTool(TNAME_SELECTTEXT));
	if (CAmdEdt_RightPanelView* pRight = GetRightView()) {
		if (CAmdEdt_SignatureView* pSig = pRight->GetSignatureView()) pSig->Refresh(TRUE);
	}
}

void CAmdEdt_PDFView::OnDigitalSignIds()
{
	CDigitalCertStore store;
	store.LoadMyStore(FALSE);
	CSignatureIdsDlg dlg(&store, this);
	dlg.DoModal();
}

void CAmdEdt_PDFView::OnDigitalSignPrefs()
{
	CSignaturePrefsDlg dlg(this);
	dlg.DoModal();
}

void CAmdEdt_PDFView::OnDigitalSignPanel()
{
	if (RightPanelIsVisible(TYPE_RIGHT_PANE_SIGNATURE)) {
		ShowRightPanel(FALSE, TYPE_RIGHT_PANE_SIGNATURE, GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));
	}
	else {
		iAmdEdt_Document* pDoc = m_pAmdEdtDoc;
		if (NULL == pDoc) return;
		iAmdEdt_PageView* pv = pDoc->GetCurPageView();
		ShowRightPanel(TRUE, TYPE_RIGHT_PANE_SIGNATURE, pv, theApp.GetTool(TNAME_SELECTTEXT));
		if (CAmdEdt_RightPanelView* pRight = GetRightView()) {
			if (CAmdEdt_SignatureView* pSig = pRight->GetSignatureView()) pSig->Refresh(TRUE);
		}
	}
}

void CAmdEdt_PDFView::OnDoubleLayerPdf()
{
	CString csFile = m_pAmdEdtDoc ? m_pAmdEdtDoc->GetPath() : CString();
	if (!csFile.IsEmpty()) {
		CDoubleLayerDlg dlg;
		dlg.m_csFile = csFile;
		dlg.m_csPassword = m_pAmdEdtDoc->GetPassword();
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

void CAmdEdt_PDFView::OnOCR()
{
	CAmindPDFDoc* pDoc = m_pAmdEdtDoc;
	if (pDoc) {
		COcrDlg dlg;
		dlg.m_csOcrFile = pDoc->GetPath();
		dlg.m_csOcrPwd = pDoc->GetPassword();
		dlg.DoModal();
	}
}
void CAmdEdt_PDFView::OnCombinFiles()
{
	CString csToolName = L"combin";
	CMultiplDlg dlg;
	dlg.m_nBatchType = TYPE_BATCH_COMBIN;
	dlg.m_csOp = L"combin";
	dlg.m_csOpTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_HOMEPAGE_COMBINPDF);
	dlg.m_csTitle = dlg.m_csOpTitle;
	dlg.m_csDestExt = L".pdf";
	dlg.DoModal();
	if (dlg.NeedOpenDestFile()) {
		CString cs = dlg.GetOpenDestFile();
		theApp.OpenDocumentFile(cs);
	}
}

void CAmdEdt_PDFView::OnToolCompare()
{
	
	
	CAmindPDFView* pOuter = NULL;
	for (CWnd* p = GetParent(); p; p = p->GetParent()) {
		if (p->IsKindOf(RUNTIME_CLASS(CAmindPDFView))) {
			pOuter = (CAmindPDFView*)p;
			break;
		}
	}
	if (!pOuter) return;
	CString csPath;
	if (m_pAmdEdtDoc) csPath = m_pAmdEdtDoc->GetPath();
	ShowCompareFlow(pOuter, csPath);
}

void CAmdEdt_PDFView::OnCompressPDF()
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
			return;

		}
		
	}

	CAmindPDFDoc* pDoc = m_pAmdEdtDoc;
	if (pDoc) {
		CString csFile = pDoc->GetPath();
		CPDFOptimizeDlg dlg(csFile, _UnicodeToUtf8(pDoc->GetPassword()));
		dlg.DoModal();
		if (dlg.IsCompressSuccessed()) {
			theApp.AddAnTry(csToolName);
		}

	}
}
void CAmdEdt_PDFView::OnCreatePDF()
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

void CAmdEdt_PDFView::OnCreateBlankDoc()
{
	CBlankPageSettingDlg dlg;
	if (IDOK == dlg.DoModal()) {
		theApp.CreateBlankDoc(dlg.m_fWidth, dlg.m_fHeight, dlg.m_nPages, dlg.m_csDestTitle);
	}
}
void CAmdEdt_PDFView::OnCreateFromFile()
{
	OnCreatePDF();
}
LRESULT CAmdEdt_PDFView::OnDoPageVisibleEvent(WPARAM wParam, LPARAM lParam)
{
	DoPageVisibleEvent();
	if (m_pFloatBar) {
		m_pFloatBar->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
		m_pFloatBar->SetZoomFactor(m_pViewer->GetZoomFactor());
	}
	if (m_pNumPane) {
		m_pNumPane->SetCurPageToToolPane(m_iCurPageView, GetPageViewCount());
	}
	return 1L;
}

void CAmdEdt_PDFView::DoPageVisibleEvent()
{
	return;
}

void CAmdEdt_PDFView::DoPageOpenAction(int iPage)
{
}
void CAmdEdt_PDFView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	if (bShow) {
		if (m_pMainToolBar) {
			CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
			if (pFrm) {
				pFrm->SetMainToolGroupChecked(m_pMainToolBar->GetCurrentGroupBtnID());
			}
		}
	}
}

void CAmdEdt_PDFView::OnFloatBarPageNumOver(int iPage)
{
	if (CUiConfigState::PageBarHidden()) {
		return;   
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	if (m_pFloatBar) {
		int w, h;
		m_pFloatBar->CalcSize(w, h);
		CRect rcBar = rcClient;
		rcBar.bottom -= 12;
		rcBar.top = rcBar.bottom - h;
		rcBar.left = (rcClient.Width() - w) / 2;
		rcBar.right = rcBar.left + w;
		m_pFloatBar->MoveWindow(rcBar);
		m_rcFloatBar = rcBar;
	}
}

void CAmdEdt_PDFView::ShowReadBarOrPane(CWnd* pBar, BOOL bShow)
{
	
	
	if (CUiConfigState::PageBarHidden()) {
		if (m_pFloatBar != NULL) m_pFloatBar->ShowWindow(SW_HIDE);
		if (m_pNumPane != NULL) m_pNumPane->ShowWindow(SW_HIDE);
		return;
	}
	if (pBar == m_pFloatBar) {
		CRect rcInv;
		if (bShow) {
			m_pFloatBar->ShowWindow(SW_SHOW);
			if (m_pNumPane) {
				m_pNumPane->ShowWindow(SW_HIDE);
				m_pNumPane->GetWindowRect(&rcInv);
			}
		}
		else {
			m_pFloatBar->ShowWindow(SW_HIDE);
			m_pFloatBar->GetWindowRect(&rcInv);
			if (m_pNumPane) {
				m_pNumPane->ShowWindow(SW_SHOW);
			}
		}
		ScreenToClient(&rcInv);
		rcInv.InflateRect(6, 6);
		InvalidateRect(rcInv);
		return;
	}

	if (pBar == m_pNumPane) {
		CRect rcInv;
		if (bShow) {
			m_pNumPane->ShowWindow(SW_SHOW);
			if (m_pFloatBar) {
				m_pFloatBar->GetWindowRect(&rcInv);
				m_pFloatBar->ShowWindow(SW_HIDE);
			}
		}
		else {
			m_pNumPane->ShowWindow(SW_HIDE);
			m_pNumPane->GetWindowRect(&rcInv);
			if (m_pFloatBar) {
				m_pFloatBar->ShowWindow(SW_SHOW);
			}
		}
		ScreenToClient(&rcInv);
		rcInv.InflateRect(6, 6);
		InvalidateRect(rcInv);
	}
}

void CAmdEdt_PDFView::DoAiJob(int iType) {
	if (!theApp.IsLogin()) {
		theApp.DoLogin();
		if (!theApp.IsLogin()){
			return;
		}
	}
	
	
	if (iType == 8) {
		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		if (pFrm) {
		
			if (m_pMainToolBar) {
				CAmdEdt_MainToolBtn* pBtn = m_pMainToolBar->GetBtnByCmdID(ID_MBTN_VIEW_AI_ASSISTANT);
				if (pBtn) {
					CRect rc;
					pBtn->GetRect(&rc);
					m_pMainToolBar->ClientToScreen(&rc);
					
					CPDFAgentDlg* pAgent = pFrm->GetAgentDlg();
					if (pAgent == NULL) {
						pAgent = new CPDFAgentDlg(pFrm);
						pAgent->m_rcShow = rc;
						if (!pAgent->Create(IDD_PDFAGENT, pFrm)) {
							delete pAgent;
							return;
						}
						pFrm->SetAgentDlg(pAgent);
					}
					
					int nDocPages = 0;
					CAmindPDFDoc* pActiveDoc = NULL;
					if (pFrm->GetCurActiveAmdView() != NULL) {
						CAmdEdt_PDFView* pActive = pFrm->GetCurActiveAmdView()->GetPDFView();
						if (pActive != NULL)
							pActiveDoc = pActive->GetAmdEdtDoc();
					}
					if (pActiveDoc != NULL)
						nDocPages = pActiveDoc->GetPageCount();
					pAgent->SetDocPages(nDocPages);
					pAgent->SetDocContextFromDoc(pActiveDoc);
					pAgent->ShowWindow(SW_SHOW);
					pAgent->SetForegroundWindow();
				}
			}
			
		}
	}
	else {
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		ShowRightPanel(TRUE, TYPE_RIGHT_PANE_AI,
		               GetPageView(0), theApp.GetTool(TNAME_SELECTTEXT));

		
		
		
		
		CWnd* pParent = GetParent();
		if (pParent != NULL && pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
			CAmdEdt_AiChatView* pAi = ((CAmdEdt_ShowView*)pParent)->GetAiView();
			if (pAi != NULL) {
				pAi->SetMode((iType == 5) ? CAmdEdt_AiChatView::MODE_SUMMARY
				          : (iType == 7) ? CAmdEdt_AiChatView::MODE_MINDMAP
				          : CAmdEdt_AiChatView::MODE_CHAT_PDF);
				







				if (iType == 7) {
					pAi->TriggerSend();
				}
			}
		}
	}
}
BOOL CAmdEdt_PDFView::IsMainToolBarVisible()
{
	
	
	return (m_pMainToolBar != NULL && m_pMainToolBar->GetSafeHwnd() != NULL
	        && ::IsWindowVisible(m_pMainToolBar->GetSafeHwnd())) ? TRUE : FALSE;
}

CRect CAmdEdt_PDFView::GetMainToolBarPos()
{
	












	CRect rc(0, 0, 0, 0);
	if (m_pMainToolBar == NULL) {
		return rc;
	}
	m_pMainToolBar->GetWindowRect(&rc);
	return rc;
}

CRect CAmdEdt_PDFView::GetFindDlgRect()
{
	






	CRect rc(0, 0, 0, 0);
	if (m_pFindTextDlg == NULL || m_pFindTextDlg->GetSafeHwnd() == NULL) {
		return rc;
	}
	if (!m_pFindTextDlg->IsWindowVisible()) {
		return rc;
	}
	m_pFindTextDlg->GetWindowRect(&rc);
	return rc;
}

CRect CAmdEdt_PDFView::GetMainToolBarContentRect()
{
	










	CRect rcOut(0, 0, 0, 0);
	if (m_pMainToolBar == NULL || m_pMainToolBar->GetSafeHwnd() == NULL) {
		return rcOut;
	}

	CRect rcUnion(0, 0, 0, 0);
	BOOL bAny = FALSE;
	for (int i = 0; i < 256; i++) {                 
		CAmdEdt_MainToolBtn* pBtn = m_pMainToolBar->GetBtn(i);
		if (pBtn == NULL) {
			break;
		}
		if (!pBtn->IsVisible()) {
			continue;                               
		}
		CRect rc;
		pBtn->GetRect(rc);
		if (rc.IsRectEmpty()) {
			continue;
		}
		if (!bAny) {
			rcUnion = rc;
			bAny = TRUE;
		}
		else {
			rcUnion.UnionRect(&rcUnion, &rc);
		}
	}
	if (!bAny) {
		return rcOut;                               
	}
	m_pMainToolBar->ClientToScreen(&rcUnion);
	return rcUnion;
}
BOOL CAmdEdt_PDFView::CreateMainToolbar()
{
	if (m_pMainToolBar) {
		return TRUE;
	}
	m_pMainToolBar = new CMainToolbar();

	




	

	
	if (!m_pMainToolBar->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0)) {
		return FALSE;
	}
	
	
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	int iGroup = pMFrm->GetCurSelGroup();
	m_pMainToolBar->LoadBtns(iGroup);
	
	
	
	
	
	
	RegisterMenuProcToMainTool();
	int w = 0, h = 0;
	m_pMainToolBar->CalcSize(w, h);
	m_pMainToolBar->MoveWindow(CRect(0, 0, w, h));
	CenterMainToolbar();
	m_pMainToolBar->ShowWindow(CUiConfigState::ViewToolbarHidden() ? SW_HIDE : SW_SHOW);
	if (!CUiConfigState::ViewToolbarHidden()) {
		m_pMainToolBar->UpdateWindow();
	}

	
	
	
	if (CMainFrame* pFrm = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd())) {
		if (CAmdEdt_ToolPane* pPane = pFrm->GetToolPane()) {
			pPane->SetCmdTargetWnd(this);
			if (pPane->GetCustomRow() == NULL || pPane->GetCustomRow()->GetBtnCount() == 0) {
				pPane->SyncCustomRow();
			}
			pFrm->RelayoutToolPane();
		}
	}
	return TRUE;
}







void CAmdEdt_PDFView::ApplyUiConfigVisibility()
{
	const BOOL bHideViewBar = CUiConfigState::ViewToolbarHidden();
	if (m_pMainToolBar != NULL) {
		if (bHideViewBar) {
			m_pMainToolBar->ShowWindow(SW_HIDE);
		}
		else {
			m_pMainToolBar->ShowWindow(SW_SHOW);
			CenterMainToolbar();
			m_pMainToolBar->Invalidate();
		}
	}

	if (CUiConfigState::PageBarHidden()) {
		if (m_pFloatBar != NULL) m_pFloatBar->ShowWindow(SW_HIDE);
		if (m_pNumPane != NULL) m_pNumPane->ShowWindow(SW_HIDE);
	}
	else {
		
		
		
		if (m_pFloatBar != NULL) m_pFloatBar->ShowWindow(SW_HIDE);
		if (m_pNumPane != NULL) m_pNumPane->ShowWindow(SW_SHOW);
	}
}

void CAmdEdt_PDFView::ApplyPageModeFromConfig()
{
	if (m_pViewer == NULL) {
		return;
	}
	switch (CUiConfigState::PageMode()) {
	case 1: 
		ChangeShowMode(PDF_SHOWMODE_SINGLE, 1);
		break;
	case 2: 
		ChangeShowMode(PDF_SHOWMODE_CONTINUOUS, 1);
		break;
	case 3: 
		ChangeShowMode(PDF_SHOWMODE_SINGLE_FACING, 2);
		break;
	case 4: 
		ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
		break;
	case 5: 
		SetCoverPage(TRUE);
		ChangeShowMode(PDF_SHOWMODE_CONTINUOUS_FACING, 2);
		break;
	default:
		break; 
	}
}

void CAmdEdt_PDFView::ApplyPageZoomFromConfig()
{
	if (m_pViewer == NULL) {
		return;
	}
	switch (CUiConfigState::PageZoom()) {
	case 1: 
		ZoomTo(ZOOM_MODE_FIT_WIDTH, 1.0);
		break;
	case 2: 
		ZoomTo(ZOOM_MODE_FIT_PAGE, 1.0);
		break;
	case 3: 
		ZoomTo(ZOOM_MODE_FIT_HEIGHT, 1.0);
		break;
	case 4: 
		ZoomTo(ZOOM_MODE_ACTUAL_SIZE, 1.0);
		break;
	default:
		break; 
	}
}

LRESULT CAmdEdt_PDFView::OnUiConfigChanged(WPARAM , LPARAM )
{
	ApplyUiConfigVisibility();
	
	ApplyPageModeFromConfig();
	ApplyPageZoomFromConfig();

	
	
	
	CWnd* pParent = GetParent();
	if (pParent != NULL && pParent->IsKindOf(RUNTIME_CLASS(CAmdEdt_ShowView))) {
		((CAmdEdt_ShowView*)pParent)->ApplyAiPanelFromConfig();
	}
	return 0;
}
void CAmdEdt_PDFView::CenterMainToolbar()
{
	if (m_pMainToolBar) {
		CRect rcView;
		this->GetClientRect(&rcView);
		
		CRect rcBar = amdfloatbars::FitMainToolbar(m_pMainToolBar, rcView);
		m_pMainToolBar->SetWindowPos(NULL, rcBar.left, rcBar.top,
		                             rcBar.Width(), rcBar.Height(), SWP_NOZORDER);
		
		amdfloatbars::SyncToMainFrame();
	}
}

void CAmdEdt_PDFView::OnSetMainToolGroup(UINT iGroup)
{
	if (m_pMainToolBar) {
		CRect rcOld;
		m_pMainToolBar->GetWindowRect(&rcOld);
		m_pMainToolBar->LoadBtns(iGroup);
		int w = 0, h = 0;
		m_pMainToolBar->CalcSize(w, h);
		m_pMainToolBar->MoveWindow(CRect(0, 0, w, h));
		m_pMainToolBar->LayoutBtns();
		CenterMainToolbar();
		

		m_pMainToolBar->Invalidate();
		
		m_pMainToolBar->UpdateWindow();

		CRect rcNew;
		m_pMainToolBar->GetWindowRect(&rcNew);
		CRect rcInv;
		rcInv.UnionRect(rcOld, rcNew);
		rcInv.InflateRect(12, 12);
		ScreenToClient(rcInv);
		InvalidateRect(rcInv);

		RegisterMenuProcToMainTool();

		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		if (pFrm) {
			pFrm->CenterToolGroupTabsToView(this);
			pFrm->SetMainToolPaneCanDraw(TRUE);
		}
	}
}
void CAmdEdt_PDFView::RegisterMenuProcToMainTool()
{
	if (m_pMainToolBar) {
		m_pMainToolBar->SetMenuProc(ID_MBTN_VIEW_SHOWMODE, &_ShowBtnMenu_DisplayMode);
		m_pMainToolBar->SetMenuProc(ID_MBTN_EDIT_WATERMARK, &_ShowBtnMenu_Watermark);
		m_pMainToolBar->SetMenuProc(ID_MBTN_PAGES_BACKGROUND, &_ShowBtnMenu_Background);
		m_pMainToolBar->SetMenuProc(ID_MBTN_EDIT_HEADERFOOTER, &_ShowBtnMenu_HF);
		m_pMainToolBar->SetMenuProc(ID_MBTN_PAGES_BATSECODE, &_ShowBtnMenu_BatesN);
		m_pMainToolBar->SetMenuProc(ID_MBTN_CONVERT_IMAGE, &_ShowBtnMenu_Convert_ToImages);
		m_pMainToolBar->SetMenuProc(ID_HOMEPAGE_CREATEPDF, &_ShowBtnMenu_Tool_CreatePDF);
		m_pMainToolBar->SetMenuProc(ID_MBTN_VIEW_AI_ASSISTANT, &_ShowBtnMenu_AI);
		
		
		m_pMainToolBar->SetMenuProc(ID_MBTN_ANNOT_DRAW, &_ShowBtnMenu_AnnotDraw);
		m_pMainToolBar->SetMenuProc(ID_MBTN_ANNOT_FREETEXT_GRP, &_ShowBtnMenu_FreeText);
		m_pMainToolBar->SetMenuProc(ID_MBTN_ANNOT_MEASURE_GRP, &_ShowBtnMenu_Measure);
		m_pMainToolBar->SetMenuProc(ID_MBTN_ANNOT_MEDIA_GRP, &_ShowBtnMenu_Media);
		m_pMainToolBar->SetMenuProc(ID_MBTN_ANNOT_STAMP, &_ShowBtnMenu_Stamp);
		
		
		SyncAnnotDrawBtnBmp();
	}
}
void CAmdEdt_PDFView::RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar)
{
	if (m_pMainToolBar) {
		m_pMainToolBar->RegisterPopbarToMainBtn(uID, pPopBar);
	}
}
