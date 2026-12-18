#pragma once

class iAmdEdt_Document;

class iAmdEdt_PPOEvent;
class iAmdEdt_DocumentEvent;
class iAmdEdt_PageEvent;
class iAmdEdt_AppEvent;
class iAmdEdt_FormatEvent;
class iAmdEdt_PlaceSignEvent;



class iAmdEdt_DocumentEvent
{
public:
	virtual void OnDocActive(iAmdEdt_Document* doc) = 0;
	virtual void OnDocDeActive(iAmdEdt_Document* doc) = 0;
	virtual void OnDocWillOpen(iAmdEdt_Document* doc) = 0;
	virtual void OnDocDidOpen(iAmdEdt_Document* doc) = 0;
	virtual void OnDocWillClose(iAmdEdt_Document* doc) = 0;
	virtual void OnDocDidClose(iAmdEdt_Document* doc) = 0;
	virtual void OnDocWillSave(iAmdEdt_Document* doc) = 0;
	virtual void OnDocDidSave(iAmdEdt_Document* doc) = 0;
	virtual void OnDocWillPrint(iAmdEdt_Document* doc) = 0;
	virtual void OnDocDidPrint(iAmdEdt_Document* doc) = 0;
};

class iAmdEdt_FormatEvent
{
public:
	virtual void OnFontChanged(int fontIndex) = 0;
	virtual void OnFontSizeChanged(float fontSize) = 0;
	virtual void OnAlignChanged(int align) = 0;
	virtual void OnItalicChanged(BOOL italic) = 0;
	virtual void OnBoldChanged(BOOL bold) = 0;
	virtual void OnUnderlineChanged(BOOL underline) = 0;
	virtual void OnStrikeoutChanged(BOOL strikeout) = 0;
	virtual void OnFontClrChanged(unsigned int color) = 0;
	virtual void OnScriptChanged(int script) = 0;
	virtual void OnCharSpaceChanged(float charSpace) = 0;
	virtual void OnWordSpaceChanged(float wordSpace) = 0;
	virtual void OnLineSpaceChanged(float lineSpace) = 0;
	virtual void OnHScaleChanged(float scale) = 0;
	virtual void OnFontDefault(int fontIndex) = 0;
};

class iAmdEdt_PageEvent
{
public:
	virtual void OnGotoPage(int page) {}
	virtual void OnPageContentChange(iAmdEdt_Document *doc, const CUIntArray &pages) {}
};

class iAmdEdt_PPOEvent
{
public:
	virtual void	OnBeforeInsertPages(iAmdEdt_Document *doc, int insertAt, int count) {}
	virtual void	OnAfterInsertPages(iAmdEdt_Document *doc, int insertAt, int count) {}
	virtual void	OnBeforeDeletePages(iAmdEdt_Document *doc, int start, int count) {}
	virtual void	OnAfterDeletePages(iAmdEdt_Document *doc, int start, int count) {}
	virtual void	OnBeforeReplacePages(iAmdEdt_Document *doc, int start, const IPDF_Document* srcDoc, const CUIntArray &srcPages) {}
	virtual void	OnAfterReplacePages(iAmdEdt_Document *doc, int start, const IPDF_Document* srcDoc, const CUIntArray &srcPages) {}
	virtual void	OnBeforeSwapTwoPage(iAmdEdt_Document *doc, int page1, int page2) {}
	virtual void	OnAfterSwapTwoPage(iAmdEdt_Document *doc, int page1, int page2) {}
	virtual void	OnBeforeRotatePage(iAmdEdt_Document *doc, int page, int rotation) {}
	virtual void	OnAfterRotatePage(iAmdEdt_Document *doc, int page, int rotation) {}
	virtual void	OnBeforeResizePage(iAmdEdt_Document *doc, int page, const PDSDK_FloatRect *mediaBox, const PDSDK_FloatRect *cropBox) {}
	virtual void	OnAfterResizePage(iAmdEdt_Document *doc, int page, const PDSDK_FloatRect *mediaBox, const PDSDK_FloatRect *cropBox) {}
	virtual void	OnBeforeExtractPage(iAmdEdt_Document *doc, const CUIntArray &srcPages, IPDF_Document* destDoc) {}
	virtual void	OnAfterExtractPage(iAmdEdt_Document *doc, const CUIntArray &srcPages, IPDF_Document* destDoc) {}
	virtual void	OnBeforeModifyPageAttr(iAmdEdt_Document *doc, int start, int count) {}
	virtual void	OnAfterModifyPageAttr(iAmdEdt_Document *doc, int start, int count) {}
	virtual void	OnBeforeMovePages(iAmdEdt_Document *doc, int moveTo, const CUIntArray& pagesToMove) {}
	virtual void	OnAfterMovePages(iAmdEdt_Document *doc, int moveTo, const CUIntArray& pagesToMove) {}
	virtual void	OnAfterPageDictInserted(IPDF_Document *destDoc, int insertAt, IPDF_Document *srcDoc, const CUIntArray &srcPages, BOOL entireDoc = FALSE) {}
};

class iAmdEdt_LicenseEvent
{
public:
	virtual void OnHasLicense() = 0;
};

class iAmdEdt_PlaceSignEvent
{
public:
	virtual void OnSelSignChanged(const CString& newSign) = 0;
};

class iAmdEdt_MainToolGroupEvent
{
public:
	virtual void OnSetMainToolGroup(UINT group) = 0;
};