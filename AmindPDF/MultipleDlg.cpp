#include "pch.h"
#include "MultipleDlg.h"
#include "ocr_local/LangCap.h"
#include "ocr_local/LocalOcr.h"
#include "ocr_local/WinOcrEngine.h"

#include <vector>

#include "Amd_Language.h"

#include "toolpane/filelistWnd.h"
#include "toolpane/filelistBtn.h"
#include "AmindPDF.h"
#include "online/online.h"

#include "arkopdf/Provider.h"
#include "resource.h"   
#include "ExternalModule/json/include/json/json.h"
#include "AmindPDFDoc.h"
#include "dlgs_prompt.h"
#include "PasswordProtectionDlg.h"
#include "Utilities.h"
#include "optimizer/opt_engine.h"
#include "optimizer/opt_settings.h"
#include "dlgWelcome.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"
#include "MultipleDlgList.h"
#include "widgets/menu.h"
#include "MainFrm.h"





#define ID_MULTI_COMBO_OCRLANG (42002)
#define WM_MULTI_OCRLANG_PICKED (WM_USER + 204)
#define WM_MULTI_OCRLANG_DONE   (WM_USER + 205)


static CString OcrStr(STRID nId)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
}


class CConvProg : public iAmdEdt_Progress
{
public:
	CConvProg(CMultiplDlg* pDlg, int nStart)
	{
		m_pDlg = pDlg; m_nStart = nStart; m_bCancel = FALSE; m_fScale = 1.f;
	}
	~CConvProg() {}
	virtual int IsCancel() { return m_bCancel; }
	virtual void SetRange(float min, float max) {}
	virtual void SetCurPos(float pos);
	BOOL m_bCancel;
	float m_fScale;
protected:
	CMultiplDlg* m_pDlg;
	int m_nStart;

};
static UINT _ConvertOnePDFToOtherThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->DoPDFtoOther();
	return 1;
}

static UINT _ConvertCreatePDFThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->DoCreatePDF();
	return 1;
}

static UINT _PageDesignThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->DoPageDesign();
	return 1;
}
static UINT _CombineThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->DoCombine();
	return 1;
}
static UINT _SplitThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->DoSplit();
	return 1;
}
static UINT _CompressThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->DoCompress();
	return 1;
}



static UINT _DoubleLayerThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->DoDoubleLayer();
	return 1;
}

static IPDF_DIBitmap* _LoadBmp(const CString& csImg, CDC* pDC, int iPage) {
	
	int logx = pDC->GetDeviceCaps(LOGPIXELSX);
	int logy = pDC->GetDeviceCaps(LOGPIXELSY);
	

	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return NULL;
	}
	IPDF_Page* pPage = pDoc->GetPage(iPage);
	pPage->ParseContent();
	int page_w = pPage->GetWidth() / 72.f *logx + 0.5f;
	int page_h = pPage->GetHeight() / 72.f *logy + 0.5f;

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, page_w, page_h, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, page_w, page_h);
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

IMPLEMENT_DYNAMIC(CMultiplDlg, CDialogEx)

CMultiplDlg::CMultiplDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
{
	
	m_hBg = NULL;

	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	m_pWndList = NULL;

	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_iCurFile = -1;
	m_pConvThread = NULL;
	m_pBmpNoFile = NULL;
	m_pBmpAddBtn = NULL;
	m_pBmpOpen = NULL;
	m_fVirPos = 0;

	m_nBatchType = -1;
	m_pDesigner = NULL;
	m_bCreateIntoOne = FALSE;
	m_bOCREdit = FALSE;
	m_nSplitType = -1;
	m_nCmprsMode = -1;
	m_nPageDesignMode = -1;
	m_nCurPos = 0;
	m_bExitThread = FALSE;
	m_bCancelling = FALSE;
	m_bConvErrShown = FALSE;
	m_pConvProg = NULL;

	m_bAuto = FALSE;
	m_bAllIntoOne = FALSE;
	m_bDestPathSameAsSrc = FALSE;
	m_pEnumFolderThread = NULL;

	m_iHoveringBtn = -1;
	m_bFinished = FALSE;
	m_bInOpenOutputBtn = FALSE;

	m_bNeedOpenFile = FALSE;
	m_bOpenResultsAfterClose = FALSE;
}

CMultiplDlg::~CMultiplDlg()
{
}
float CMultiplDlg::GetOneFilePercentPos()
{
	int nFiles = m_pWndList->CountItems();
	if (nFiles <= 1) {
		return 1.f;
	}
	return (100.f) / (float)nFiles/100.f;
}
void CMultiplDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);

	DDX_Control(pDX, IDC_BTN_ADDFILE, m_btnAddFile);


	DDX_Control(pDX, IDC_CHECK_SAMEFOLDER, m_chckSameFolder);
	DDX_Control(pDX, IDC_EDIT_FOLDER, m_edtFolder);
	DDX_Control(pDX, IDC_BTN_BROWS, m_btnBrowse);
	DDX_Control(pDX, IDC_STATIC_PROG_AREA, m_prg);


	DDX_Control(pDX, IDC_EDIT_MAX, m_edtMax);
}


BOOL CMultiplDlg::DestroyWindow()
{
	
	
	if (m_pOcrLangThread) {
		m_bOcrLangInstallCanceled = TRUE;
		WaitForSingleObject(m_pOcrLangThread->m_hThread, 10000);
		m_pOcrLangThread = NULL;
	}

	if (m_fontOperation.GetSafeHandle())
		m_fontOperation.DeleteObject();
	if (m_fontDesc.GetSafeHandle())
		m_fontDesc.DeleteObject();
	if (m_fontCurProg.GetSafeHandle())
		m_fontCurProg.DeleteObject();

	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}

	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	if (m_pWndList) {
		m_pWndList->DestroyWindow();
		delete m_pWndList;
		m_pWndList = NULL;
	}
	if (m_fontTitleBar.GetSafeHandle()) {
		m_fontTitleBar.DeleteObject();
	}
	
	if (m_pBmpNoFile) {
		m_pBmpNoFile->Release();
		m_pBmpNoFile = NULL;
	}
	if (m_pBmpAddBtn) {
		m_pBmpAddBtn->Release();
		m_pBmpAddBtn = NULL;
	}
	if (m_pBmpOpen) {
		m_pBmpOpen->Release();
		m_pBmpOpen = NULL;
	}
	int n = m_lsIcons.GetSize();
	for (int i = 0; i < n; i++) {
		IPDF_DIBitmap* p = m_lsIcons[i];
		if (p) {
			p->Release();
		}
	}
	return CDialogEx::DestroyWindow();
}
BEGIN_MESSAGE_MAP(CMultiplDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()

	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCLBUTTONUP()
	ON_WM_NCRBUTTONUP()
	ON_WM_NCRBUTTONDOWN()
	ON_WM_NCMOUSEMOVE()
	ON_WM_NCMOUSEHOVER()
	ON_WM_NCMOUSELEAVE()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCCREATE()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	ON_WM_NCACTIVATE()
	ON_WM_NCHITTEST()
	ON_BN_CLICKED(IDC_BTN_ADDFILE, &CMultiplDlg::OnBnClickedAddFiles)

	ON_BN_CLICKED(IDC_BTN_BROWS, &CMultiplDlg::OnBnClickedBrowse)
	ON_BN_CLICKED(IDC_CHECK_SAMEFOLDER, &CMultiplDlg::OnBnClickedCheckSamePath)

	ON_MESSAGE(UMSG_COMBO_SEL_CHANGE, OnSelchangeCombo)
	ON_MESSAGE(MSG_ENUMFILE_FINISH, OnMsgEnumFileFinish)
	ON_MESSAGE(WM_MULTI_OCRLANG_PICKED, OnOcrLangPicked)
	ON_MESSAGE(WM_MULTI_OCRLANG_DONE, OnOcrLangInstallDone)
END_MESSAGE_MAP()




static void _LoadMaskBmp(const CString& csImg, int width, int height,
	IPDF_DIBitmap*& pN, IPDF_DIBitmap*& pHov, IPDF_DIBitmap*& pSel, IPDF_DIBitmap*& pSelHov) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	int nPages = pDoc->GetPageCount();
	for (int i = 0; i < nPages; i++) {
		IPDF_Page* pPage = pDoc->GetPage(i);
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

		if (i == 0) {
			pN = pBmp;
		}
		else if (i == 1) {
			if (nPages == 2) {
				pSel = pBmp;
				pHov = NULL;
			}
			else {
				pHov = pBmp;
			}

		}
		else if (i == 2) {
			pSel = pBmp;
		}
		else if (i == 3) {
			pSelHov = pBmp;
		}

	}


	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);
}
CString _GetMyDocFonder()
{
	TCHAR m_lpszDefaultDir[MAX_PATH] = { 0 };
	TCHAR szDocument[MAX_PATH] = { 0 };
	memset(m_lpszDefaultDir, 0, MAX_PATH);


	LPITEMIDLIST pidl = NULL;
	SHGetSpecialFolderLocation(NULL, CSIDL_PERSONAL, &pidl);
	if (pidl && SHGetPathFromIDList(pidl, szDocument))
	{
		GetShortPathName(szDocument, m_lpszDefaultDir, MAX_PATH);
	}

	return CString(szDocument);
}

static _FloatToolGroupBtn g_ToolGroup2[] = {
	{ID_FILEITEM_BTN_MOVEUP, 0, 0, L"FileItemTools\\moveup.pdf"},
	{ID_FILEITEM_BTN_MOVEDOWN, 0, 0, L"FileItemTools\\movedown.pdf"},
	{ID_FILEITEM_BTN_DELETE, 0, 0, L"FileItemTools\\delete.pdf"}
};


struct _OP_ITEM {
	LPCWSTR m_csOP;
	int m_iOpID;
	UINT m_nTitleID;
	LPCWSTR m_csExt;
};
static _OP_ITEM g_arrOps[] = {
{L"pdf-to-word",0, IDS_MULTDLG_CONV_PDF_TO_WORD, L".docx"},
{L"pdf-to-ppt",1, IDS_MULTDLG_CONV_PDF_TO_PPT, L".pptx"},
{L"pdf-to-excel",2, IDS_MULTDLG_CONV_PDF_TO_EXCCEL, L".xlsx"},
{L"pdf-to-text",3, IDS_MULTDLG_CONV_PDF_TO_TEXT, L".txt"},
{L"pdf-to-png",4, IDS_MULTDLG_CONV_PDF_TO_PNG, L".png"},
{L"pdf-to-jpg",5, IDS_MULTDLG_CONV_PDF_TO_JPG, L".jpg"},
{L"word-to-pdf",6, 0, L".pdf"},
{L"ppt-to-pdf",7, 0, L".pdf"},
{L"excel-to-pdf",8, 0, L".pdf"},
{L"images-to-pdf",9, 0, L".pdf"},
{L"text-to-pdf",10, 0, L".pdf"},
{L"pdf-to-ocr",11, IDS_MULTDLG_OCR_SEARCH, L"_OCR.pdf"},
{L"pdf-to-ocr",12, IDS_MULTDLG_OCR_EDIT, L"_OCR.pdf"},
{L"add-bg",13, IDS_MULTDLG_ADDBG, L".pdf"},
{L"update-bg",14, IDS_MULTDLG_UPDATEBG, L".pdf"},
{L"remove-bg",15, IDS_MULTDLG_REMOVEBG, L".pdf"},
{L"add-wm",16, IDS_MULTDLG_ADDWM, L".pdf"},
{L"update-wm",17, IDS_MULTDLG_UPDATEWM, L".pdf"},
{L"remove-wm",18, IDS_MULTDLG_REMOVEWM, L".pdf"},
{L"add-hf",19, IDS_MULTDLG_ADDHF, L".pdf"},
{L"update-hf", 20, IDS_MULTDLG_UPDATEHF, L".pdf"},
{L"remove-hf", 21, IDS_MULTDLG_REMOVEHF, L".pdf"},
{L"add-bates", 22, IDS_MULTDLG_ADDBATES, L".pdf"},
{ L"update-bates", 23, IDS_MULTDLG_UPDATEBATES, L".pdf"},
{ L"remove-bates", 24, IDS_MULTDLG_REMOVEBATES, L".pdf"},
{L"combin", 25, IDS_MULTDLG_COMBIN, L".pdf"},
{L"split", 26, IDS_MULTDLG_SPLIT_PAGES, L".pdf"},
{L"split", 26, IDS_MULTDLG_SPLIT_TOPBM, L".pdf"},
{L"split", 26, IDS_MULTDLG_SPLIT_SIZE, L".pdf"},
{L"compress", 27, IDS_MULTDLG_CMPRS_MAXIUM, L"_Copress.pdf"},
{L"compress", 27, IDS_MULTDLG_CMPRS_HIGHT, L"_Copress.pdf"},
{L"compress", 27, IDS_MULTDLG_CMPRS_MIDUM, L"_Copress.pdf"},
{L"compress", 27, IDS_MULTDLG_COMPRS_LOW, L"_Copress.pdf"}
};


static CString _GetAddFolderFilter(const CString& csOp, const CString& csSrcType, int nBatchType)
{
	if (!csSrcType.IsEmpty())
		return csSrcType;
	if (0 == csOp.CompareNoCase(L"images-to-pdf"))
		return L"png,jpg,jpeg,bmp,gif,tif,tiff,webp";
	if (0 == csOp.CompareNoCase(L"word-to-pdf"))
		return L"doc,docx,rtf,odt";
	if (0 == csOp.CompareNoCase(L"ppt-to-pdf"))
		return L"ppt,pptx,odp";
	if (0 == csOp.CompareNoCase(L"excel-to-pdf"))
		return L"xls,xlsx,csv,ods";
	if (0 == csOp.CompareNoCase(L"text-to-pdf"))
		return L"txt";
	if (0 == csOp.CompareNoCase(L"html-to-pdf"))
		return L"html,htm";
	if (nBatchType == TYPE_BATCH_CREAT)
		return L"pdf,doc,docx,rtf,odt,ppt,pptx,odp,xls,xlsx,csv,ods,txt,html,htm,png,jpg,jpeg,bmp,gif,tif,tiff,ofd";
	return L"pdf";
}

static bool _ExtInFilter(const CString& csExt, const CString& csTypes)
{
	CString csLow = csTypes;
	csLow.MakeLower();
	int pos = 0;
	while (pos < csLow.GetLength()) {
		int end = csLow.Find(L',', pos);
		if (end < 0) end = csLow.GetLength();
		CString csOne = csLow.Mid(pos, end - pos);
		csOne.Trim();
		if (!csOne.IsEmpty() && csOne == csExt)
			return true;
		pos = end + 1;
	}
	return false;
}

static void _FindInFolder(const CString& csFolder, CMutiDlg_FileListWnd* pList,
                          const CString& csTypes) {
	CString csFindFolder = csFolder;
	if (csFindFolder.ReverseFind(L'\\') != (csFindFolder.GetLength() - 1)) {
		csFindFolder += L"\\";
	}
	CFileFind finder;
	BOOL bFind = finder.FindFile(csFindFolder + L"*");
	while (bFind) {
		
		if (!finder.IsDots()) {
			CString csPath = finder.GetFilePath();
			if (finder.IsDirectory()) {
				_FindInFolder(csPath, pList, csTypes);
			}
			else {
				int nPos = csPath.ReverseFind(L'.');
				if (nPos > 0) {
					CString csExt = csPath.Mid(nPos + 1);
					csExt.MakeLower();
					if (_ExtInFilter(csExt, csTypes)) {
						pList->AddFile(csPath);
					}
				}
			}
		}
		bFind = finder.FindNextFile();
	}
}
static UINT _EnumFileThreadProc(LPVOID param) {
	CMultiplDlg* pDlg = (CMultiplDlg*)param;
	pDlg->EnumFile();
	pDlg->PostMessage(MSG_ENUMFILE_FINISH);
	return 1;
}
BOOL CMultiplDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
BOOL CMultiplDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	pSkinMgr->LoadMultiDlgIcons(m_lsIcons);


	m_btnOK.EnableWindow(FALSE);
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	m_chckSameFolder.SetBgClr(pSkinMgr->m_clrDlgBg);
	m_chckSameFolder.LoadColorsFromSkinMgr();
	



	m_fontTitleBar.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	m_fontOperation.CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	m_fontDesc.CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	m_fontCurProg.CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);



	m_prg.SetProgress(0);
	










	m_btnAddFile.ShowWindow(SW_HIDE);
	CRect rcBtn;
	m_btnAddFile.GetWindowRect(&rcBtn);
	ScreenToClient(&rcBtn);
	int nSpace = 2;
	int nDropW = 40;
	m_rcAddFileBtn = rcBtn;
	m_rcAddFileBtn.right -= (nDropW + nSpace);
	m_rcAddFileDropBtn = rcBtn;
	m_rcAddFileDropBtn.left = m_rcAddFileBtn.right + nSpace;

	
	
	COLORREF clrEdtNcBg = pSkinMgr->m_clrDlgBg.ToCOLORREF();
	COLORREF clrEdtNcBgCold = pSkinMgr->m_clrDlgEditBgCold.ToCOLORREF();

	m_edtFolder.SetClrNC(clrEdtNcBg, clrEdtNcBgCold);
	
	m_edtFolder.SetParentDrawnBorder();
	m_edtFolder.SetVCenterText(FALSE);

	
	m_edtMax.SetClrNC(clrEdtNcBg, clrEdtNcBgCold);
	m_edtMax.SetParentDrawnBorder();
	m_edtMax.SetVCenterText(FALSE);
	m_edtMax.ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_MAX)->ShowWindow(SW_HIDE);
	GetDlgItemText(IDC_STATIC_MAX, m_csMaxWhat);

	m_btnBrowse.SetColors(pSkinMgr->m_clrDlgBtnN.ToCOLORREF(),
		pSkinMgr->m_clrDlgBtnHov.ToCOLORREF(), pSkinMgr->m_clrDlgBtnSel.ToCOLORREF());
	
	m_btnBrowse.SetBgClr(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	m_btnBrowse.SetImgs(m_lsIcons[ICON_MULTIDLG_OPEN], NULL, NULL);
	CRect rcList;
	GetDlgItem(IDC_STATIC_LIST)->GetWindowRect(&rcList);
	ScreenToClient(&rcList);
	m_pWndList = new CMutiDlg_FileListWnd();
	

	
	m_pWndList->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN | WS_VISIBLE, rcList, this, 0);
	
	m_pWndList->SetNoFileIcon(m_lsIcons[ICON_MULTIDLG_NOFILE]);
	GetDlgItem(IDC_STATIC_LIST)->ShowWindow(SW_HIDE);



	if (m_csTitle.IsEmpty()) {
		GetWindowText(m_csTitle);
	
	}
	
	CString csDoc = _GetMyDocFonder();
	m_edtFolder.SetWindowText(csDoc);


	m_cmbFormat.CreateFromArea(ID_MULTI_COMBO_FORMAT, IDC_STATIC_FORMATCOMBO, this);
	InitFormatCombo();
	if (m_nBatchType == TYPE_BATCH_SPLIT) {
		m_edtMax.ShowWindow((m_nSplitType != 1)? SW_SHOW : SW_HIDE);
		GetDlgItem(IDC_STATIC_MAX)->ShowWindow(SW_SHOW);
	}
	GetDlgItem(IDC_STATIC_M)->ShowWindow(((m_nSplitType == 2)
		&& m_nBatchType == TYPE_BATCH_SPLIT)? SW_SHOW : SW_HIDE);
	SetDlgItemInt(IDC_EDIT_MAX, 1);

	
	UINT uStcs[2] = { IDC_STATIC_MAX, IDC_STATIC_M };
	int n = sizeof(uStcs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	UINT uStcs2[2] = { IDC_STATIC_OUTPUTFORMAT, IDC_STATIC_OUTPUT };
	n = sizeof(uStcs2) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uStcs2[i])->ShowWindow(SW_HIDE);
	}

	m_csOpenOutput = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_OPENOUTPUTFOLDER);
	
	if (m_bAuto) {
		
		m_pEnumFolderThread = ::AfxBeginThread(_EnumFileThreadProc, this);
		
		if (m_bDestPathSameAsSrc) {
			m_chckSameFolder.SetCheck(BST_CHECKED);
		}
		if (!m_csTarget.IsEmpty()) {
			m_edtFolder.SetWindowText(m_csTarget);
		}
		
	}
	return TRUE;  
				  
}
LRESULT CMultiplDlg::OnMsgEnumFileFinish(WPARAM wParam, LPARAM lParam)
{
	m_btnOK.EnableWindow(TRUE);
	OnOK();
	return 0L;
}
void CMultiplDlg::EnumFile()
{
	const CString csTypes = _GetAddFolderFilter(m_csOp, m_csSrcType, m_nBatchType);
	int nSrcs = m_csSrc.GetSize();
	for (int i = 0; i < nSrcs; i++) {
		CString cs = m_csSrc[i];
		DWORD dw = ::GetFileAttributes(cs);
		if (dw == 0xFFFFFFFF) {
			continue;
		}
		if (dw&FILE_ATTRIBUTE_DIRECTORY) {
			_FindInFolder(cs, m_pWndList, csTypes);
		}
		else {
			int nPos = cs.ReverseFind(L'.');
			if (nPos > 0) {
				CString csExt = cs.Mid(nPos + 1);
				csExt.MakeLower();
				if (_ExtInFilter(csExt, csTypes)) {
					m_pWndList->AddFile(cs);
				}
			}

		}
		
		
		if (m_pWndList->CountItems() > 0) {
			m_pWndList->ShowWindow(SW_SHOW);
			m_btnOK.EnableWindow(TRUE);
		}

	}
	m_pWndList->SortItemsByName();
}

void CMultiplDlg::InitFormatCombo() {
	m_cmbFormat.Clear();
	int iOp = -1;
	int nOps = sizeof(g_arrOps) / sizeof(_OP_ITEM);
	for (int i = 0; i < nOps; i++) {
		if (0 == m_csOp.Compare(g_arrOps[i].m_csOP)) {
			iOp = i;
			break;
		}
	}
	if (m_nBatchType == TYPE_BATCH_CONV) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_CONV);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);
		CUIntArray arrItems;
		arrItems.Add(0); arrItems.Add(1);
		arrItems.Add(2); arrItems.Add(3);
		arrItems.Add(4); arrItems.Add(5);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			UINT nID = g_arrOps[i].m_nTitleID;
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", nID);
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, i);
		}
		
		if (iOp >= 0 && iOp <= 5) {
			m_cmbFormat.SetCurSel(iOp);
		}
	}
	else if(m_nBatchType == TYPE_BATCH_CREAT) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_CREAT);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);
		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_CREATPDF_SINGLE);
		arrItems.Add(IDS_MULTDLG_CREATPDF_INTOONE);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_cmbFormat.SetCurSel(0);
		m_bCreateIntoOne = FALSE;
	}
	else if (m_nBatchType == TYPE_BATCH_OCR) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_OCR);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);

		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_OCR_EDIT);
		arrItems.Add(IDS_MULTDLG_OCR_SEARCH);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_cmbFormat.SetCurSel(0);   
		BuildOcrLanguageUi();
	}
	else if (m_nBatchType == TYPE_BATCH_DOUBLELAYER) {
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, OcrStr(IDS_DL_MERGE_LABEL));
		m_cmbFormat.AddString(OcrStr(IDS_DL_MERGE_PER_FILE));
		m_cmbFormat.AddString(OcrStr(IDS_DL_MERGE_ONE));
		m_cmbFormat.SetCurSel(0);
		BuildDoubleLayerUi();
	}
	else if (m_nBatchType == TYPE_BATCH_BG) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_PAGEDESIGN);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);

		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_ADDBG);
		arrItems.Add(IDS_MULTDLG_UPDATEBG);
		arrItems.Add(IDS_MULTDLG_REMOVEBG);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_nPageDesignMode = iOp - 13;
		m_cmbFormat.SetCurSel(m_nPageDesignMode);
		
	}
	else if (m_nBatchType == TYPE_BATCH_WM) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_PAGEDESIGN);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);
		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_ADDWM);
		arrItems.Add(IDS_MULTDLG_UPDATEWM);
		arrItems.Add(IDS_MULTDLG_REMOVEWM);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_nPageDesignMode = iOp - 16;
		m_cmbFormat.SetCurSel(m_nPageDesignMode);
	}
	else if (m_nBatchType == TYPE_BATCH_HF) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_PAGEDESIGN);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);
		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_ADDHF);
		arrItems.Add(IDS_MULTDLG_UPDATEHF);
		arrItems.Add(IDS_MULTDLG_REMOVEHF);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_nPageDesignMode = iOp - 19;
		m_cmbFormat.SetCurSel(m_nPageDesignMode);
	}
	else if (m_nBatchType == TYPE_BATCH_BATES) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_PAGEDESIGN);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);
		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_ADDBATES);
		arrItems.Add(IDS_MULTDLG_UPDATEBATES);
		arrItems.Add(IDS_MULTDLG_REMOVEBATES);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_nPageDesignMode = iOp - 22;
		m_cmbFormat.SetCurSel(m_nPageDesignMode);
	}
	else if (m_nBatchType == TYPE_BATCH_COMBIN) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_COMBIN);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_COMBIN);
		CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
		m_cmbFormat.SetItemData(pItem, IDS_MULTDLG_COMBIN);
		m_cmbFormat.SetCurSel(0);
	}
	else if (m_nBatchType == TYPE_BATCH_SPLIT) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_SPLIT);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);

		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_SPLIT_PAGES);
		arrItems.Add(IDS_MULTDLG_SPLIT_TOPBM);
		arrItems.Add(IDS_MULTDLG_SPLIT_SIZE);
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_cmbFormat.SetCurSel(0);
		m_nSplitType = 0;
	}
	else if (m_nBatchType == TYPE_BATCH_COMPRESS) {
		CString csLable = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_BATCH_COMPRS);
		SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, csLable);

		CUIntArray arrItems;
		arrItems.Add(IDS_MULTDLG_CMPRS_MAXIUM);
		arrItems.Add(IDS_MULTDLG_CMPRS_HIGHT);
		arrItems.Add(IDS_MULTDLG_CMPRS_MIDUM);
		arrItems.Add(IDS_MULTDLG_COMPRS_LOW);
		
		int nItems = arrItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", arrItems.GetAt(i));
			CAmdEdt_DropItem* pItem = m_cmbFormat.AddString(cs);
			m_cmbFormat.SetItemData(pItem, arrItems.GetAt(i));
		}
		m_cmbFormat.SetCurSel(1);
		m_nCmprsMode = 2;
	}
	
}
LRESULT CMultiplDlg::OnSelchangeCombo(WPARAM wParam, LPARAM lParam) {
	int ctrlID = (int)wParam;
	if (ctrlID == ID_MULTI_COMBO_FORMAT) {
		if (m_nBatchType == TYPE_BATCH_CONV) {
			CAmdEdt_DropItem* pItem = m_cmbFormat.GetCurSel();
			int op = pItem->GetItemData();
			int iOp = -1;
			int nOps = sizeof(g_arrOps) / sizeof(_OP_ITEM);
			for (int i = 0; i < nOps; i++) {
				if (op == g_arrOps[i].m_iOpID) {
					m_csOp = g_arrOps[i].m_csOP;
					m_csDestExt = g_arrOps[i].m_csExt;
					
					
					if (0 == _wcsicmp(g_arrOps[i].m_csOP, L"pdf-to-ocr"))
						m_csDestExt.Format(L"_%s.pdf", (LPCWSTR)OcrStr(IDS_OCR_SUFFIX));
					return 1;
				}
			}

		}
		else if (m_nBatchType == TYPE_BATCH_CREAT) {
			CAmdEdt_DropItem* pItem = m_cmbFormat.GetCurSel();
			int nTitleID = pItem->GetItemData();
			m_bCreateIntoOne = (nTitleID == IDS_MULTDLG_CREATPDF_INTOONE);
			if (m_bCreateIntoOne) {
				m_chckSameFolder.SetCheck(BST_UNCHECKED);
			}
		}
		else if (m_nBatchType == TYPE_BATCH_OCR) {
			CAmdEdt_DropItem* pItem = m_cmbFormat.GetCurSel();
			int nTitleID = pItem->GetItemData();
			m_bOCREdit = (nTitleID == IDS_MULTDLG_OCR_EDIT);
			Invalidate();   
		}
		else if (m_nBatchType == TYPE_BATCH_BG) {
			m_nPageDesignMode = m_cmbFormat.GetCurSelItem();
		}
		else if (m_nBatchType == TYPE_BATCH_WM) {
			m_nPageDesignMode = m_cmbFormat.GetCurSelItem();
		}
		else if (m_nBatchType == TYPE_BATCH_HF) {
			m_nPageDesignMode = m_cmbFormat.GetCurSelItem();
		}
		else if (m_nBatchType == TYPE_BATCH_BATES) {
			m_nPageDesignMode = m_cmbFormat.GetCurSelItem();
		}
		else if (m_nBatchType == TYPE_BATCH_COMBIN) {

		}
		else if (m_nBatchType == TYPE_BATCH_SPLIT) {
			CString csMaxWhat = m_csMaxWhat;
			CAmdEdt_DropItem* pItem = m_cmbFormat.GetCurSel();
			int nTitleID = pItem->GetItemData();
			if (nTitleID == IDS_MULTDLG_SPLIT_PAGES) {
				m_nSplitType = 0;
			}
			else if (nTitleID == IDS_MULTDLG_SPLIT_TOPBM) {
				m_nSplitType = 1;
				
			}
			else if (nTitleID == IDS_MULTDLG_SPLIT_SIZE) {
				m_nSplitType = 2;
				csMaxWhat = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_MULTDLG_MAXSIZE);
			}
			SetDlgItemText(IDC_STATIC_MAX, csMaxWhat);
			GetDlgItem(IDC_STATIC_MAX)->ShowWindow((m_nSplitType != 1) ? SW_SHOW : SW_HIDE);
			m_edtMax.ShowWindow((m_nSplitType!=1) ? SW_SHOW : SW_HIDE);
			GetDlgItem(IDC_STATIC_M)->ShowWindow((m_nSplitType == 2) ? SW_SHOW : SW_HIDE);
			CRect rc1, rc2;
			GetDlgItem(IDC_STATIC_MAX)->GetWindowRect(rc1);
			GetDlgItem(IDC_STATIC_M)->GetWindowRect(rc2);
			CRect rc;
			rc.UnionRect(rc1, rc2);
			ScreenToClient(&rc);
			rc.InflateRect(6, 6);
			InvalidateRect(rc);
		}
		else if (m_nBatchType == TYPE_BATCH_COMPRESS) {
			CAmdEdt_DropItem* pItem = m_cmbFormat.GetCurSel();
			int nTitleID = pItem->GetItemData();
			if (nTitleID == IDS_MULTDLG_COMPRS_LOW) {
				m_nCmprsMode = 0;
			}
			else if (nTitleID == IDS_MULTDLG_CMPRS_MIDUM) {
				m_nCmprsMode = 1;
			}
			else if (nTitleID == IDS_MULTDLG_CMPRS_HIGHT) {
				m_nCmprsMode = 2;
			}
			else if (nTitleID == IDS_MULTDLG_CMPRS_MAXIUM) {
				m_nCmprsMode = 3;
			}
		}
	}
	else if (ctrlID == ID_MULTI_COMBO_OCRLANG) {
		if (m_bOcrFillingCombos)
			return 1L;

		const int nSel = m_cmbOcrLang.GetCurSelItem();
		if (nSel < 0 || nSel >= m_arrOcrLangTags.GetSize() || nSel == m_nOcrLangSel)
			return 1L;

		if (nSel == 0 || m_arrOcrLangInstalled[nSel]) {
			m_nOcrLangSel = nSel;   
			return 1L;
		}

		
		
		PostMessage(WM_MULTI_OCRLANG_PICKED, (WPARAM)nSel, 0);
	}
	return 1L;
}



class COcrLangInstallProgress : public iAmdEdt_Progress
{
public:
	explicit COcrLangInstallProgress(CMultiplDlg* dlg) : m_dlg(dlg) {}
	int IsCancel() override { return m_dlg->IsOcrLangInstallCanceled() ? 1 : 0; }
	void SetRange(float, float) override {}
	void SetCurPos(float) override {}
private:
	CMultiplDlg* m_dlg;
};

LRESULT CMultiplDlg::OnOcrLangPicked(WPARAM wParam, LPARAM)
{
	if (m_bOcrLangInstalling)
		return 0;

	const int nSel = (int)wParam;
	if (nSel <= 0 || nSel >= m_arrOcrLangTags.GetSize() || nSel == m_nOcrLangSel)
		return 0;
	if (m_arrOcrLangInstalled[nSel]) {
		m_nOcrLangSel = nSel;
		return 0;
	}

	CString csName;
	m_cmbOcrLang.GetLBText(nSel, csName);

	CString csMsg;
	csMsg.Format(
		OcrStr(IDS_OCR_INSTALL_PROMPT),
		(LPCWSTR)csName);
	if (MessageBox(csMsg, OcrStr(IDS_OCR_INSTALL_TITLE), MB_ICONQUESTION | MB_YESNO) != IDYES) {
		m_cmbOcrLang.SetCurSel(m_nOcrLangSel);   
		return 0;
	}

	StartOcrLangInstall(nSel);
	return 0;
}

void CMultiplDlg::StartOcrLangInstall(int nItem)
{
	m_csOcrLangInstallTag = m_arrOcrLangTags[nItem];
	m_cmbOcrLang.GetLBText(nItem, m_csOcrLangInstallName);

	m_bOcrLangInstallCanceled = FALSE;
	m_bOcrLangInstalling = TRUE;

	m_cmbOcrLang.SetCmbEnable(FALSE);
	m_cmbOcrLang.SetTitle(OcrStr(IDS_OCR_INSTALLING));
	m_cmbOcrLang.StartMarquee();
	m_btnOK.EnableWindow(FALSE);

	m_pOcrLangThread = AfxBeginThread([](LPVOID p) -> UINT {
		((CMultiplDlg*)p)->RunOcrLangInstall();
		return 0;
	}, this);
}

void CMultiplDlg::RunOcrLangInstall()
{
	COcrLangInstallProgress prog(this);
	CString csDetail;
	const int nResult = (int)ocr::InstallLangCap(m_csOcrLangInstallTag, &prog, csDetail);
	PostMessage(WM_MULTI_OCRLANG_DONE, (WPARAM)nResult, (LPARAM)new CString(csDetail));
}

LRESULT CMultiplDlg::OnOcrLangInstallDone(WPARAM wParam, LPARAM lParam)
{
	CString* pDetail = (CString*)lParam;
	CString csDetail = pDetail ? *pDetail : CString();
	delete pDetail;

	m_pOcrLangThread = NULL;
	m_bOcrLangInstalling = FALSE;
	m_cmbOcrLang.StopMarquee();
	m_cmbOcrLang.SetCmbEnable(TRUE);
	m_btnOK.EnableWindow(TRUE);

	const int nResult = (int)wParam;
	const bool bUserCanceled = (m_bOcrLangInstallCanceled != FALSE);
	const CString csTag = m_csOcrLangInstallTag;
	const CString csName = m_csOcrLangInstallName;
	
	
	const CString csPrevTag = (m_nOcrLangSel > 0 && m_nOcrLangSel < m_arrOcrLangTags.GetSize())
	                          ? m_arrOcrLangTags[m_nOcrLangSel] : CString();

	if (nResult == ocr::LangCapOk && !bUserCanceled) {
		FillOcrLangCombo(csTag);
		if (m_nOcrLangSel > 0 && m_arrOcrLangInstalled[m_nOcrLangSel])
			return 0;
		
		FillOcrLangCombo(csPrevTag);
		MessageBox(OcrStr(IDS_OCR_INSTALL_NOT_LIVE),
		           OcrStr(IDS_OCR_INSTALL_TITLE), MB_ICONINFORMATION | MB_OK);
		return 0;
	}

	FillOcrLangCombo(csPrevTag);
	if (bUserCanceled)
		return 0;

	CString csMsg;
	switch (nResult) {
	case ocr::LangCapCanceled:
		csMsg = OcrStr(IDS_OCR_INSTALL_UAC_CANCEL);
		break;
	case ocr::LangCapNotFound:
		csMsg.Format(OcrStr(IDS_OCR_INSTALL_NOT_FOUND),
		             (LPCWSTR)csName);
		break;
	case ocr::LangCapUnsupported:
		csMsg = OcrStr(IDS_OCR_INSTALL_UNSUPPORTED);
		break;
	default:
		csMsg = OcrStr(IDS_OCR_INSTALL_FAILED);
		if (!csDetail.IsEmpty()) {
			csMsg += L"\n\n";
			csMsg += csDetail;
		}
		break;
	}
	MessageBox(csMsg, OcrStr(IDS_OCR_INSTALL_TITLE), MB_ICONWARNING | MB_OK);
	return 0;
}

void CMultiplDlg::PostConvErro()
{

}

void CMultiplDlg::OnFileConvState(int nState)
{

	if (nState == CONV_STATE_SUCCESS) {
		m_arrResults.Add(1);
		CMultiDlgListItem* p = m_pWndList->GetItem(m_iCurFile);
		if (p) {
			p->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
			p->SetProcess(100);
		}
		
	}
	else if (nState == CONV_STATE_FAIL) {
		m_arrResults.Add(0);
		CMultiDlgListItem* p = m_pWndList->GetItem(m_iCurFile);
		if (p) {
			p->SetProcessState(LIST_ITEM_PROCESS_FAIL);
		}
	}
	else if (nState == CONV_STATE_CONVERTING) {
		CMultiDlgListItem* p = m_pWndList->GetItem(m_iCurFile);
		if (p) {
			p->SetProcessState(CONV_STATE_CONVERTING);
		}
	}
}
void CMultiplDlg::PostOneFileProgress(float fPos)
{
	if (m_iCurFile >= 0) {
		CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
		if (pItem) {
			pItem->SetProcess(fPos);
		}
		int n = m_pWndList->CountItems();
		if (n == 1) {
			PostConvProgress(fPos);
		}
		else if ((m_nBatchType == TYPE_BATCH_OCR || m_nBatchType == TYPE_BATCH_DOUBLELAYER)
			&& n > 0 && m_iCurFile >= 0) {
			
			int nProg = (int)(((float)m_iCurFile + fPos / 100.f) * 100.f / (float)n + 0.5f);
			PostConvProgress(nProg);
		}
	}
}
void CMultiplDlg::PostConvProgress(int nPos) {



	
	





	m_nCurPos = nPos;
	m_prg.SetProgress(m_nCurPos);
	if (m_nBatchType == TYPE_BATCH_OCR || m_nBatchType == TYPE_BATCH_DOUBLELAYER)
		Invalidate();   
}
void CMultiplDlg::OnNextFile()
{
	int nFiles = m_pWndList->CountItems();
	if (nFiles == 0) {
		return;
	}
	++m_iCurFile;
	if (m_iCurFile >= nFiles) {
		FinishOpeation();
		return;
	}

	CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
	CString csFile = pItem->GetFile();
	if (csFile.IsEmpty()) {
		OnNextFile();
		return;
	}
	


	
}


static BOOL _BatchCreateNeedsLogin(CMutiDlg_FileListWnd* pList)
{
	static LPCWSTR s_arrCloudExt[] = {
		L"doc", L"docx", L"ppt", L"pptx", L"xls", L"xlsx",
		L"txt", L"caj", L"cad"
	};
	const int nExts = _countof(s_arrCloudExt);
	int nItems = pList->CountItems();
	for (int i = 0; i < nItems; i++) {
		CMultiDlgListItem* pItem = pList->GetItem(i);
		if (!pItem) {
			continue;
		}
		CString csFile = pItem->GetFile();
		int nPos = csFile.ReverseFind(L'.');
		if (nPos < 0) {
			continue;
		}
		CString csExt = csFile.Mid(nPos + 1);
		for (int k = 0; k < nExts; k++) {
			if (0 == csExt.CompareNoCase(s_arrCloudExt[k])) {
				return TRUE;
			}
		}
	}
	return FALSE;
}

void CMultiplDlg::OnOK()
{
	int nFiles = m_pWndList->CountItems();
	if (!theApp.HasLicense()) {
		CWelcomeDlg dlg;
		CString csWel = CAmdEdt_LanguageMgr::LoadStringW("AmindPDF", IDS_WELCOME_TRAILVERSION);
		dlg.SetWelcomeTitle(csWel);
		
		
		
		
		CString csTryTool = m_csOp;
		if (csTryTool.IsEmpty())
			csTryTool = L"BatchCreatePDF";
		BOOL bCanTry = theApp.CanTryTool(csTryTool);
		if (!bCanTry) {
			CString csDesc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_WELCOME_TRAILDESCESC);
			dlg.SetWelcomeDesc(csDesc);
			dlg.DoModal();
			return;
		}
		










		theApp.AddAnTry(csTryTool);
	}

	
	
	
	if (m_nBatchType == TYPE_BATCH_CREAT
		&& !theApp.IsLogin()
		&& _BatchCreateNeedsLogin(m_pWndList)) {
		CLoginPromptDlg dlg(this);
		dlg.DoModal();
		if (!theApp.IsLogin()) {
			return;
		}
	}

	m_pConvThread = NULL;
	m_bExitThread = FALSE;
	CString csDestFolder;
	m_edtFolder.GetWindowText(csDestFolder);

	if (nFiles > 0) {
		
		
		if (m_nBatchType == TYPE_BATCH_OCR) {
			const int nLang = m_cmbOcrLang.GetCurSelItem();
			if (nLang <= 0) {
				AfxMessageBox(OcrStr(IDS_OCR_LANG_REQUIRED));
				return;
			}
			if (nLang >= m_arrOcrLangInstalled.GetSize() ||
			    !m_arrOcrLangInstalled[nLang]) {
				AfxMessageBox(OcrStr(IDS_OCR_LANG_MISSING));
				return;
			}
		}
		if (m_nBatchType == TYPE_BATCH_OCR || m_nBatchType == TYPE_BATCH_DOUBLELAYER)
			m_arrResults.RemoveAll();   

		if (m_nBatchType != TYPE_BATCH_OCR && m_nBatchType != TYPE_BATCH_DOUBLELAYER) {   
			m_prg.ShowWindow(SW_SHOW);
			m_prg.SetProgress(0);
		}
		m_btnOK.EnableWindow(FALSE);


		int iOp = -1;
		int nOps = sizeof(g_arrOps) / sizeof(_OP_ITEM);
		for (int i = 0; i < nOps; i++) {
			if (0 == m_csOp.Compare(g_arrOps[i].m_csOP)) {
				iOp = g_arrOps[i].m_iOpID;
				break;
			}
		}
		if (m_nBatchType == TYPE_BATCH_DOUBLELAYER) {
			m_csDlRange.Empty();   
			if (m_bFinished) {
				EndDialog(IDOK);
			}
			else {
				m_nCurPos = 0;
				m_pConvThread = ::AfxBeginThread(_DoubleLayerThreadProc, this);
				Invalidate();   
			}
		}
		else if ((iOp >=0 && iOp<=5)||(iOp == 11 || iOp == 12)) {
			if (m_bFinished) {
				
				
				if (m_nBatchType == TYPE_BATCH_OCR && nFiles < 5) {
					m_arrOpenResultsAfterClose.RemoveAll();
					for (INT_PTR i = 0; i < m_arrDestFileName.GetSize(); ++i)
						m_arrOpenResultsAfterClose.Add(m_arrDestFileName[i]);
					m_bOpenResultsAfterClose = m_arrOpenResultsAfterClose.GetSize() > 0;
				}
				EndDialog(IDOK);
			}
			else {
				m_pConvThread = ::AfxBeginThread(_ConvertOnePDFToOtherThreadProc, this);
			}
		}
		else if ((iOp >= 6 && iOp <= 10) || (m_nBatchType == TYPE_BATCH_CREAT)) {
			if (m_bFinished) {
				EndDialog(IDOK);
				if (m_bCreateIntoOne || nFiles == 1) {
					if (nFiles == 1) {
						m_csTarget = m_arrCreateDest[0];
					}
					m_bNeedOpenFile = TRUE;

					
				}
				
			}
			else {
				m_pConvThread = ::AfxBeginThread(_ConvertCreatePDFThreadProc, this);
			}
		}
		else if(iOp >=13 && iOp<=24)
		{
			if (m_bFinished) {
				EndDialog(IDOK);
			}
			else {
				m_pConvThread = ::AfxBeginThread(_PageDesignThreadProc, this);
			}
		}
		else if(iOp==25){
			if (m_bFinished) {
				m_bNeedOpenFile = TRUE;
				EndDialog(IDOK);

				
				
			}
			else {
				m_pConvThread = ::AfxBeginThread(_CombineThreadProc, this);
			}
		}
		else if (iOp == 26) {
			if (m_bFinished) {
				EndDialog(IDOK);
				if (m_chckSameFolder.GetCheck() == BST_UNCHECKED) {
				
				
				
				
				}
			}
			else {
				m_pConvThread = ::AfxBeginThread(_SplitThreadProc, this);
			}
		}
		else if (iOp == 27) {
			if (m_bFinished) {
				EndDialog(IDOK);
			}
			else {
				m_pConvThread = ::AfxBeginThread(_CompressThreadProc, this);
			}
		}
		
	}
	else {

	}
}

BOOL CMultiplDlg::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	
	return CDialogEx::PreTranslateMessage(pMsg);
}





static void _WaitThreadPumpingMessages(CWinThread* pThread, DWORD dwTimeoutMs = 10000)
{
	if (!pThread || !pThread->m_hThread) {
		return;
	}
	MSG msg;
	const DWORD dwStart = ::GetTickCount();
	while (::WaitForSingleObject(pThread->m_hThread, 50) == WAIT_TIMEOUT) {
		if (::GetTickCount() - dwStart > dwTimeoutMs) {
			break;
		}
		while (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) {
				::PostQuitMessage((int)msg.wParam);
				continue;
			}
			::TranslateMessage(&msg);
			::DispatchMessage(&msg);
		}
	}
}

void CMultiplDlg::OnCancel()
{
	if (m_bCancelling) {
		return;
	}
	if (m_bOcrLangInstalling) {
		
		
		m_bOcrLangInstallCanceled = TRUE;
		return;
	}
	m_bCancelling = TRUE;
	m_bExitThread = TRUE;
	if (m_pConvProg) {
		m_pConvProg->m_bCancel = TRUE;
	}

	if (m_pConvThread) {
	
	
		if (m_nBatchType != TYPE_BATCH_COMPRESS){
			_WaitThreadPumpingMessages(m_pConvThread);
		}

		TerminateThread(m_pConvThread->m_hThread, 0);
		m_pConvThread = NULL;
	}
	if (m_pEnumFolderThread) {
		_WaitThreadPumpingMessages(m_pEnumFolderThread);
		TerminateThread(m_pEnumFolderThread->m_hThread, 0);
		m_pEnumFolderThread = NULL;
	}
	if (m_pConvProg) {
		delete m_pConvProg;
		m_pConvProg = NULL;
	}
	m_bCancelling = FALSE;
	CDialogEx::OnCancel();
}

void CMultiplDlg::InvalidateItem(int iItem)
{
	if (iItem >= 0) {
		CMultiDlgListItem* p = m_pWndList->GetItem(iItem);
		if (p) {
			CRect rc = p->GetRect();
			rc.InflateRect(2, 2);
			InvalidateRect(rc);
		}
	}
}
void CMultiplDlg::DoCombine()
{

	CString csState = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_PROCESSING);
	m_btnOK.SetWindowText(csState);
	m_btnOK.EnableWindow(FALSE);

	CString csNewFile;
	IPDF_Combinner* pCombinner = PDSDK_NewPDFCombinner();
	int nFiles = m_pWndList->CountItems();
	for (int i = 0; i < nFiles; i++) {
		m_iCurFile = i;
		InvalidateItem(i-1);

		CMultiDlgListItem* pItem = m_pWndList->GetItem(i);
		pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
		PostOneFileProgress(0);
		CString csFile = pItem->GetFile();
		
		CString csTitle = L"";
		int nPos = csFile.ReverseFind(L'\\');
		int nPos2 = csFile.ReverseFind(L'.');
		if (nPos > 0 && nPos2 > 0 && nPos2 > nPos) {
			csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
		}
		if (csNewFile.IsEmpty()) {
			csNewFile = csTitle;
		}
		

		CStringA csPwd;
		CString csV;
		m_mapPwd.Lookup(csFile, csV);
		if (!csV.IsEmpty()) {
			csPwd = _UnicodeToUtf8(csV);
		}
		if (0 == pCombinner->StartCombin(csFile, csTitle, csPwd.GetLength() > 0 ? (LPCSTR)csPwd : NULL)) {
			OnFileConvState(CONV_STATE_SUCCESS);

			pItem->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
			PostOneFileProgress(100);
		}
		
		
		
		PostConvProgress(((100.f / (float)nFiles)*(i + 1))*0.8f);
		
	}
	pCombinner->EndCombin(1);
	IPDF_Document* pDestDoc = pCombinner->GetDestDoc();
	if (pDestDoc) {
		CString csDest;
		GetDlgItemText(IDC_EDIT_FOLDER, csDest);
		if (!csDest.IsEmpty()) {
			csDest += L"\\";
			csDest += csNewFile;
			csDest += L"_Combin.pdf";
			m_csTarget = csDest;
		}
		IPDF_Creator* pCreator = PDSDK_NewCreator();
		if (pCreator) {
			DWORD flag = PDF_CREATE_OBJECTSTREAM;
			pCreator->Init(pDestDoc, flag);
			pCreator->Create(csDest, NULL, NULL);
			pCreator->Release();
		}
		PostConvProgress(100);
	}
	pCombinner->Release();
	FinishOpeation();
}
void CMultiplDlg::DoSplit()
{
	int nMax = GetDlgItemInt(IDC_EDIT_MAX);
	if (0 == m_nSplitType || 2 == m_nSplitType) {
		CString cs;
		m_edtMax.GetWindowText(cs);
		if (cs.IsEmpty() || nMax <= 0) {
			CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTDLG_MAXPAGE_PROMPT);
			
			CString csTitle;
			CAmdEdt_PromptDlg dlg(csTitle, cs, NULL);
			dlg.DoModal();
			return;
		}
	}

	CString csState = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_PROCESSING);
	m_btnOK.SetWindowText(csState);
	m_btnOK.EnableWindow(FALSE);

	int nFiles = m_pWndList->CountItems();
	CString csDestFolder;
	for (int i = 0; i < nFiles; i++) {
		m_iCurFile = i;
		InvalidateItem(i-1);
		
		CMultiDlgListItem* pItem = m_pWndList->GetItem(i);
		pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
		PostOneFileProgress(0);
		CString csFile = pItem->GetFile();
		CStringA csPwd;
		CString csV;
		m_mapPwd.Lookup(csFile, csV);
		if (!csV.IsEmpty()) {
			csPwd = _UnicodeToUtf8(csV);
		}
		int nPos = csFile.ReverseFind(L'\\');
		int nPos2 = csFile.ReverseFind(L'.');
		if (nPos <= 0 || nPos2 <= 0 || nPos >= nPos2) {
			continue;
		}

	
		
		CString csPath = csFile.Left(nPos);
		CString csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
		CString csTargetFolder;
		if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
			csTargetFolder = csPath;
			m_arrDestFolder.Add(csTargetFolder);
		}
		else {
			m_edtFolder.GetWindowText(csTargetFolder);
		}
		
		csTargetFolder += L"\\";
		csTargetFolder += csTitle;
		CString csFinal = csTargetFolder;
		int n = 1;
		while (::PathFileExists(csFinal)) {
			csFinal = csTargetFolder;
			CString cs;
			cs.Format(L"%d", n);
			n++;
			csFinal += cs;
			if (n > 1000) {
				OnFileConvState(CONV_STATE_FAIL);
				break;
			}
		}
		csTargetFolder = csFinal;
		csDestFolder = csTargetFolder;
		::CreateDirectory(csTargetFolder, NULL);
		csTargetFolder += L"\\";
		LPCSTR szPwd = csPwd.GetLength() > 0 ? (LPCSTR)csPwd : NULL;
		

	
	

		CString csCur;
		csCur.Format(L"%d / %d", i + 1, nFiles);
		SetDlgItemText(IDC_STATIC_CURPROG, csCur);

		if (m_pConvProg) {
			delete m_pConvProg;
		}
		m_pConvProg = new CConvProg(this, 0);
		if (0 == m_nSplitType) {
			_SpitPDF_Pages(csFile, szPwd, nMax, csTargetFolder,
				TRUE, TRUE,
				L"Part", L"_", csTitle,
				TRUE, NULL, m_pConvProg);
		}
		else if (2 == m_nSplitType) {
			_SplitPDF_FileSize(csFile, szPwd, nMax, csTargetFolder,
				TRUE, TRUE,
				L"Part", L"_", csTitle,
				TRUE, NULL, m_pConvProg);
		}
		else if (1 == m_nSplitType) {
			_SplitPDF_Outline(csFile, szPwd, TRUE,
				csTargetFolder, NULL, m_pConvProg);
		}

		
		
		PostConvProgress(((100.f / (float)nFiles)*(i + 1)));
		OnFileConvState(CONV_STATE_SUCCESS);
		pItem->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
		PostOneFileProgress(100);
	}
	
	PostConvProgress(100);
	FinishOpeation();
}
void CMultiplDlg::DoOperat_SplitOne(LPCWSTR csFile)
{

}
static CMultiplDlg* g_pDlg = NULL;

static void _SetCmprsProgCallback(int nCurPos)
{
	if (g_pDlg) {
		
		g_pDlg->PostOneFileProgress(nCurPos);
	}
}

class CBatchOptSink : public optui::IOptSink
{
public:
	explicit CBatchOptSink(CMultiplDlg* pDlg) : m_pDlg(pDlg) {}
	virtual void OnProgress(int nPercent) { if (m_pDlg) m_pDlg->PostOneFileProgress((float)nPercent); }
	virtual bool IsCancelled() { return m_pDlg ? (m_pDlg->IsExitRequested() != FALSE) : true; }
private:
	CMultiplDlg* m_pDlg;
};

void CMultiplDlg::DoCompress()
{
	CString csState = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_PROCESSING);
	m_btnOK.SetWindowText(csState);
	m_btnOK.EnableWindow(FALSE);

	
	int nPreset = optui::OPT_PRESET_MAX;
	if (1 == m_nCmprsMode)
		nPreset = optui::OPT_PRESET_STD;
	else if (2 == m_nCmprsMode)
		nPreset = optui::OPT_PRESET_HIGH;

	optui::OptSettings settings;
	settings.ApplyPreset(nPreset);

	CBatchOptSink sink(this);

	PostConvProgress(0);
	int nFiles = m_pWndList->CountItems();
	for (int i = 0; i < nFiles; i++)
	{
		m_iCurFile = i;
		InvalidateItem(i - 1);

		CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
		if (NULL == pItem)
			continue;
		pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
		PostOneFileProgress(0);

		CString csSrc = pItem->GetFile();
		CString csPath;
		CString csTitle = L"Compressed.pdf";
		int nPos = csSrc.ReverseFind(L'\\');
		if (nPos > 0) {
			csPath = csSrc.Left(nPos);
			csTitle = csSrc.Mid(nPos + 1, csSrc.GetLength() - nPos - 1);
			nPos = csTitle.ReverseFind(L'.');
			if (nPos > 0) {
				csTitle.Insert(nPos, L"_Compressed");
			}
		}

		if (m_bExitThread)
			break;

		CString csDest;
		if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
			csDest = csPath + L"\\" + csTitle;
		}
		else {
			m_edtFolder.GetWindowText(csDest);
			csDest = csDest + L"\\" + csTitle;
		}
		m_arrDestFileName.Add(csDest);

		CStringA csPwd;
		CString csV;
		m_mapPwd.Lookup(csSrc, csV);
		if (!csV.IsEmpty()) {
			csPwd = _UnicodeToUtf8(csV);
		}

		int nStatus = optui::RunOptimize(csSrc, csPwd, csDest, settings, NULL, &sink);
		if (optui::OPT_RUN_OK == nStatus)
		{
			int nProg = (int)((100.f / (float)nFiles) * (i + 1));
			PostConvProgress(nProg);
			OnFileConvState(CONV_STATE_SUCCESS);
			pItem->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
			PostOneFileProgress(100);
		}
		else
		{
			
			OnFileConvState(CONV_STATE_FAIL);
			pItem->SetProcessState(LIST_ITEM_PROCESS_FAIL);
			PostOneFileProgress(0);
		}

		if (m_bExitThread)
			break;
	}

	PostConvProgress(100);
	FinishOpeation();
}
void CMultiplDlg::DoOperat_CompressOne(LPCWSTR csFile)
{

}


void CMultiplDlg::DoPDFtoOther()
{
	m_bConvErrShown = FALSE;

	int nFiles = m_pWndList->CountItems();
	if (nFiles == 0) {
		return;
	}
	CString csState = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_PROCESSING);
	m_btnOK.SetWindowText(csState);
	m_btnOK.EnableWindow(FALSE);

	for (int i = 0; i < nFiles; i++) {
		if (m_bExitThread) {
			return;
		}
		m_iCurFile = i;
		InvalidateItem(i - 1);
		
		CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
		pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
		
		PostOneFileProgress(0);
		CString csFile = pItem->GetFile();
		if (csFile.IsEmpty()) {
			continue;
		}
		int nPos = csFile.ReverseFind(L'\\');
		if (nPos > 0) {
		
		
		}
		CString csCur;
		csCur.Format(L"%d / %d", i + 1, nFiles);
		SetDlgItemText(IDC_STATIC_CURPROG, csCur);
		DoOperat_OnePDF2Other(csFile, this, i);
		
		
		
		PostConvProgress(((100.f / (float)nFiles)*(i + 1)));
		if (m_bExitThread) {
			return;
		}
	}
	if (m_bExitThread) {
		return;
	}
	
	if (m_nBatchType == TYPE_BATCH_CREAT) {
	
		int nFiles = m_arrCreateDest.GetSize();
		if (m_bCreateIntoOne) {
			CString csFolder;
			GetDlgItemText(IDC_EDIT_FOLDER, csFolder);
			if (!csFolder.IsEmpty()) {
				csFolder += L"\\";
			}
			CString csFileTitle = L"AmindPDF_Combine";
			CString csTemp = csFolder + csFileTitle + L".pdf";
			int n = 0;
			while (PathFileExists(csTemp)) {
				csTemp = csFolder;
				csTemp += L"\\";
				csTemp += csFileTitle;
				CString csN; csN.Format(L"%d", ++n);
				csTemp += csN;
				csTemp += L".pdf";

				if (n > 1024) {
					break;
				}
			}

			IPDF_Combinner* pCombinner = PDSDK_NewPDFCombinner();
			for (int i = 0; i < nFiles; i++) {
				CString csTitle = m_arrCreateTitle.GetAt(i);
				
				CString csFile = m_arrCreateDest.GetAt(i);
				pCombinner->StartCombin(csFile, csTitle, NULL);
				DeleteFile(csFile);
			}
			pCombinner->EndCombin(1);
			if (m_bExitThread) {
				return;
			}
			IPDF_Document* pDoc = pCombinner->GetDestDoc();
			if (pDoc) {
				int nPages = pDoc->GetPageCount();
				for (int i = 0; i < nPages; i++) {
					IPDF_Page* pPage = pDoc->GetPage(i);
					pPage->ParseContent();
					pPage->GenerateContent();
				}
				IPDF_Creator* pCreator = PDSDK_NewCreator();
				if (pCreator) {
					DWORD flag = PDF_CREATE_OBJECTSTREAM | PDF_CREATE_NO_ORIGINAL;
					pCreator->Init(pDoc, flag);
					pCreator->Create(csTemp, NULL, NULL);
					pCreator->Release();
					SetDlgItemText(IDC_STATIC_PATH, csTemp);
					m_csTarget = csTemp;
				}
			}
			pCombinner->Release();
		}
		else {
			

















































		}
		PostConvProgress(100);
	}

	FinishOpeation();
}
static CString _GetCreateOp(const CString& csExt) {
	if (0 == csExt.CompareNoCase(L"doc") || 0 == csExt.CompareNoCase(L"docx")) {
		return g_arrOps[6].m_csOP;
	}
	else if (0 == csExt.CompareNoCase(L"xls") || 0 == csExt.CompareNoCase(L"xlsx")) {
		return g_arrOps[8].m_csOP;
	}
	else if (0 == csExt.CompareNoCase(L"ppt") || 0 == csExt.CompareNoCase(L"pptx")) {
		return g_arrOps[7].m_csOP;
	}
	else if (0 == csExt.CompareNoCase(L"txt") ) {
		return g_arrOps[10].m_csOP;
	}
	else if (0 == csExt.CompareNoCase(L"jpg")
		|| 0 == csExt.CompareNoCase(L"jpeg")
		|| 0 == csExt.CompareNoCase(L"png")
		|| 0 == csExt.CompareNoCase(L"bmp")
		|| 0 == csExt.CompareNoCase(L"dib")
		|| 0 == csExt.CompareNoCase(L"gif")
		|| 0 == csExt.CompareNoCase(L"diff")
		) {
		return g_arrOps[9].m_csOP;
	}
	return L"";
}
void CMultiplDlg::DoOfdtoPDF(LPCWSTR csFile)
{
}
static HBITMAP _GetWinHBmp(IPDF_DIBitmap* pBmp, HDC hDC) {
	BITMAPINFOHEADER bmh;
	memset(&bmh, 0, sizeof(BITMAPINFOHEADER));
	bmh.biSize = sizeof(BITMAPINFOHEADER);
	bmh.biBitCount = pBmp->GetBpp();
	bmh.biCompression = BI_RGB;
	bmh.biHeight = -(int)pBmp->GetHeight();
	bmh.biPlanes = 1;
	bmh.biWidth = pBmp->GetWidth();

	BITMAPINFO bmi;
	bmi.bmiHeader = bmh;

	HBITMAP hBitmap = CreateDIBitmap(hDC, (BITMAPINFOHEADER*)&bmh, CBM_INIT,
		pBmp->GetPixels(), (BITMAPINFO*)&bmi, 0);
	return hBitmap;
}
void CMultiplDlg::DoPDFtoImg(LPCWSTR csFile, LPCWSTR lpszDestFolder, int nPngOrJpg)
{
	CString csState = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_PROCESSING);
	m_btnOK.SetWindowText(csState);
	m_btnOK.EnableWindow(FALSE);

	CString csPDF = csFile;
	int nPos = csPDF.ReverseFind(L'.');
	int nPos2 = csPDF.ReverseFind(L'\\');
	if (nPos2 > 0 && nPos > nPos2) {
		CString csTitle = csPDF.Mid(nPos2 + 1, nPos - nPos2 - 1);
		CString csDestFolder = lpszDestFolder;
		int nLen = csDestFolder.GetLength();
		if (csDestFolder[nLen - 1] != L'\\') {
			csDestFolder += L"\\";
		}
		csDestFolder += csTitle;
		if (!PathIsDirectory(csDestFolder)) {
			CreateDirectory(csDestFolder, 0);
		}

		csDestFolder += L"\\";

		CString csExt = L"";
		GUID guid_type = GUID_NULL;
		switch (nPngOrJpg)
		{
		case 0:
			csExt = L".png";
			
			break;
		case 1:
			csExt = L".jpg";
			
			break;
		default:
			break;
		}

		IPDF_Document* pPDDoc = PDSDK_NewDocument();
		if (pPDDoc) {
		
		
		

			CDC* pDC = GetWindowDC();
			int logx = 96.f;
			int logy = 96.f;

			int ret = pPDDoc->Open(csPDF, 0);
			if (ret == PDF_OPEN_ERROR_SUCCESS) {
				int nPages = pPDDoc->GetPageCount();
				for (int i = 0; i < nPages; i++) {
					if (m_bExitThread) {
						pPDDoc->Close();
						PDSDK_ReleaseDocument(pPDDoc);
						return;
					}
					
					IPDF_Page* pPage = pPDDoc->GetPage(i);
					if (pPage) {
						pPage->ParseContent();
						int width = pPage->GetWidth() / 72.0f * logx + 0.5f;
						int height = pPage->GetHeight() / 72.f * logy + 0.5f;

						IPDF_Matrix* pCTM = PDSDK_NewMatrix();
						pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
						IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_RGB, width, height);
						pBmp->Clear(COLOR_MAKERGB(255, 255, 255));
						IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
						pRender->Create(pPage, pCTM);
						RENDER_OPTION opt;
						opt.m_BackColor = COLOR_MAKERGB(255, 255, 255);
						opt.m_ForeColor = COLOR_MAKERGB(0, 0, 0);
						opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
						opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
						pRender->Render(pBmp, pCTM, &opt);


						pCTM->Release();
						pRender->Release();
						pPage->Release();

						if (m_bExitThread) {
							pPDDoc->Close();
							PDSDK_ReleaseDocument(pPDDoc);
							pBmp->Release();
							return;
						}

						CString cs;
						cs.Format(L"Page%d_", i + 1);
						
						CString csFile = cs + csTitle;
						csFile += csExt;
						
						HBITMAP hBmp = _GetWinHBmp(pBmp, pDC->GetSafeHdc());
						if (hBmp) {
							CString csDestFile = csDestFolder + csFile;
							
							
							CImage img;
							img.Attach(hBmp);
							img.Save(csDestFile);
							DeleteObject(hBmp);
						}
						pBmp->Release();
						int nPro = 30 + (((float)(i + 1) / (float)nPages) * 40.f + 0.5f);
						
						PostOneFileProgress(nPro);
					}

					if (m_bExitThread) {
						pPDDoc->Close();
						PDSDK_ReleaseDocument(pPDDoc);
						return;
					}
				}

				pPDDoc->Close();
			}
			PDSDK_ReleaseDocument(pPDDoc);
			ReleaseDC(pDC);
			
			PostOneFileProgress(71);
			OnFileConvState(CONV_STATE_SUCCESS);
		}
	}
	
	
	PostOneFileProgress(100);
}











static void _HandleConvertFailure(CWnd* pWnd, int nErr, const CString& csErr,
                                  BOOL* pbShown, BOOL* pbExitBatch)
{
	if (pbExitBatch != NULL) {
		if (nErr == AmdApiErrTrialExhausted
			|| nErr == AmdApiErrUnauthorized
			|| nErr == AmdApiErrServiceDown) {
			*pbExitBatch = TRUE;
		}
	}

	if (pbShown != NULL && *pbShown) {
		return;
	}
	if (pWnd == NULL) {
		return;
	}
	if (pbShown != NULL) {
		*pbShown = TRUE;
	}

	CString csText = csErr;
	if (csText.IsEmpty()) {
		csText = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_CONVERT_FAIL);
		if (csText.IsEmpty()) {
			csText = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ERR_GENERIC);
		}
	}

	if (nErr == AmdApiErrTrialExhausted) {
		
		if (pWnd->MessageBox(csText, NULL, MB_OKCANCEL | MB_ICONINFORMATION) == IDOK) {
			theApp.DoBuyNow();
		}
		return;
	}
	pWnd->MessageBox(csText);
}

class COcrLocalBatchProgress : public iAmdEdt_Progress
{
public:
	explicit COcrLocalBatchProgress(CMultiplDlg* dlg) : m_dlg(dlg), m_max(0.f) {}
	int IsCancel() override { return m_dlg->IsExitRequested() ? 1 : 0; }
	void SetRange(float, float max) override { m_max = max; }
	void SetCurPos(float pos) override
	{
		m_dlg->PostOneFileProgress(m_max > 0.f ? pos * 100.f / m_max : 0.f);
	}
private:
	CMultiplDlg* m_dlg;
	float m_max;
};

void CMultiplDlg::BuildOcrLanguageUi()
{
	
	if (CWnd* p = GetDlgItem(IDC_STATIC_MAX)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_EDIT_MAX)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_STATIC_M)) p->ShowWindow(SW_HIDE);

	
	
	
	
	if (CWnd* p = GetDlgItem(IDC_STATIC_PROG_AREA)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_STATIC_OUTPUTFORMAT)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_STATIC_OUTPUT)) p->ShowWindow(SW_HIDE);

	SetDlgItemText(IDC_STATIC_OUTPUTFORMAT, OcrStr(IDS_OCR_LABEL_TYPE));
	m_chckSameFolder.SetWindowText(OcrStr(IDS_OCR_SAME_FOLDER));

	auto MoveCtrl = [this](CWnd& wnd, int l, int t, int r, int b) {
		CRect rc(l, t, r, b);
		MapDialogRect(&rc);
		wnd.MoveWindow(&rc);
	};

	MoveCtrl(*GetDlgItem(IDC_STATIC_OUTPUTFORMAT), 280, 14, 325, 29);
	MoveCtrl(m_cmbFormat, 330, 14, 444, 29);
	MoveCtrl(*GetDlgItem(IDC_STATIC_OUTPUT), 280, 74, 325, 89);
	MoveCtrl(m_edtFolder, 330, 74, 426, 89);
	MoveCtrl(m_btnBrowse, 428, 74, 444, 89);
	MoveCtrl(m_chckSameFolder, 330, 96, 444, 108);

	CRect rcLabel(280, 52, 325, 67);
	MapDialogRect(&rcLabel);
	CRect rcCombo(330, 52, 444, 67);
	MapDialogRect(&rcCombo);

	
	m_staticOcrLang.Create(L"", WS_CHILD, rcLabel, this, 42001);
	m_areaOcrLang.Create(L"", WS_CHILD, rcCombo, this, 42003);
	m_cmbOcrLang.CreateFromArea(ID_MULTI_COMBO_OCRLANG, 42003, this, TRUE);

	
	
	CSkinMgr* pSkin = CSkinMgr::Get();
	const Color clrCard = pSkin->m_clrDlgEditBg;
	m_cmbFormat.SetParentBg(clrCard);
	m_cmbOcrLang.SetParentBg(clrCard);
	m_edtFolder.SetClrNC(clrCard.ToCOLORREF(), pSkin->m_clrDlgEditBgCold.ToCOLORREF());
	m_btnBrowse.SetColors(clrCard.ToCOLORREF(), pSkin->m_clrDlgEditBgCold.ToCOLORREF(),
	                      pSkin->m_clrDlgEditBgCold.ToCOLORREF());
	m_btnBrowse.SetBgClr(clrCard.ToCOLORREF());
	m_btnBrowse.Invalidate();
	m_chckSameFolder.SetBgClr(clrCard.ToCOLORREF());
	m_chckSameFolder.Invalidate();

	FillOcrLangCombo(CString());
	Invalidate();
}



void CMultiplDlg::BuildDoubleLayerUi()
{
	if (CWnd* p = GetDlgItem(IDC_STATIC_MAX)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_EDIT_MAX)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_STATIC_M)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_STATIC_PROG_AREA)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_STATIC_OUTPUTFORMAT)) p->ShowWindow(SW_HIDE);
	if (CWnd* p = GetDlgItem(IDC_STATIC_OUTPUT)) p->ShowWindow(SW_HIDE);
	if (m_chckSameFolder.GetSafeHwnd()) m_chckSameFolder.ShowWindow(SW_HIDE);

	auto MoveCtrl = [this](CWnd& wnd, int l, int t, int r, int b) {
		CRect rc(l, t, r, b);
		MapDialogRect(&rc);
		wnd.MoveWindow(&rc);
	};
	
	
	MoveCtrl(m_edtFolder, 330, 52, 426, 67);
	MoveCtrl(m_btnBrowse, 428, 52, 444, 67);

	CSkinMgr* pSkin = CSkinMgr::Get();
	const Color clrCard = pSkin->m_clrDlgEditBg;
	m_cmbFormat.SetParentBg(clrCard);
	m_edtFolder.SetClrNC(clrCard.ToCOLORREF(), pSkin->m_clrDlgEditBgCold.ToCOLORREF());
	m_btnBrowse.SetColors(clrCard.ToCOLORREF(), pSkin->m_clrDlgEditBgCold.ToCOLORREF(),
	                      pSkin->m_clrDlgEditBgCold.ToCOLORREF());
	m_btnBrowse.SetBgClr(clrCard.ToCOLORREF());
	m_btnBrowse.Invalidate();

	Invalidate();
}


void CMultiplDlg::DrawOcrSideCard(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkin = CSkinMgr::Get();

	CRect rcCard(272, 8, 452, m_nBatchType == TYPE_BATCH_DOUBLELAYER ? 100 : 115);
	MapDialogRect(&rcCard);
	CSkinMgr::DrawRoundRect(g, rcCard, 8, 1, pSkin->m_clrDlgBlockBorder, TRUE,
	                        pSkin->m_clrDlgEditBg);

	const bool bDL = (m_nBatchType == TYPE_BATCH_DOUBLELAYER);
	struct _SideLabel { int l, t, r, b; STRID nId; BOOL bLeft; };
	const _SideLabel labelsOcr[] = {
		{ 280, 14, 325, 29, IDS_OCR_LABEL_TYPE, FALSE },
		{ 280, 52, 325, 67, IDS_OCR_LABEL_LANG, FALSE },
		{ 280, 74, 325, 89, IDS_OCR_LABEL_OUTPUT, FALSE },
	};
	
	
	const _SideLabel labelsDl[] = {
		{ 281, 16, 325, 28, IDS_DL_MERGE_LABEL, TRUE },
		{ 280, 52, 325, 67, IDS_OCR_LABEL_OUTPUT, FALSE },
	};
	const _SideLabel* labels = bDL ? labelsDl : labelsOcr;
	const int nLabels = bDL ? (int)_countof(labelsDl) : (int)_countof(labelsOcr);
	for (int i = 0; i < nLabels; ++i) {
		CRect rc(labels[i].l, labels[i].t, labels[i].r, labels[i].b);
		MapDialogRect(&rc);
		Gdiplus::RectF rf((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
		                  (Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
		CSkinMgr::DrawText(g, OcrStr(labels[i].nId), rf, FALSE, TRUE, TRUE,
		                   pSkin->m_clrText129, pSkin->m_csFontMain,
		                   12.5f * 0.75f, Gdiplus::FontStyleRegular, !labels[i].bLeft);
	}

	if (bDL)
		return;

	
	CRect rcHint(330, 31, 444, 48);
	MapDialogRect(&rcHint);
	Gdiplus::RectF rfHint((Gdiplus::REAL)rcHint.left, (Gdiplus::REAL)rcHint.top,
	                      (Gdiplus::REAL)rcHint.Width(), (Gdiplus::REAL)rcHint.Height());
	CSkinMgr::DrawText(g, OcrStr(m_bOCREdit ? IDS_OCR_TYPE_SEARCH_HINT : IDS_OCR_TYPE_EDIT_HINT),
	                   rfHint, FALSE, TRUE, FALSE, pSkin->m_clrMultiDlgNoFileTipText,
	                   pSkin->m_csFontMain, 11.f * 0.75f, Gdiplus::FontStyleRegular);
}



void CMultiplDlg::DrawOcrStatCard(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkin = CSkinMgr::Get();

	CRect rcCard(272, 176, 452, 232);
	MapDialogRect(&rcCard);
	CSkinMgr::DrawRoundRect(g, rcCard, 8, 1, pSkin->m_clrDlgBlockBorder, TRUE,
	                        pSkin->m_clrDlgEditBg);

	const int nTotal = m_pWndList ? m_pWndList->CountItems() : 0;
	int nOk = 0, nFail = 0;
	for (INT_PTR i = 0; i < m_arrResults.GetSize(); ++i) {
		if (m_arrResults[(INT_PTR)i])
			++nOk;
		else
			++nFail;
	}

	CString csMain, csSub, csFile;
	int nBar = 0;
	if (m_bFinished) {
		if (nFail > 0)
			csMain.Format(OcrStr(IDS_OCR_BATCH_DONE), nOk, nTotal);
		else
			csMain = OcrStr(IDS_OCR_BATCH_ALL_DONE);
		if (nFail > 0)
			csSub.Format(OcrStr(IDS_OCR_BATCH_FAILED), nFail);
		nBar = 100;
		csFile.Format(OcrStr(IDS_OCR_BATCH_FILES), nTotal);
	} else if (m_pConvThread) {
		csMain.Format(OcrStr(IDS_OCR_BATCH_RUNNING), m_iCurFile + 1, nTotal);
		nBar = m_nCurPos;
		if (m_pWndList && m_iCurFile >= 0) {
			CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
			if (pItem) {
				csFile = pItem->GetFile();
				const int nSlash = csFile.ReverseFind(L'\\');
				if (nSlash >= 0)
					csFile = csFile.Mid(nSlash + 1);
			}
		}
	} else {
		csMain = OcrStr(IDS_OCR_BATCH_WAITING);
		csFile.Format(OcrStr(IDS_OCR_BATCH_FILES), nTotal);
	}

	auto DrawLineText = [&](const CString& cs, int l, int t, int r, int b, Color clr,
	                        float pt, int style, BOOL bRight) {
		CRect rc(l, t, r, b);
		MapDialogRect(&rc);
		Gdiplus::RectF rf((Gdiplus::REAL)rc.left, (Gdiplus::REAL)rc.top,
		                  (Gdiplus::REAL)rc.Width(), (Gdiplus::REAL)rc.Height());
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE, clr, pSkin->m_csFontMain,
		                   pt, style, bRight);
	};

	DrawLineText(csMain, 279, 183, 380, 198, pSkin->m_clrText36, 13.f * 0.75f,
	             Gdiplus::FontStyleBold, FALSE);
	if (!csSub.IsEmpty())
		DrawLineText(csSub, 380, 183, 445, 198, pSkin->m_clrDlgBtnOk_Red,
		             11.5f * 0.75f, Gdiplus::FontStyleRegular, TRUE);

	CRect rcBar(279, 203, 445, 206);
	MapDialogRect(&rcBar);
	CSkinMgr::DrawRoundRect(g, rcBar, 2, 1, pSkin->m_clrDlgBlockBorder, TRUE,
	                        pSkin->m_clrDlgBlockBorder);
	if (nBar > 0) {
		CRect rcFill = rcBar;
		rcFill.right = rcBar.left + rcBar.Width() * nBar / 100;
		if (rcFill.right > rcFill.left)
			CSkinMgr::DrawRoundRect(g, rcFill, 2, 1, pSkin->m_clrDlgBtnOk, TRUE,
			                        pSkin->m_clrDlgBtnOk);
	}

	DrawLineText(csFile, 279, 210, 445, 224, pSkin->m_clrText129, 11.5f * 0.75f,
	             Gdiplus::FontStyleRegular, FALSE);
}





void CMultiplDlg::FillOcrLangCombo(const CString& csSelectTag)
{
	m_bOcrFillingCombos = TRUE;

	CString csPrevTag;
	if (m_nOcrLangSel > 0 && m_nOcrLangSel < m_arrOcrLangTags.GetSize())
		csPrevTag = m_arrOcrLangTags[m_nOcrLangSel];

	
	
	m_cmbOcrLang.SetCurSel(-1);
	m_cmbOcrLang.Clear();
	m_arrOcrLangTags.RemoveAll();
	m_arrOcrLangInstalled.RemoveAll();

	m_arrOcrLangTags.Add(CString());   
	m_arrOcrLangInstalled.Add(TRUE);
	m_cmbOcrLang.AddString(OcrStr(IDS_OCR_LANG_SELECT));

	
	
	const int provider = ocr::OcrProviderPreference();
	const ocr::OcrEngineInfo probe = ocr::Probe();
	const bool bundled =
	    (provider == 2 || provider == 3 ||
	     (provider == 0 && (!probe.supported || probe.languages.empty())));

	std::vector<ocr::OcrLangOption> langs;
	if (bundled)
		ocr::ListPaddleLangOptions(langs);
	else
		ocr::ListOcrLangOptions(langs);
	for (size_t i = 0; i < langs.size(); ++i) {
		CString csName = langs[i].csName;
		if (!bundled && langs[i].bInstalled)
			csName += OcrStr(IDS_OCR_LANG_LOCAL);
		m_cmbOcrLang.AddString(csName);
		m_arrOcrLangTags.Add(langs[i].csTag);
		m_arrOcrLangInstalled.Add(bundled || langs[i].bInstalled ? TRUE : FALSE);
	}

	CString csWant = csSelectTag.IsEmpty() ? csPrevTag : csSelectTag;
	int nSel = 0;
	if (!csWant.IsEmpty()) {
		for (int i = 1; i < m_arrOcrLangTags.GetSize(); ++i) {
			if (m_arrOcrLangTags[i].CompareNoCase(csWant) == 0) {
				nSel = i;
				break;
			}
		}
	}

	m_cmbOcrLang.SetCurSel(nSel);
	m_nOcrLangSel = nSel;
	m_bOcrFillingCombos = FALSE;
}



BOOL AmdLoadLicenseToken(unsigned char* pBuf, UINT nCap, UINT& nLen);

static BOOL _IsImageFile(const CString& csFile)
{
	const int n = csFile.ReverseFind(L'.');
	if (n < 0)
		return FALSE;
	CString ext = csFile.Mid(n + 1);
	ext.MakeLower();
	return ext == L"jpg" || ext == L"jpeg" || ext == L"png" || ext == L"bmp" ||
	       ext == L"tif" || ext == L"tiff" || ext == L"gif";
}

static CString _DlTempFile(const CString& csDir)
{
	CString dir = csDir;
	if (dir.IsEmpty()) {
		wchar_t tmp[MAX_PATH] = {};
		GetTempPathW(MAX_PATH, tmp);
		dir = tmp;
	}
	if (!dir.IsEmpty() && dir[dir.GetLength() - 1] != L'\\')
		dir += L'\\';
	CString s;
	s.Format(L"%s~arkodl_%lu_%llu.pdf", (LPCWSTR)dir, GetCurrentProcessId(), GetTickCount64());
	return s;
}

static bool _MergePdfs(const CStringArray& arr, const CString& csDest)
{
	IPDF_Document* out = PDSDK_NewDocument();
	if (!out)
		return false;
	out->NewBlankDoc(595.f, 842.f, 1);
	IPDF_PageOrganizer* org = out->GetPageOrganizer();
	if (!org) {
		PDSDK_ReleaseDocument(out);
		return false;
	}
	int nAt = 1;   
	for (INT_PTR i = 0; i < arr.GetSize(); ++i) {
		IPDF_Document* src = PDSDK_NewDocument();
		if (!src)
			continue;
		if (src->Open(arr[i]) != PDF_OPEN_ERROR_SUCCESS) {
			PDSDK_ReleaseDocument(src);
			continue;
		}
		const int n = src->GetPageCount();
		if (n > 0) {
			std::vector<int> pages((size_t)n);
			for (int p = 0; p < n; ++p)
				pages[(size_t)p] = p;
			org->InsertPagesFrom(nAt, src, pages.data(), n);
			nAt += n;
		}
		src->Close();
		PDSDK_ReleaseDocument(src);
	}
	if (nAt <= 1) {
		PDSDK_ReleaseDocument(out);
		return false;
	}
	org->DeletePages(0, 1);

	IPDF_Creator* c = PDSDK_NewCreator();
	if (!c) {
		PDSDK_ReleaseDocument(out);
		return false;
	}
	c->Init(out, PDF_CREATE_OBJECTSTREAM);
	unsigned char licBuf[512];
	UINT licLen = 0;
	if (AmdLoadLicenseToken(licBuf, sizeof(licBuf), licLen))
		c->SetLicense(licBuf, licLen);
	const int ok = c->Create(csDest, NULL, NULL);
	c->Release();
	out->Close();
	PDSDK_ReleaseDocument(out);
	return ok != 0;
}

bool CMultiplDlg::RunDoubleLayerFile(const CString& csSrc, const CString& csDst, CString& csErr)
{
	
	
	
	COcrLocalBatchProgress prog(this);
	return ocr::RunDoubleLayer(csSrc, csDst, m_csDlRange, CString(), &prog, csErr);
}

void CMultiplDlg::DoDoubleLayer()
{
	if (m_cmbFormat.GetCurSelItem() == 1) {
		DoDoubleLayerMerge();
		return;
	}

	const int nFiles = m_pWndList ? m_pWndList->CountItems() : 0;
	for (int i = 0; i < nFiles; ++i) {
		if (m_bExitThread)
			return;
		m_iCurFile = i;
		InvalidateItem(i - 1);
		CMultiDlgListItem* pItem = m_pWndList->GetItem(i);
		if (!pItem)
			continue;
		pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
		PostOneFileProgress(0);
		const CString csSrc = pItem->GetFile();
		if (csSrc.IsEmpty())
			continue;
		DoDoubleLayerOne(csSrc, pItem);
		PostConvProgress((100.f / (float)nFiles) * (float)(i + 1));
		if (m_bExitThread)
			return;
	}
	FinishOpeation();
}

void CMultiplDlg::DoDoubleLayerOne(const CString& csFile, CMultiDlgListItem* pItem)
{
	CString csDir;
	m_edtFolder.GetWindowText(csDir);
	if (csDir.IsEmpty()) {
		const int nSlash = csFile.ReverseFind(L'\\');
		if (nSlash > 0)
			csDir = csFile.Left(nSlash + 1);
	}
	else if (csDir[csDir.GetLength() - 1] != L'\\') {
		csDir += L'\\';
	}

	const int nSlash = csFile.ReverseFind(L'\\');
	const int nDot = csFile.ReverseFind(L'.');
	CString csTitle;
	if (nSlash >= 0 && nDot > nSlash)
		csTitle = csFile.Mid(nSlash + 1, nDot - nSlash - 1);
	else
		csTitle = L"output";
	CString csSuffix;
	csSuffix.Format(L"_%s.pdf", (LPCWSTR)OcrStr(IDS_DL_SUFFIX));
	const CString csDest = csDir + csTitle + csSuffix;

	CString csErr;
	bool ok = false;
	if (_IsImageFile(csFile)) {
		
		csErr = L"scanned";
	}
	else {
		ok = RunDoubleLayerFile(csFile, csDest, csErr);
	}

	if (ok) {
		OnFileConvState(CONV_STATE_SUCCESS);
		pItem->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
		m_arrDestFileName.Add(csDest);
		m_arrDestFolder.Add(csDir);
	}
	else {
		OnFileConvState(CONV_STATE_FAIL);
		pItem->SetProcessState(LIST_ITEM_PROCESS_FAIL);
		if (!m_bConvErrShown) {
			m_bConvErrShown = TRUE;
			if (csErr == L"scanned")
				AfxMessageBox(OcrStr(IDS_DL_SCANNED_TIP), MB_ICONINFORMATION);
			else
				AfxMessageBox(csErr);
		}
	}
	PostOneFileProgress(100);
}

void CMultiplDlg::DoDoubleLayerMerge()
{
	CString csDir;
	m_edtFolder.GetWindowText(csDir);
	if (csDir.IsEmpty()) {
		wchar_t tmp[MAX_PATH] = {};
		GetTempPathW(MAX_PATH, tmp);
		csDir = tmp;
	}
	if (!csDir.IsEmpty() && csDir[csDir.GetLength() - 1] != L'\\') {
		csDir += L'\\';
	}

	const int nFiles = m_pWndList ? m_pWndList->CountItems() : 0;
	CStringArray arrTemps;
	for (int i = 0; i < nFiles; ++i) {
		if (m_bExitThread)
			return;
		m_iCurFile = i;
		InvalidateItem(i - 1);
		CMultiDlgListItem* pItem = m_pWndList->GetItem(i);
		if (!pItem)
			continue;
		pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
		PostOneFileProgress(0);
		const CString csSrc = pItem->GetFile();
		if (csSrc.IsEmpty())
			continue;

		const CString csTempDst = _DlTempFile(csDir);
		CString csErr;
		bool ok = false;
		if (_IsImageFile(csSrc))
			csErr = L"scanned";
		else
			ok = RunDoubleLayerFile(csSrc, csTempDst, csErr);
		if (ok) {
			pItem->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
			arrTemps.Add(csTempDst);
		}
		else {
			pItem->SetProcessState(LIST_ITEM_PROCESS_FAIL);
			DeleteFileW(csTempDst);
			if (!m_bConvErrShown) {
				m_bConvErrShown = TRUE;
				if (csErr == L"scanned")
					AfxMessageBox(OcrStr(IDS_DL_SCANNED_TIP), MB_ICONINFORMATION);
				else
					AfxMessageBox(csErr);
			}
		}
		PostOneFileProgress(100);
		PostConvProgress((100.f / (float)nFiles) * (float)(i + 1));
	}

	if (arrTemps.GetSize() > 0) {
		SYSTEMTIME st = {};
		GetLocalTime(&st);
		CString csOut;
		csOut.Format(L"%s%s_%04d%02d%02d_%02d%02d%02d.pdf", (LPCWSTR)csDir,
		             (LPCWSTR)OcrStr(IDS_DL_MERGE_NAME),
		             st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
		if (_MergePdfs(arrTemps, csOut)) {
			m_arrDestFileName.Add(csOut);
			m_arrDestFolder.Add(csDir);
		}
	}
	for (INT_PTR i = 0; i < arrTemps.GetSize(); ++i)
		DeleteFileW(arrTemps[i]);

	FinishOpeation();
}

void CMultiplDlg::DoLocalOcrOne(LPCWSTR csFile, CMultiDlgListItem* pItem)
{
	const CString csSrc(csFile);
	CString csDir;
	if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
		const int nSlash = csSrc.ReverseFind(L'\\');
		if (nSlash > 0)
			csDir = csSrc.Left(nSlash + 1);
	} else {
		GetDlgItemText(IDC_EDIT_FOLDER, csDir);
		if (!csDir.IsEmpty())
			csDir += L'\\';
	}

	const int nSlash = csSrc.ReverseFind(L'\\');
	const int nDot = csSrc.ReverseFind(L'.');
	CString csTitle;
	if (nSlash >= 0 && nDot > nSlash)
		csTitle = csSrc.Mid(nSlash + 1, nDot - nSlash - 1);
	else
		csTitle = L"output";

	CString csSuffix;
	csSuffix.Format(L"_%s.pdf", (LPCWSTR)OcrStr(IDS_OCR_SUFFIX));
	const CString csDest = csDir + csTitle + csSuffix;

	ocr::LocalOcrOptions opt;
	
	opt.bEditable = !m_bOCREdit;
	
	opt.nProvider = -1;
	if (theApp.GetLicenseMgr() != NULL)
		opt.csLoginToken = theApp.GetLicenseMgr()->GetLoginTocken();
	const int selLang = m_cmbOcrLang.GetCurSelItem();
	if (selLang > 0 && selLang < m_arrOcrLangTags.GetSize())
		opt.csLangTag = m_arrOcrLangTags[selLang];

	COcrLocalBatchProgress prog(this);
	CString csErr;
	if (ocr::RunLocalOcr(csSrc, csDest, opt, &prog, csErr)) {
		OnFileConvState(CONV_STATE_SUCCESS);   
		pItem->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
		m_arrDestFileName.Add(csDest);
	} else {
		OnFileConvState(CONV_STATE_FAIL);      
		pItem->SetProcessState(LIST_ITEM_PROCESS_FAIL);
		if (!m_bConvErrShown) {
			m_bConvErrShown = TRUE;
			AfxMessageBox(csErr);
		}
	}
	PostOneFileProgress(100);
}

void CMultiplDlg::DoOperat_OnePDF2Other(LPCWSTR csFile, void* pThis, int iFile)
{
	if (m_bExitThread) {
		return;
	}
	OnFileConvState(CONV_STATE_CONVERTING);
	CMultiDlgListItem* pItem = m_pWndList->GetItem(iFile);
	pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
	
	PostOneFileProgress(0);

	if (m_nBatchType == TYPE_BATCH_OCR) {
		DoLocalOcrOne(csFile, pItem);
		return;
	}
	
	CString csExt = L"";
	CString csSrc = csFile;
	int nPos2 = csSrc.ReverseFind(L'.');
	if (nPos2 > 0) {
		csExt = csSrc.Right(csSrc.GetLength() - nPos2 - 1);
	}
	if (0 == m_csOp.CompareNoCase(L"pdf-to-png")
		|| 0 == m_csOp.CompareNoCase(L"pdf-to-jpg")) {
		int nMod = (0 == m_csOp.CompareNoCase(L"pdf-to-png")) ? 0 : 1;
		CString csDest;
		if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
			int nPos = csSrc.ReverseFind(L'\\');
			csDest = csSrc.Left(nPos + 1);
		}
		else {
			GetDlgItemText(IDC_EDIT_FOLDER, csDest);
			if (!csDest.IsEmpty()) {
				csDest += L"\\";
			}
		}
		DoPDFtoImg(csFile, csDest, nMod);
		pItem->SetProcessState(LIST_ITEM_PROCESS_SUCCESS);
		
		PostOneFileProgress(100);
		m_arrDestFileName.Add(csDest);
		return;
	}
	if (m_nBatchType == TYPE_BATCH_CREAT) {
		m_csOp = _GetCreateOp(csExt);
		if (0 == m_csOp.CompareNoCase(L"images-to-pdf")) {
			IPDF_Combinner* pCombinner = PDSDK_NewPDFCombinner();
			CString csTitle = L"";
			int nPos = csSrc.ReverseFind(L'\\');
			int nPos2 = csSrc.ReverseFind(L'.');
			if (nPos > 0 && nPos2 > 0 && nPos2 > nPos) {
				csTitle = csSrc.Mid(nPos + 1, nPos2 - nPos - 1);
			}
			int logx = 96;
			int logy = 96;
			const char* pPassword = nullptr;
			pCombinner->SetDeviceDPI(logx, logy);
			const wchar_t* pImgPath = (LPCWSTR)csFile;
			const wchar_t* pTitle = (LPCWSTR)csTitle;

			PostOneFileProgress(10);
			
			pCombinner->StartCombin(pImgPath, pTitle, pPassword);
			pCombinner->EndCombin(1);
			PostOneFileProgress(70);
			
			CString csDest;
			if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
				
				csDest = csSrc.Left(nPos + 1);
			}
			else {
				GetDlgItemText(IDC_EDIT_FOLDER, csDest);
				if (!csDest.IsEmpty()) {
					csDest += L"\\";
				}
			}

			CString csT = csTitle;
			csT += L".pdf";
			csDest += csT;

			m_arrDestFileName.Add(csDest);

			IPDF_Document* pDestDoc = pCombinner->TakeDestDoc();
			IPDF_Creator* pCreator = PDSDK_NewCreator();
			pCreator->Init(pDestDoc, 0);
			pCreator->Create(csDest, NULL, NULL);
			pCreator->Release();
			pCombinner->Release();
			PostOneFileProgress(100);

			m_arrCreateDest.Add(csDest);
			m_arrCreateTitle.Add(csTitle);
			return;
			
		}
	}

	
	IConvertService* pConvert = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Convert() : NULL;
	if (pConvert == NULL) {
		pItem->SetProcessState(LIST_ITEM_PROCESS_FAIL);
		OnFileConvState(CONV_STATE_FAIL);
		return;
	}
	CString csTool = pConvert->ResolveToolId(m_csOp, csFile);
	if (csTool.IsEmpty()) {
		
		
		pItem->SetProcessState(LIST_ITEM_PROCESS_FAIL);
		OnFileConvState(CONV_STATE_FAIL);
		return;
	}

	if (m_pConvProg) {
		delete m_pConvProg;
	}
	m_pConvProg = new CConvProg(this, 0);
	m_pConvProg->m_fScale = 0.3f;

	CString csErr;
	int nErr = AmdApiOk;
	CString csJobId;
	if (!pConvert->Submit(csFile, csTool, NULL, csJobId, csErr, &nErr, m_pConvProg)) {
		if (m_bExitThread) {
			return;
		}
		_HandleConvertFailure(this, nErr, csErr, &m_bConvErrShown, &m_bExitThread);
		OnFileConvState(CONV_STATE_FAIL);
		return;
	}
	if (m_bExitThread) {
		return;
	}

	
	
	if (m_pConvProg) {
		delete m_pConvProg;
	}
	m_pConvProg = new CConvProg(this, 30);
	m_pConvProg->m_fScale = 0.4f;
	
	
	int nQueryFails = 0;
	CString csSrvFileName;
	while (1) {
		if (m_bExitThread) {
			return;
		}

		AmdConvertState state;
		CString csQueryErr;
		int nQueryErr = AmdApiOk;
		if (!pConvert->Query(csJobId, state, csQueryErr, &nQueryErr)) {
			
			
			if (++nQueryFails >= 10) {
				_HandleConvertFailure(this, nQueryErr, csQueryErr, &m_bConvErrShown, &m_bExitThread);
				OnFileConvState(CONV_STATE_FAIL);
				return;
			}
			Sleep(1000);
			continue;
		}
		nQueryFails = 0;

		if (state.csStatus == L"completed") {
			csSrvFileName = state.csFileName;
			break;
		}
		if (state.csStatus == L"failed") {
			m_csConvMessage = state.csError;
			_HandleConvertFailure(this, AmdApiErrServer, state.csError, &m_bConvErrShown, &m_bExitThread);
			OnFileConvState(CONV_STATE_FAIL);
			return;
		}
		if (state.csStatus == L"cancelled") {
			OnFileConvState(CONV_STATE_FAIL);
			return;
		}
		if (m_pConvProg != NULL && state.nProgress > 0) {
			m_pConvProg->SetCurPos((float)state.nProgress);
		}
		Sleep(1000);
	}

	if (csSrvFileName.IsEmpty()) {
		
		OnFileConvState(CONV_STATE_FAIL);
		return;
	}

	PostOneFileProgress(70);
	if (DownloadConvFile(csJobId, csSrvFileName)) {
		PostOneFileProgress(100);
		OnFileConvState(CONV_STATE_SUCCESS);
	}
	else {
		OnFileConvState(CONV_STATE_FAIL);
	}
}













BOOL CMultiplDlg::DownloadConvFile(LPCTSTR pszJobId, LPCTSTR pszSrvFileName)
{
	if (m_bExitThread) {
		return FALSE;
	}
	if (m_csDestExt.IsEmpty()) {
		return FALSE;
	}

	CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
	if (pItem == NULL) {
		return FALSE;
	}
	CString csFile = pItem->GetFile();

	CString csDest;
	if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
		int nPos = csFile.ReverseFind(L'\\');
		csDest = csFile.Left(nPos + 1);
		m_arrDestFolder.Add(csDest);
	}
	else {
		GetDlgItemText(IDC_EDIT_FOLDER, csDest);
		if (!csDest.IsEmpty()) {
			csDest += L"\\";
		}
	}

	int nPos = csFile.ReverseFind(L'\\');
	if (nPos <= 0) {
		return FALSE;
	}
	int nPos2 = csFile.ReverseFind(L'.');
	if (nPos2 <= nPos) {
		return FALSE;
	}

	CString csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
	CString csT = csTitle;
	csTitle += m_csDestExt;
	csDest += csTitle;
	m_arrCreateDest.Add(csDest);
	m_arrDestFileName.Add(csDest);

	if (m_nBatchType == TYPE_BATCH_CREAT) {
		TCHAR pPath[MAX_PATH];
		memset(pPath, 0, sizeof(pPath));
		GetTempPath(MAX_PATH, pPath);
		CString csTempPath = pPath;
		CString csTemp = csTempPath;
		csTemp += csTitle;
		int n = 0;
		while (PathFileExists(csTemp)) {
			csTemp = csTempPath;
			csTemp += csT;
			CString csN; csN.Format(L"%d", ++n);
			csTemp += csN;
			csTemp += m_csDestExt;
			if (n > 1024) {
				return FALSE;
			}
		}
		csDest = csTemp;
		m_arrCreateSrc.Add(csDest);
		m_arrCreateTitle.Add(csT);
	}

	if (m_pConvProg) {
		delete m_pConvProg;
	}
	m_pConvProg = new CConvProg(this, 70);
	m_pConvProg->m_fScale = 0.3f;

	IConvertService* pConvert = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Convert() : NULL;
	if (pConvert == NULL) { return FALSE; }
	CString csErr;
	int nErr = AmdApiOk;
	if (!pConvert->Download(pszJobId, pszSrvFileName, csDest, m_pConvProg, &csErr, &nErr)) {
		if (!m_bExitThread) {
			_HandleConvertFailure(this, nErr, csErr, &m_bConvErrShown, &m_bExitThread);
		}
		return FALSE;
	}
	return TRUE;
}

void CMultiplDlg::DownloadFile()
{
	if (m_bExitThread) {
		return;
	}
	if (m_csDestExt.IsEmpty()) {
		return;
	}
	
	CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
	CString csFile = pItem->GetFile();
	CString csDest;
	if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
		int nPos = csFile.ReverseFind(L'\\');
		csDest = csFile.Left(nPos + 1);
		m_arrDestFolder.Add(csDest);
	}
	else {
		GetDlgItemText(IDC_EDIT_FOLDER, csDest);
		if (!csDest.IsEmpty()) {
			csDest += L"\\";
		}
	}
	
	int nPos = csFile.ReverseFind(L'\\');
	if (nPos > 0) {
		int nPos2 = csFile.ReverseFind(L'.');
		if (nPos2 > nPos) {
			CString csTitle = csFile.Mid(nPos + 1, nPos2 - nPos - 1);
			CString csT = csTitle;
			csTitle += m_csDestExt;
			csDest += csTitle;
			m_arrCreateDest.Add(csDest);
			m_arrDestFileName.Add(csDest);

			CString csFinalDest = csDest;
			if (m_nBatchType == TYPE_BATCH_CREAT) {
				TCHAR pPath[MAX_PATH];
				memset(pPath, 0, sizeof(pPath));
				GetTempPath(MAX_PATH, pPath);
				CString csTempPath = pPath;
				CString csTemp = csTempPath;
				csTemp += csTitle;
				int n = 0;
				while(PathFileExists(csTemp)) {
					csTemp = csTempPath;
					csTemp += csT;
					CString csN; csN.Format(L"%d", ++n);
					csTemp += csN;
					csTemp += m_csDestExt;
					if (n > 1024) {
						return;
					}
				}
				csDest = csTemp;
				m_arrCreateSrc.Add(csDest);
				m_arrCreateTitle.Add(csT);
			}
			CString csSrv = _Utf8ToUnicode(m_csDownloadUrl);
			CString csQueryHeader;

			if (m_pConvProg) {
				delete m_pConvProg;
			}
			m_pConvProg = new CConvProg(this, 70); 
			m_pConvProg->m_fScale = 0.3f;
			if (!_DownloadFile(csSrv, csDest, csQueryHeader, m_pConvProg)) {
			
			
			
				PostConvErro();
				OnFileConvState(2);
				return;
			}
			else {
				
				
				OnFileConvState(0);
			
			
			
			}
		}
	}

}
void CMultiplDlg::DoCreatePDF()
{
	m_csDestExt = L".pdf";
	m_arrCreateDest.RemoveAll();
	m_arrCreateSrc.RemoveAll();
	m_arrCreateTitle.RemoveAll();
	m_arrDestFileName.RemoveAll();
	DoPDFtoOther();

}

void CMultiplDlg::DoPageDesign()
{
	if (!m_pDesigner) {
		return;
	}
	
	int nFiles = m_pWndList->CountItems();
	if (nFiles == 0) {
		return;
	}
	if (m_csOp.IsEmpty()) {
		return;
	}
	CString csState = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_PROCESSING);
	m_btnOK.SetWindowText(csState);
	m_btnOK.EnableWindow(FALSE);

	for (int i = 0; i < nFiles; i++) {
		m_iCurFile = i;
		InvalidateItem(i - 1);
		
		CMultiDlgListItem* pItem = m_pWndList->GetItem(m_iCurFile);
		pItem->SetProcessState(LIST_ITEM_PROCESS_PROCESSING);
		PostOneFileProgress(0);
		CString csFile = pItem->GetFile();
		if (csFile.IsEmpty()) {
			continue;
		}
		int nPos = csFile.ReverseFind(L'\\');
		if (nPos > 0) {
		
		
		}
		CString csCur;
		csCur.Format(L"%d / %d", i + 1, nFiles);
		SetDlgItemText(IDC_STATIC_CURPROG, csCur);

		
		DoPageDesign_OnePDF(csFile);
		pItem->SetStates(LIST_ITEM_PROCESS_SUCCESS);

	}

	FinishOpeation();
}
void CMultiplDlg::DoPageDesign_OnePDF(LPCWSTR csFile)
{
	OnFileConvState(CONV_STATE_CONVERTING);
	
	CAmindPDFDoc* pFindDoc = NULL;
	POSITION pos = theApp.GetFirstDocTemplatePosition();
	while (pos != NULL) {
		CDocTemplate *p = theApp.GetNextDocTemplate(pos);
		POSITION posdoc = p->GetFirstDocPosition();
		while (posdoc != NULL) {
			CAmindPDFDoc* pDoc = (CAmindPDFDoc*)p->GetNextDoc(posdoc);
			if (pDoc != NULL) {
				CString csPath = pDoc->GetPathName();
				if (0 == csPath.CompareNoCase(csFile)) {
					pFindDoc = pDoc;
					break;
				}
			}
		}
	}
	BOOL bNewOpen = FALSE;
	IPDF_Document* pNewDoc = NULL;
	if (pFindDoc) {
		if (pFindDoc->GetPDDoc() == m_pDesigner->GetDocument()) {
			pNewDoc = pFindDoc->GetPDDoc();
		}
		else {
			pFindDoc = NULL;
		}
	}
	
	if (!pNewDoc) {
		pNewDoc = PDSDK_NewDocument();
		int nRet = pNewDoc->Open(csFile, 0);
		int nTimes = 0;
		CString csTitle = csFile;
		CString csFile2 = csFile;
		int nPos = csFile2.ReverseFind(L'\\');
		if (nPos > 0) {
			csTitle = csFile2.Right(csFile2.GetLength() - nPos - 1);
		}
		CString csPwd;
		while (PDF_OPEN_ERROR_PASSWORD == nRet)
		{
			CPDFPT_DlgPassword dlg;
			dlg.Init(csFile, csTitle, L"", L"");
			if (IDOK == dlg.DoModal()) {
				csPwd = dlg.m_csPassword;
			}
			else {
				pNewDoc->Close();
				PDSDK_ReleaseDocument(pNewDoc);
				pNewDoc = NULL;
				return;
			}
			CStringA csTemp = _UnicodeToUtf8(csPwd);
			pNewDoc->InputPassword(csTemp);
			nRet = pNewDoc->Open(csFile, 0);
			if (nRet == PDF_OPEN_ERROR_SUCCESS) {
				break;
			}
			
			if (++nTimes >= 3)
			{
				break;
			}
		}
		if (nRet != PDF_OPEN_ERROR_SUCCESS || pNewDoc->GetPageCount() == 0)
		{
			pNewDoc->Close();
			PDSDK_ReleaseDocument(pNewDoc);


			CAmdEdt_OpenPDFErroDlg dlg;
			dlg.DoModal();
			return;

		}
	}
	if (NULL == pNewDoc) {
		OnFileConvState(CONV_STATE_FAIL);
		return;
	}
	
	int nPages = pNewDoc->GetPageCount();
	m_pDesigner->ResetDoc(pNewDoc);
	m_pDesigner->SetPreviewMode(FALSE);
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


	int nArtType = -1;
	if (m_nBatchType == TYPE_BATCH_BG) {
		nArtType = PAGEART_ELEMENT_TYPE_BACKGROUND;
	}
	else if (m_nBatchType == TYPE_BATCH_WM) {
		nArtType = PAGEART_ELEMENT_TYPE_WATERMARK;
	}
	else if (m_nBatchType == TYPE_BATCH_HF) {
		nArtType = PAGEART_ELEMENT_TYPE_HEADERANDFOOTER;
	}
	else if (m_nBatchType == TYPE_BATCH_BATES) {
		nArtType = PAGEART_ELEMENT_TYPE_BATES;
	}
	if (nArtType == -1) {
		OnFileConvState(CONV_STATE_FAIL);
		return;
	}
	
	CUIntArray arr;
	for (int i = iStart; i <= iEnd; i = i + step) {
		arr.Add(i);
		IPDF_Page* pPage = pNewDoc->GetPage(i);
		if (pPage) {
			if (!pPage->IsParsed()) {
				pPage->ParseContent();
			}
			if (m_nPageDesignMode == 1) {
				m_pDesigner->DoRemove(pPage, nArtType);
			}
			if (m_nPageDesignMode == 1 || m_nPageDesignMode == 0) {
				m_pDesigner->DoInsert(pPage, i, nArtType);
			}
			if (2 == m_nPageDesignMode) {
				m_pDesigner->DoRemove(pPage, nArtType);
			}
			pPage->GenerateContent();
		}
		
		int nCurPos = (((float)(i + 1) / (float)nPages) * 100.f) / 2.f + 0.5f;
		PostOneFileProgress(nCurPos);
	}
	
	CString csPath = csFile;
	CString csDest;
	if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
		int nPos = csPath.ReverseFind(L'\\');
		csDest = csPath.Left(nPos + 1);
		m_arrDestFolder.Add(csDest);
	}
	else {
		GetDlgItemText(IDC_EDIT_FOLDER, csDest);
		if (!csDest.IsEmpty()) {
			csDest += L"\\";
		}
	}

	int nPos = csPath.ReverseFind(L'\\');
	if (nPos > 0) {
		CString csTitle = csPath.Right(csPath.GetLength() - nPos - 1);
		csDest += csTitle;
	}
	IPDF_Creator* pCreator = PDSDK_NewCreator();
	if (pCreator) {
		DWORD flag = PDF_CREATE_OBJECTSTREAM;

		pCreator->Init(pNewDoc, flag);
		pCreator->Create(csDest, NULL, NULL);
		pCreator->Release();
	}

	OnFileConvState(CONV_STATE_SUCCESS);
	
	if (bNewOpen) {
		pNewDoc->Close();
		PDSDK_ReleaseDocument(pNewDoc);
	}
	if (pFindDoc) {
	
	
	
	}
}
void CMultiplDlg::DoOperat_AddBg(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_UpdateBg(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_RemoveBg(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_AddWm(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_UpdateWm(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_RemoveWm(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_AddHf(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_UpdateHf(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_RemoveHf(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_AddBates(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_UpdateBates(LPCWSTR csFile, void* pThis){}
void CMultiplDlg::DoOperat_RemoveBates(LPCWSTR csFile, void* pThis){}


void CConvProg::SetCurPos(float pos)
{
	if (m_pDlg) {
		m_pDlg->PostOneFileProgress(m_nStart + pos * m_fScale);
	}
	
}
LRESULT CMultiplDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	
	
	
	if (message == WM_AMD_THEME_CHANGED) {
		CSkinMgr* pSkin = CSkinMgr::Get();
		if (m_hBg) {
			::DeleteObject(m_hBg);
			m_hBg = NULL;
		}
		const BOOL bCard = (m_nBatchType == TYPE_BATCH_OCR
			|| m_nBatchType == TYPE_BATCH_DOUBLELAYER);
		const Color clrCard = pSkin->m_clrDlgEditBg;
		const Color clrSurround = bCard ? clrCard : pSkin->m_clrDlgBg;
		const COLORREF clrSurroundRef = clrSurround.ToCOLORREF();
		const COLORREF clrCold = pSkin->m_clrDlgEditBgCold.ToCOLORREF();

		if (m_chckSameFolder.GetSafeHwnd()) {
			m_chckSameFolder.SetBgClr(clrSurround);
			m_chckSameFolder.LoadColorsFromSkinMgr();
			m_chckSameFolder.Invalidate();
		}
		CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
		m_edtFolder.SetClrNC(clrSurroundRef, clrCold);
		m_edtMax.SetClrNC(clrSurroundRef, clrCold);
		
		
		m_btnBrowse.SetBgClr(clrSurroundRef);
		if (bCard) {
			m_btnBrowse.SetColors(clrSurroundRef, clrCold, clrCold);
		}
		else {
			m_btnBrowse.SetColors(pSkin->m_clrDlgBtnN.ToCOLORREF(),
				pSkin->m_clrDlgBtnHov.ToCOLORREF(),
				pSkin->m_clrDlgBtnSel.ToCOLORREF());
		}
		m_btnBrowse.Invalidate();
		if (m_cmbFormat.GetSafeHwnd()) {
			m_cmbFormat.SetParentBg(clrSurround);
			m_cmbFormat.LoadColorsFromSkinMgr();
		}
		if (m_cmbOcrLang.GetSafeHwnd()) {
			m_cmbOcrLang.SetParentBg(clrSurround);
			m_cmbOcrLang.LoadColorsFromSkinMgr();
		}
		
		
		if (m_pWndList) {
			m_pWndList->RefreshTheme();
		}
		RedrawWindow(NULL, NULL,
			RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
		return 0;
	}

	if (message == 0x125) {
		OnNcPaint();
	}

	if (message == 0x00AE ||
		message == 0x00AF)
	{
		OnNcPaint();
		return 0;
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}
HBRUSH CMultiplDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
		if (uID == IDC_STATIC_OUTPUTFORMAT) {
		
		
		}
		else if (uID == IDC_STATIC_OUTPUT) {
		
		
		}
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrDlgEditText.ToCOLORREF());
		return pSkinMgr->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}
void CMultiplDlg::DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	CRect rcR, rcUp;
	edt.GetWindowRect(&rcR);
	btn.GetWindowRect(&rcUp);
	ScreenToClient(&rcR);
	ScreenToClient(&rcUp);
	rcR.InflateRect(2, 2);
	rcUp.InflateRect(2, 2);
	Color clrBg = edt.IsWindowEnabled() ? pSkinMgr->m_clrDlgEditBg : pSkinMgr->m_clrDlgEditBgCold;
	CSkinMgr::DrawRoundRect(g, rcR, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, clrBg);
	clrBg = btn.IsWindowEnabled() ? pSkinMgr->m_clrDlgEditBg : pSkinMgr->m_clrDlgEditBgCold;
	CSkinMgr::DrawRoundRect(g, rcUp, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, clrBg);
	
}
void CMultiplDlg::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CLR_DLG_BG);
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());



	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	
	if (m_nBatchType == TYPE_BATCH_OCR || m_nBatchType == TYPE_BATCH_DOUBLELAYER) {
		DrawOcrSideCard(g);
		DrawOcrStatCard(g);
	}
	{
		if (m_nBatchType == TYPE_BATCH_SPLIT && m_nSplitType != 1) {
			UINT uStcs[2] = { IDC_STATIC_MAX, IDC_STATIC_M };
			int n = sizeof(uStcs) / sizeof(UINT);
			for (int i = 0; i < n; i++) {
				if (m_nSplitType == 0 && uStcs[i] == IDC_STATIC_M) {
					continue;
				}
				CRect rc;
				GetDlgItem(uStcs[i])->GetWindowRect(&rc);
				ScreenToClient(&rc);
				CString cs;
				GetDlgItemText(uStcs[i], cs);
				CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
				RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
				CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
					pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
			}
		}
		
		
		if (m_nBatchType != TYPE_BATCH_OCR && m_nBatchType != TYPE_BATCH_DOUBLELAYER) {
			UINT uStcs2[2] = { IDC_STATIC_OUTPUTFORMAT, IDC_STATIC_OUTPUT };
			int n = sizeof(uStcs2) / sizeof(UINT);
			for (int i = 0; i < n; i++) {
				CRect rc;
				GetDlgItem(uStcs2[i])->GetWindowRect(&rc);
				ScreenToClient(&rc);
				CString cs;
				GetDlgItemText(uStcs2[i], cs);
				CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
				RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
				CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
					pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
			}
		}
	}
	{
		
		CRect rcAdd;
		m_btnAddFile.GetWindowRect(&rcAdd);
		ScreenToClient(&rcAdd);
		CRect rcR;
		GetDlgItem(IDC_STATIC_OUTPUTFORMAT)->GetWindowRect(&rcR);
		ScreenToClient(&rcR);
		int m = rcAdd.right + (rcR.left - rcAdd.right) / 2;
		CRect rcL = rcClient;
		rcL.right = m;
		CSkinMgr::FilleRect(g, rcL, pSkinMgr->m_clrMultiDlgBlockBg);

		
		int nSpace = 2;
		{
			Color clrBorder = (m_iHoveringBtn == 0) ? pSkinMgr->m_clrMultiDlgAddBtnBorderHov
				: pSkinMgr->m_clrMultiDlgAddBtnBorder;

			Color clrBg = (m_iHoveringBtn == 0) ? pSkinMgr->m_clrMultiDlgAddBtnBgHov
				: pSkinMgr->m_clrMultiDlgAddBtnBg;
			CRect rcBtn = m_rcAddFileBtn;
			rcBtn.right += nSpace;
			CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1, clrBorder, TRUE, clrBg);
			
			rcBtn.left = m_rcAddFileBtn.right;
			CSkinMgr::FilleRect(g, rcBtn, pSkinMgr->m_clrDlgBg, 1);
			CSkinMgr::DrawLine(g, clrBorder, 1, rcBtn.left, rcBtn.top, rcBtn.left, rcBtn.bottom);

			CString csTitle;
			m_btnAddFile.GetWindowText(csTitle);
			int wT = 0; int hT = 0; int w = 0; 
			CSkinMgr::MeasureText(g, csTitle, pSkinMgr->m_csFontMain,
				14 * 0.75f, FontStyleRegular, wT, hT);
			w = wT;

			int nIconTextSpace = 4;
			IPDF_DIBitmap* pBmp = m_lsIcons[ICON_MULTIDLG_ADDFILE];
			if (pBmp) {
				w += nIconTextSpace;
				w += pBmp->GetWidth();
			}
			int left = m_rcAddFileBtn.left + (m_rcAddFileBtn.Width() - w) / 2;
			int top = m_rcAddFileBtn.top;
			if (pBmp) {
				top = m_rcAddFileBtn.top + (m_rcAddFileBtn.Height() - pBmp->GetHeight()) / 2;
				pWinDC->SetDIBits(pBmp, left, top);
				left += pBmp->GetWidth();
				left += nIconTextSpace;
			}
			
			RectF rf; rf.X = left; rf.Width = wT; rf.Y = m_rcAddFileBtn.top; rf.Height = m_rcAddFileBtn.Height();
			CSkinMgr::DrawText(g, csTitle, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrText91,
				pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular);
		}
		{
			Color clrBorder = (m_iHoveringBtn == 1) ? pSkinMgr->m_clrMultiDlgAddBtnBorderHov
				: pSkinMgr->m_clrMultiDlgAddBtnBorder;

			Color clrBg = (m_iHoveringBtn == 1) ? pSkinMgr->m_clrMultiDlgAddBtnBgHov
				: pSkinMgr->m_clrMultiDlgAddBtnBg;

			CRect rcBtn = m_rcAddFileDropBtn;
			rcBtn.left -= nSpace-1;
			CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1, clrBorder, TRUE, clrBg);
			
			rcBtn.right = m_rcAddFileDropBtn.left;
			CSkinMgr::FilleRect(g, rcBtn, pSkinMgr->m_clrDlgBg, 1);
			CSkinMgr::DrawLine(g, clrBorder, 1, rcBtn.right, rcBtn.top, rcBtn.right, rcBtn.bottom);

			IPDF_DIBitmap* pBmp = pSkinMgr->GetDropArrowBmp();
			if (pBmp) {
				int left = m_rcAddFileDropBtn.left + (m_rcAddFileDropBtn.Width() - pBmp->GetWidth()) / 2;
				int top = m_rcAddFileDropBtn.top + (m_rcAddFileDropBtn.Height() - pBmp->GetHeight()) / 2;
				pWinDC->SetDIBits(pBmp, left, top);
			}
			
		}

	}
	
	CRect rcList;
	m_pWndList->GetWindowRect(&rcList);
	ScreenToClient(&rcList);
	{
		
		
		CRect rcBound = rcList;
		rcBound.InflateRect(4, 4);
		CSkinMgr::DrawRoundRect(g, rcBound, 8, 1, pSkinMgr->m_clrMultiDlgListBorder,
			TRUE, pSkinMgr->m_clrMultiDlgListBg);
			
	}

	
	

	DrawEditBound(&memDC, m_edtFolder, m_btnBrowse);
	if (m_nBatchType == TYPE_BATCH_SPLIT && m_edtMax.IsWindowVisible()) {
		CRect rc;
		m_edtMax.GetWindowRect(&rc);
		ScreenToClient(&rc);
		rc.InflateRect(2, 2);
		Color clrBg = pSkinMgr->m_clrDlgEditBg;
		CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBorder, TRUE, clrBg);
	}
	
	if (m_bFinished) {
		CRect rc;
		m_btnCancel.GetWindowRect(&rc);
		ScreenToClient(&rc);
		

		int w = 0; int h = 0; 
		CSkinMgr::MeasureText(g, m_csOpenOutput, pSkinMgr->m_csFontMain,
			12 * 0.75f, FontStyleRegular, w, h);
		int left = rc.right - w;
		int top = rc.top +(rc.Height() -  h) / 2;
		Color clr = pSkinMgr->m_clrMultiDlgItemProgText;
		CSkinMgr::DrawText(g, m_csOpenOutput, left, top, 
			clr, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
		int y = top + h + 1;
		if (m_bInOpenOutputBtn) {
			CSkinMgr::DrawLine(g, clr, 1, left, y, left+w, y);
		}

		m_rcOpenOutputBtn.left = left;
		m_rcOpenOutputBtn.right = left + w;
		m_rcOpenOutputBtn.top = top;
		m_rcOpenOutputBtn.bottom = y;
	}
	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CMultiplDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);

	m_ptLBtnDown = point;
	CDialogEx::OnLButtonDown(nFlags, point);
}
void CMultiplDlg::AddFolder()
{
	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", 128);
	CString csFolder = L"";

	CFolderPickerDialog dlg;
	dlg.m_ofn.lpstrTitle = csTitle;

	if (dlg.DoModal() == IDOK) {
		csFolder = dlg.GetPathName();
		if (!csFolder.IsEmpty()) {
			
			_FindInFolder(csFolder, m_pWndList,
				_GetAddFolderFilter(m_csOp, m_csSrcType, m_nBatchType));
			
			
			m_pWndList->SortItemsByName();
			
			
			
			
			if (m_pWndList->CountItems() > 0) {
				m_pWndList->ShowWindow(SW_SHOW);
				m_pWndList->Invalidate();
				m_btnOK.EnableWindow(TRUE);
			}
			if (m_nBatchType == TYPE_BATCH_OCR)
				Invalidate();   
		}
	}
}
void CMultiplDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}
	if (m_rcOpenOutputBtn.PtInRect(point) 
		&& m_rcOpenOutputBtn.PtInRect(m_ptLBtnDown)) {
		OnBnClickedOpenFolder();
		return;
	}

	if (m_rcAddFileBtn.PtInRect(point) && m_rcAddFileBtn.PtInRect(m_ptLBtnDown)) {
		OnBnClickedAddFiles();
	}
	else if (m_rcAddFileDropBtn.PtInRect(point) && m_rcAddFileDropBtn.PtInRect(m_ptLBtnDown)) {
		
		CPoint pt(m_rcAddFileDropBtn.left + m_rcAddFileDropBtn.Width() / 2, m_rcAddFileDropBtn.bottom + 1);;
		ClientToScreen(&pt);

		CAmdEdt_Menu m(this, IDR_ADDFILEBTN_MENU);
	
	
		m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
		m.UseIcon(FALSE);
		m.EnableMenuItem(ID_ADDFILES_ADDCURRENT, !m_csOpenedFile.IsEmpty() ? MF_ENABLED : MF_GRAYED);

		UINT uCmd = m.TrackPopupMenu(TPM_CENTERALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
			pt.x, pt.y, this);
		if (uCmd > 0) {
			switch (uCmd)
			{
			case ID_ADDFILES_ADDFILE:
				OnBnClickedAddFiles();
				break;
			case ID_ADDFILES_ADDFOLDER:
				AddFolder();
				break;
			case ID_ADDFILES_ADDCURRENT:
				m_pWndList->AddFile(m_csOpenedFile);
				break;
			default:
				break;
			}
		}
	}
}
void CMultiplDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	int iHov = m_iHoveringBtn;
	if (m_rcAddFileBtn.PtInRect(point)) {
		m_iHoveringBtn = 0;
	}
	else if (m_rcAddFileDropBtn.PtInRect(point)) {
		m_iHoveringBtn = 1;
	}
	else {
		m_iHoveringBtn = -1;
	}
	if (iHov != m_iHoveringBtn) {
		CRect rcInv;
		rcInv.UnionRect(m_rcAddFileBtn, m_rcAddFileDropBtn);
		rcInv.InflateRect(2, 2);
		InvalidateRect(rcInv);
	}

	BOOL bIn = m_bInOpenOutputBtn;
	if (!m_bInOpenOutputBtn) {
		if (m_rcOpenOutputBtn.PtInRect(point)) {
			m_bInOpenOutputBtn = TRUE;
		}
	}
	else {
		if (!m_rcOpenOutputBtn.PtInRect(point)) {
			m_bInOpenOutputBtn = FALSE;
		}
	}
	if (bIn != m_bInOpenOutputBtn) {
		CRect rc = m_rcOpenOutputBtn;
		rc.InflateRect(2, 2);
		InvalidateRect(rc);
	}

	CDialogEx::OnMouseMove(nFlags, point);
}

void CMultiplDlg::OnNcPaint()
{
	
	CWindowDC dc(this);

	CDC MemDC;

	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	
	rcClient.OffsetRect(m_nFrameWidth, m_nTitleHeight);
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);


	MemDC.CreateCompatibleDC(&dc);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrDlgTitleBarBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);




	
	{
		CString csTitle = m_csTitle;
		CFont* pOldFont = MemDC.SelectObject(&m_fontTitleBar);
		MemDC.SetTextColor(RGB(0, 0, 0));
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);
		MemDC.DrawText(csTitle, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
		MemDC.SelectObject(pOldFont);
	}
	
	{
		CBrush* pOldBr = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
		CPen* pOldPen = MemDC.SelectObject(&pen);
		MemDC.RoundRect(&rcWindow, CPoint(6, 6));
		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
	}
	
	{
		int nMargin = 20;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top - 5, rcWindow.right - nMargin, rcWindow.top + nBtnSize - 5);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(6, 6);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
	}
	










	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CMultiplDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CMultiplDlg::OnNcHitTest(CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		return HTCLOSE;
	}

	return CDialogEx::OnNcHitTest(point);
}



BOOL CMultiplDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CMultiplDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CMultiplDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;



	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT || nHitTest == HTCAPTION) {
		m_bNcLBtnDown = TRUE;
		CDialogEx::OnNcLButtonDown(nHitTest, point);
		return;
	}
	
}

void CMultiplDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		m_bNcLBtnDown = FALSE;
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
	}
	m_bNcLBtnDown = FALSE;
	CDialogEx::OnNcLButtonUp(nHitTest, point);


}
void CMultiplDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CMultiplDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CMultiplDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
{
	if (!m_bNCTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_NONCLIENT | TME_HOVER | TME_LEAVE;
		tme.dwHoverTime = 1;
		m_bNCTracking = _TrackMouseEvent(&tme);
	}

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT ||
		nHitTest == HTCAPTION) {
		CDialogEx::OnNcMouseMove(nHitTest, point);

	}

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	point.x -= rcWindow.left;
	point.y -= rcWindow.top;
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			OnNcPaint();
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			OnNcPaint();
		}
	}


	if (m_bNcLBtnDown)
		OnNcPaint();
}

void CMultiplDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CMultiplDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CMultiplDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CMultiplDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	
	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CMultiplDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}
static BOOL	_BrowseGetFolder(LPCTSTR szTitle,
	CString&	szFolderPath,
	CWnd*			pParent			)
{
	BOOL bRetVal = FALSE;
	LPITEMIDLIST rootLoation = NULL;
	HRESULT res = ::SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &rootLoation);
	if (S_OK != res
		|| NULL == rootLoation)
	{
		return bRetVal;
	}
	BROWSEINFO bi = { 0 };
	if (NULL != pParent)
	{
		bi.hwndOwner = pParent->GetSafeHwnd();
	}
	else
	{
		ASSERT(FALSE);
		bi.hwndOwner = NULL;
	}
	bi.pidlRoot = rootLoation;
	bi.lpszTitle = szTitle;
	bi.ulFlags = BIF_DONTGOBELOWDOMAIN | BIF_RETURNONLYFSDIRS;
	LPITEMIDLIST targetLocation = ::SHBrowseForFolder(&bi);
	if (NULL != targetLocation)
	{
		CString szPath;
		SHGetPathFromIDList(targetLocation, szPath.GetBuffer(MAX_PATH));
		szPath.ReleaseBuffer();
		::CoTaskMemFree(targetLocation);
		szFolderPath = szPath;
		bRetVal = TRUE;
	}
	::CoTaskMemFree(rootLoation);	
	return bRetVal;
}

void CMultiplDlg::OnBnClickedBrowse()
{
	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", 128);
	CString csFolder = L"";

	







	CFolderPickerDialog dlg;
	dlg.m_ofn.lpstrTitle = csTitle;

	if (dlg.DoModal() == IDOK) {
		csFolder = dlg.GetPathName();
		SetDlgItemText(IDC_EDIT_FOLDER, csFolder);

	}
}

void CMultiplDlg::OnBnClickedOpenFolder()
{
	
	if (m_chckSameFolder.GetCheck() == BST_CHECKED) {
		if (m_arrDestFileName.GetSize() > 0) {
			int nFiles = m_arrDestFolder.GetSize();
			for (int i = 0; i < nFiles; i++) {
				CString csFile = m_arrDestFileName.GetAt(i);
				CString strCmd;
				strCmd.Format(_T("explorer.exe /select,\"%s\""), csFile);
				ShellExecute(0, L"open", strCmd, NULL, 0, SW_SHOW);

			}
		}
		else {
			int nFiles = m_arrDestFolder.GetSize();
			for (int i = 0; i < nFiles; i++) {
					CString csFolder = m_arrDestFolder.GetAt(i);
					ShellExecute(0, L"open", L"Explorer.exe", csFolder, 0, SW_SHOW);
			}
		}
		
	}
	else {
		CString csPath;
		m_edtFolder.GetWindowText(csPath);
		if (!csPath.IsEmpty()) {
			ShellExecute(0, L"open", L"Explorer.exe", csPath, 0, SW_SHOW);
		}
	}
	
	EndDialog(IDOK);
}
static CString _GetPDFPassword(const CString& csFile) {
	IPDF_Document* pPDDoc = PDSDK_NewDocument();

	int nRet = pPDDoc->Open(csFile, 0);
	int nTimes = 0;
	CString csTitle = csFile;
	int nPos = csFile.ReverseFind(L'\\');
	if (nPos > 0) {
		csTitle = csFile.Right(csFile.GetLength() - nPos - 1);
	}
	CString csPwd;
	while (PDF_OPEN_ERROR_PASSWORD == nRet)
	{
		CPDFPT_DlgPassword dlg;
		dlg.Init(csFile, csTitle, L"", L"");
		if (IDOK == dlg.DoModal()) {
			csPwd = dlg.m_csPassword;
		}
		else {
			pPDDoc->Close();
			PDSDK_ReleaseDocument(pPDDoc);
			pPDDoc = NULL;
			return L"";
		}
		CStringA csTemp = _UnicodeToUtf8(csPwd);
		pPDDoc->InputPassword(csTemp);
		nRet = pPDDoc->Open(csFile, 0);
		if (nRet == PDF_OPEN_ERROR_SUCCESS) {
			pPDDoc->Close();
			PDSDK_ReleaseDocument(pPDDoc);
			return csPwd;
		}
		
		if (++nTimes >= 3)
		{
			pPDDoc->Close();
			PDSDK_ReleaseDocument(pPDDoc);
			return L"";
		}
	}
	return L"";
}
void CMultiplDlg::OnBnClickedAddFiles()
{
	if (!m_pWndList) {
		return;
	}
	BOOL bPDFOnly = TRUE;
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PDF_FILTER);
	if (m_nBatchType == TYPE_BATCH_CREAT) {
		csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_CREATPDF_FILTER);
	}
	else if (m_nBatchType == TYPE_BATCH_DOUBLELAYER) {
		csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_DL_FILE_FILTER);
		bPDFOnly = FALSE;
	}
	CFileDialog dlgFile(TRUE, NULL, NULL,
		OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST
		| OFN_OVERWRITEPROMPT | OFN_ALLOWMULTISELECT, csFilter);
	const int c_cMaxFiles = 200;
	const int c_cbBuffSize = sizeof(TCHAR) * ((c_cMaxFiles * (MAX_PATH + 1)) + 1);
	TCHAR* pFileName = new TCHAR[c_cbBuffSize];
	ZeroMemory(pFileName, c_cbBuffSize);
	dlgFile.m_ofn.lpstrFile = pFileName;
	dlgFile.m_ofn.nMaxFile = c_cbBuffSize;

	if (IDOK == dlgFile.DoModal()) {
		CString strPath = dlgFile.GetPathName();
		POSITION pos = dlgFile.GetStartPosition();
		while (pos) {
			CString strFile = dlgFile.GetNextPathName(pos);
			if (!strFile.IsEmpty()) {
				int nPos = strFile.ReverseFind(L'.');
				if (nPos == strFile.GetLength() - 1) {
					if (bPDFOnly) {
						strFile += L"pdf";
					}
				}
				else {
					CString csExt = strFile.Right(strFile.GetLength() - nPos - 1);
					if (0 == csExt.Compare(L"pdf")) {
						CString csPwd = _GetPDFPassword(strFile);
						if (!csPwd.IsEmpty()) {
							m_mapPwd.SetAt(strFile, csPwd);
						}
					}
				}
				m_pWndList->AddFile(strFile);
			}

		}
		if (m_pWndList->CountItems() > 0) {
			m_pWndList->ShowWindow(SW_SHOW);
			m_btnOK.EnableWindow(TRUE);
		}
		if (m_nBatchType == TYPE_BATCH_OCR || m_nBatchType == TYPE_BATCH_DOUBLELAYER)
			Invalidate();   
	}
	delete[] dlgFile.m_ofn.lpstrFile;
}
void CMultiplDlg::OnBnClickedCheckSamePath()
{
	BOOL bCheck = m_chckSameFolder.GetCheck() == BST_CHECKED;
	m_edtFolder.EnableWindow(!bCheck);

	m_btnBrowse.EnableWindow(!bCheck);
}

void CMultiplDlg::FinishOpeation()
{
	CString csState = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_MULTI_DLG_DONE);
	m_btnOK.SetWindowText(csState);
	m_btnOK.EnableWindow(TRUE);
	m_bFinished = TRUE;

	m_btnCancel.ShowWindow(SW_HIDE);
	if (m_nBatchType == TYPE_BATCH_OCR || m_nBatchType == TYPE_BATCH_DOUBLELAYER)
		Invalidate();   
	
	if (!m_rcOpenOutputBtn.IsRectEmpty()) {
		CRect rc = m_rcOpenOutputBtn;
		rc.InflateRect(4, 4);
		InvalidateRect(rc);
	}
}

LRESULT CMultiplDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialog::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE
		|| message == WM_PAINT
		|| message == WM_NCPAINT
		|| message == WM_NCACTIVATE
		|| message == WM_NOTIFY) {
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}