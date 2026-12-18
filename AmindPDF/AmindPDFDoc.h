




#pragma once
#include "internalSDK/iAmdEdt_Document.h"
class IPDF_Document;
class CAmdEdt_DocUndoImpl;

#define ENCRYPTE_TYPE_NONE		0
#define ENCRYPTE_TYPE_ADD		1
#define ENCRYPTE_TYPE_UPDATEAES	2
#define ENCRYPTE_TYPE_REMOVE	3



struct ENCRYPT_INFO {
	int m_nType;
	BOOL m_bDocOpenPwd;
	BOOL m_bPermPwd;

	int m_nCipher;
	int m_nKeyLen;
	CString m_csUserPwd;
	CString m_csOwnerPwd;
	unsigned int m_nPerm;
	BOOL m_bEncryptMetaData;

	ENCRYPT_INFO() {
		m_nType = ENCRYPTE_TYPE_NONE;
		m_bDocOpenPwd = FALSE;
		m_bPermPwd = FALSE;
		m_bEncryptMetaData = FALSE;
		m_nCipher = ENCRYPT_CIPHER_NONE;
		m_nKeyLen = 0;
	}
};

class CAmindPDFDoc : public CDocument, public iAmdEdt_Document
{
protected: 
	CAmindPDFDoc() noexcept;
	DECLARE_DYNCREATE(CAmindPDFDoc)


public:
BOOL    EmailPDFFile();
	CString GetPassword() { return m_csPwd; }
	CString GetDefaultFileName();
	BOOL	OnOpenMemPDFDoc(IPDF_Document* pPDFDoc, LPCWSTR lpTitle, int nFlags = 0);
	int		GetOpenMemFlags() { return m_nOpenFlags; }
	void	SetOpenMemFlags(int nFlags) { m_nOpenFlags = nFlags; }
	void SetPDFSource(IPDF_Document* pPDFDoc, LPCWSTR lpTitle);
	BOOL IsMemDoc() { return m_bMemDoc; }

public:

public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif 


public:
	virtual ~CAmindPDFDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	void Convert2Imgs(int nType);

protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	
	void SetSearchContent(const CString& value);
#endif 
public:
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	
	virtual void OnCloseDocument();

	
public:
	virtual IPDF_Document* GetPDDoc();
	virtual void SetPDDoc(IPDF_Document* pPDDoc);
	virtual int GetPageCount();
	virtual iAmdEdt_PageView* GetPageView(int iPage);
	virtual iAmdEdt_PageView* FindPageView(void* page_handler);
	virtual iAmdEdt_PageView* GetCurPageView(int* pIndex = NULL);
	

	virtual BOOL IsChanged();
	virtual void SetChanged(BOOL bModified);
	BOOL HasSignatures() const { return m_bHasSignatures; }
	void SetSignatureGuard(BOOL bHas) { m_bHasSignatures = bHas; }
	BOOL IsSignatureNoticeShown() const { return m_bSignatureNoticeShown; }
	void SetSignatureNoticeShown(BOOL bShown) { m_bSignatureNoticeShown = bShown; }
	
	
	BOOL IsNeedReOpenAfterSave() const { return m_bNeedReOpenAfterSave; }
	void SetNeedReOpenAfterSave(BOOL b) { m_bNeedReOpenAfterSave = b; }
	virtual void SetModifyModule(int nModuleFlag);
	virtual int GetModifyModuleFlag();
	virtual void AddModifyPage(PDF_PageHandler page_handler);
	virtual const wchar_t* GetPath();

	
	virtual BOOL MovePages(int nMoveTo, const CUIntArray& arrMovePages);

	virtual BOOL InsertPages(int nInsertAt, const IPDF_Document* pSrcDoc,
		const CUIntArray& arrSrcPages, BOOL bReplaceFormName = TRUE,
	BOOL bAllDoc = FALSE, const CString& csTitle = L"");

	virtual BOOL ExtractPages(const CUIntArray& arrExtraPages, IPDF_Document* pDestDoc);

	virtual BOOL DeletePages(int iStart, int nCount);

	virtual BOOL ReplacePages(int iStart, const IPDF_Document* pSrcDoc, const CUIntArray& arrSrcPages);

	virtual BOOL SwapTwoPage(int iPage1, int iPage2);

	virtual BOOL RotatePage(int iPage, int nRotate);

	virtual BOOL ResizePage(int iPage, const PDSDK_FloatRect *pMediaBox, const PDSDK_FloatRect *pCropBox);


	virtual int Save();
	virtual int SaveAs();

	virtual void SetFocusAnnot(IPDF_Annot* pAnnot) { m_pFocusAnnot = pAnnot; }
	virtual IPDF_Annot* GetFocusAnnot() {
		return m_pFocusAnnot;
	}

	virtual void SetCaptureObj(iAmdEdt_HandlerParam* pCapturedObj);
	virtual iAmdEdt_HandlerParam* GetCurCaptureObj();
	virtual BOOL IsAnnotSelected(IPDF_Annot* pAnnot);
	virtual void AddSelection(iAmdEdt_HandlerParam* pSelectedObj);
	virtual int GetSelectionCount();
	virtual void ClearSelection();
	virtual void RemoveSelection(iAmdEdt_HandlerParam* pSelectedObj);
	virtual iAmdEdt_HandlerParam* GetSelection(int i);

	
	virtual void Selection_OnMoving(iAmdEdt_PageView* pPageView, int nMovingType, const CPoint& ptOrigin, const CPoint& ptOld, const CPoint& ptNew, BOOL bFirst);
	virtual void Selection_OnMoved(iAmdEdt_PageView* pPageView, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	virtual void Selection_CancelMoving(iAmdEdt_PageView* pPageView, int nMovingType, const CPoint& ptOrigin, const CPoint& ptNew);
	virtual BOOL Selection_OnKeyDown(iAmdEdt_PageView* pPageView, UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL Selection_OnKeyUp(iAmdEdt_PageView* pPageView, UINT nChar, UINT nRepCnt, UINT nFlags);

	
	virtual BOOL IsPageObjSelected(IPDF_PageObject* pPageObj);
	virtual void SetSelectionXML_MD5(const CStringA& csMD5);
	virtual CStringA GetSelectionXML_MD5();
	
	virtual iAmdEdt_Undo* GetUndo();
	virtual void UpdateUndoData();

	virtual void GetPerms(BOOL& bModify, BOOL& bInsertDelRotate, BOOL& bCommentSign,
		BOOL& bFillFormSign, BOOL& bCopyText, BOOL& bContentAccess, BOOL& bAnyExceptExtractPages);
	virtual BOOL IsOwner() { return m_bOwner; }
	virtual BOOL GetPermissionPwd();

	virtual int GetStoreFontCount();
	virtual IPDF_Font* GetStoreFont(int iFont);
	virtual void StoreFont(IPDF_Font* pFont);
	
	ENCRYPT_INFO* GetEncryptInfo() { return &m_EncryptInfo; }
	
protected:
	void ReOpenSavedMemDoc(const CString& csPDF);
protected:
	IPDF_Document* m_pPDDoc;
BOOL m_bOwner;
	CString m_csPwd;
	ENCRYPT_INFO m_EncryptInfo;
	IPDF_Annot* m_pFocusAnnot;
	iAmdEdt_HandlerParam* m_pCurCaptureObj;
BOOL m_bModified;
	BOOL m_bHasSignatures;
	BOOL m_bSignatureNoticeShown;
	BOOL m_bNeedReOpenAfterSave;
	BOOL m_bSignedEditAllowed;
	BOOL m_bInSignedEditWarning;
	int m_nModifyModules;
	CTypedPtrArray<CPtrArray, iAmdEdt_HandlerParam*> m_arrSelObjs;
	CTypedPtrArray < CPtrArray, PDF_PageHandler> m_arrModifiedPages;
BOOL m_bMemDoc;
	CString m_csMemDocSavedPath;
	int m_nOpenFlags;

	CStringA m_csSelXML_MD5;
	CAmdEdt_DocUndoImpl* m_pUndo;

	
	CTypedPtrArray<CPtrArray, IPDF_Font*> m_arrStoreFont;
};
