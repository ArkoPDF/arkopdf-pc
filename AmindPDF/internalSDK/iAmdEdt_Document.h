#pragma once

class iAmdEdt_Document;
class iAmdEdt_PageView;
class iAmdEdt_HandlerParam;

class IPDF_Document;
class PDSDK_FloatRect;

#define MODIFY_MODULE_NONE			0 
#define MODIFY_MODULE_ANNOT			0x01 
#define MODIFY_MODULE_CONTENTEDIT	0x02 
#define MODIFY_MODULE_PAGES			0x04 
#define MODIFY_MODULE_CATALOG		0x08 
#define MODIFY_MODULE_PROTECTION	0x10 
#define MODIFY_MODULE_FORMDESIGN	0x20 

class iAmdEdt_UndoItem
{
public:
	virtual void Release() = 0;
	virtual CString	GetDescr() = 0;
	virtual void Undo() = 0;
	virtual void Redo() = 0;
	virtual void UpdateUndoData() {}
	
};

class iAmdEdt_Undo
{
public:

	virtual void AddItem(iAmdEdt_UndoItem* undoItem) = 0;
	virtual void Reset() = 0;

	virtual iAmdEdt_UndoItem*	BeginGroup(const CString& desc, BOOL groupSingle = TRUE) = 0;
	virtual void EndGroup() = 0;
	virtual BOOL CanUndo() = 0;
	virtual BOOL CanRedo() = 0;
	virtual void Undo() = 0;
	virtual void Redo() = 0;
	virtual void Enable(BOOL enabled) = 0;
	virtual BOOL IsEnabled() = 0;
	virtual void RemoveFromTail() = 0;
	
	virtual void RemoveLast() = 0;
	
	virtual int  GetCount() = 0;
	virtual void TruncateTo(int count) = 0;
};

class iAmdEdt_Document
{
public:
	virtual IPDF_Document* GetPDDoc() = 0;
	virtual void SetPDDoc(IPDF_Document* pdfDoc) = 0;
	virtual int GetPageCount() = 0;
	virtual iAmdEdt_PageView* GetPageView(int page) = 0;
	virtual iAmdEdt_PageView* FindPageView(void* pageHandler) = 0;
	virtual iAmdEdt_PageView* GetCurPageView(int* index = NULL) = 0;
	
	virtual BOOL IsChanged() = 0;
	virtual void SetChanged(BOOL modified) = 0;
	virtual void SetModifyModule(int moduleFlag) = 0;
	virtual int GetModifyModuleFlag() = 0;
	virtual void AddModifyPage(PDF_PageHandler pageHandler) = 0;
	
	virtual const wchar_t* GetPath() = 0;
	
	
	virtual BOOL MovePages(int moveTo, const CUIntArray& movePages) = 0;

	virtual BOOL InsertPages(int insertAt, const IPDF_Document* srcDoc,
		const CUIntArray& srcPages, BOOL replaceFormName = TRUE,
	BOOL allDoc = FALSE, const CString& title = L"") = 0;

	virtual BOOL ExtractPages(const CUIntArray& extraPages, IPDF_Document* destDoc) = 0;

	virtual BOOL DeletePages(int start, int count) = 0;

	virtual BOOL ReplacePages(int start, const IPDF_Document* srcDoc, const CUIntArray& srcPages) = 0;

	virtual BOOL SwapTwoPage(int page1, int page2) = 0;

	virtual BOOL RotatePage(int page, int rotation) = 0;

	virtual BOOL ResizePage(int page, const PDSDK_FloatRect *mediaBox, const PDSDK_FloatRect *cropBox) = 0;
	
	
	virtual int Save() = 0;
	virtual int SaveAs() = 0;

	virtual void SetFocusAnnot(IPDF_Annot* annot) = 0;
	virtual IPDF_Annot* GetFocusAnnot() = 0;

	virtual iAmdEdt_HandlerParam* GetCurCaptureObj() = 0;
	virtual void SetCaptureObj(iAmdEdt_HandlerParam* capturedObj) = 0;

	virtual BOOL IsAnnotSelected(IPDF_Annot* annot) = 0;

	virtual void AddSelection(iAmdEdt_HandlerParam* selectedObj) = 0;
	virtual int GetSelectionCount() = 0;
	virtual void ClearSelection() = 0;
	virtual void RemoveSelection(iAmdEdt_HandlerParam* selectedObj) = 0;
	virtual iAmdEdt_HandlerParam* GetSelection(int index) = 0;

	
	virtual void Selection_OnMoving(iAmdEdt_PageView* pageView, int movingType, const CPoint& originPoint, const CPoint& oldPoint, const CPoint& newPoint, BOOL first) = 0;
	virtual void Selection_OnMoved(iAmdEdt_PageView* pageView, int movingType, const CPoint& originPoint, const CPoint& newPoint) = 0;
	
	virtual void Selection_CancelMoving(iAmdEdt_PageView* pageView, int movingType, const CPoint& originPoint, const CPoint& newPoint) = 0;
	virtual BOOL Selection_OnKeyDown(iAmdEdt_PageView* pageView, UINT keyChar, UINT repCnt, UINT flags) { return FALSE; }
	virtual BOOL Selection_OnKeyUp(iAmdEdt_PageView* pageView, UINT keyChar, UINT repCnt, UINT flags) { return FALSE; }
	

	virtual void SetSelectionXML_MD5(const CStringA& md5) = 0;
	virtual CStringA GetSelectionXML_MD5() = 0;
	
	virtual BOOL IsPageObjSelected(IPDF_PageObject* pageObj) = 0;

	
	virtual iAmdEdt_Undo* GetUndo() = 0;
	virtual void UpdateUndoData() = 0;

	virtual void GetPerms(BOOL& modify, BOOL& insertDelRotate, BOOL& commentSign,
		BOOL& fillFormSign, BOOL& copyText, BOOL& contentAccess, BOOL& anyExceptExtractPages) = 0;
	virtual BOOL IsOwner() = 0;
	virtual BOOL GetPermissionPwd() = 0;

	
	virtual int GetStoreFontCount() = 0;
	virtual IPDF_Font* GetStoreFont(int fontIndex) = 0;
	virtual void StoreFont(IPDF_Font* font) = 0;
};