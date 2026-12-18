#pragma once

#include "internalSDK/iAmdEdt_Printer.h"
#include "PDSDK/include/ipdf_base.h"

class CAmdEdt_PDFView;
class IPDF_Document;
class IPDF_Annot;
class CAmdEdt_PrintProvider : public iAmdEdt_PrintProvider
{
public:
	CAmdEdt_PrintProvider(CAmdEdt_PDFView* pView);
	virtual ~CAmdEdt_PrintProvider();

public:
	virtual IPDF_Document* GetPDDoc();
	virtual CString                 GetDefaultPrinterName();
	virtual HWND					GetCurrentPageViewHwnd();
	virtual int                     GetCurrentPageIndex();
	virtual PDSDK_FloatRect         GetPageVisibleRect(int page_index);
	virtual BOOL                    IsSnapShot();
	virtual CString                 GetFilePath();
	virtual int                     GetDispMode();
	virtual int						GetViewRotate();
	virtual BOOL					GetSnapShotInfo(PDSDK_FloatRect& rcRect, int& nPageIndex);
	virtual int						GetICommentsAnnotCount(int nPageIndex);
	virtual void							ReleaseAnnotPopupImage();

	virtual void							OnBeforeDocumentPrint();
	virtual void							OnAfterDocumentPrint();
	

	virtual int						GetDocumentType();
	virtual BOOL							HasPDFView();
	virtual BOOL							LoadPageAnnot(IPDF_Document* pDoc, int nPageIndex);
	virtual void							CollectAPStreamRefCount(IPDF_Document* pDoc);
	virtual	void							ClearAPStreamRefCount(IPDF_Document* pDoc);
	virtual CString							GetLabel(int nPage);
	virtual int								GetPageIndexByLabel(CString csPageLabel);
	virtual BOOL							IsUseLogicalLabel();
	virtual HWND							GetPrintParentHwnd();
	virtual BOOL							HasPrintPermission();
	virtual int								GetFormFieldType(IPDF_Document* pDoc, int nPageIndex, IPDF_Annot* pAnnot);
protected:
	CAmdEdt_PDFView* m_pView;
};