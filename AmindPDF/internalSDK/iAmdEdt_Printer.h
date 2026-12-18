#pragma once



class iAmdEdt_PrintProvider
{

public:
	~iAmdEdt_PrintProvider() {}
	static const DEVMODE                 * GetDefaultPrinterDevMode();
	static void                            SetDefaultPrinterDevMode(HANDLE hDevNames, HANDLE hDevMode);

	static void								GetFormatSymbolString(LPWSTR str, BOOL bInput);
	static BOOL								IsPrintUseGraphics();
	static int								ShowMessageBox(LPCTSTR lpszPrompt, UINT nType, CString strCaption = L"");
	static BOOL								InstallSkinTheme(CWnd* pWnd);
	static int								GetDocUnit();
	static CString					LoadUnitString(int nUnitType);
	static BOOL							IsUseCommentSummaryfpi(void);
public:
	virtual IPDF_Document* GetPDDoc() { return NULL; }
	virtual CString                  GetDefaultPrinterName() { return L""; }

	virtual HWND						GetCurrentPageViewHwnd() { return NULL; }
	virtual int                             GetCurrentPageIndex() { return 0; }
	virtual PDSDK_FloatRect                       GetPageVisibleRect(int pageIndex) { return PDSDK_FloatRect(); }
	virtual BOOL                            IsSnapShot() { return FALSE; }
	virtual CString                  GetFilePath() { return L""; }
	virtual int                             GetDispMode() { return 0; }
	virtual int								GetViewRotate() { return 0; }
	virtual BOOL							GetSnapShotInfo(PDSDK_FloatRect& rect, int& pageIndex) { return FALSE; }
	virtual int						GetICommentsAnnotCount(int pageIndex) { return -1; }
	virtual void							ReleaseAnnotPopupImage() {}

	virtual void							OnBeforeDocumentPrint() {}
	virtual void							OnAfterDocumentPrint() {}


	virtual int						GetDocumentType() { return 0; }
	virtual BOOL							HasPDFView() { return FALSE; }
	virtual BOOL							LoadPageAnnot(IPDF_Document* doc, int pageIndex);
	virtual void							CollectAPStreamRefCount(IPDF_Document* doc);
	virtual	void							ClearAPStreamRefCount(IPDF_Document* doc);
	virtual CString							GetLabel(int page) { return L""; }
	virtual int								GetPageIndexByLabel(CString pageLabel) { return 0; }
	virtual BOOL							IsUseLogicalLabel() { return FALSE; }
	virtual HWND							GetPrintParentHwnd() { return NULL; }
	virtual BOOL							HasPrintPermission() { return FALSE; }
	virtual int								GetFormFieldType(IPDF_Document* doc, int pageIndex, IPDF_Annot* annot) { return -1; }
	virtual int								GetShowChildDlg() { return 0; }
};