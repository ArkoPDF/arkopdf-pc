#pragma once

#include "../internalSDK/iAmdEdt_Handlers.h"

class CAmdEdt_BaseAnnotSelectionHandler : public iAmdEdt_SelectionHandler
{
public:
	CAmdEdt_BaseAnnotSelectionHandler(iAmdEdt_App* pApp);
	virtual ~CAmdEdt_BaseAnnotSelectionHandler();

	virtual CStringA	GetSelectionType();
	virtual BOOL CanSelectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual void DoSelectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual	void DoDelete(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual void DoCopy(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual void DoCut(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanPaste(iAmdEdt_Document* pDocument);
	virtual void DoPaste(iAmdEdt_Document* pDocument);
	virtual BOOL CanOtherPaste(iAmdEdt_Document* pDocument);
	
	
	virtual	void* RemoveSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * RemData);
	virtual	void* AddSelection(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, void * AddmData);
	
	virtual BOOL Selection_KeyDown(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags);
	virtual BOOL Selection_KeyUp(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nKeyCode, UINT nFlags);
	virtual BOOL Selection_KeyChar(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, UINT nChar, UINT nFlags);
	virtual BOOL Selection_MouseWheel(iAmdEdt_PageView* pPageView, iAmdEdt_HandlerParam* pSelData, UINT nFlags, const CPoint& point);
	virtual void DoDeselectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);
	virtual BOOL CanDeselectAll(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData);

	void CopyOrCout(iAmdEdt_Document* pDocument, iAmdEdt_HandlerParam* pSelData, BOOL bCut);
BOOL XML2Clipboard(LPBYTE pData, DWORD nLen);
	iAmd_XmlElement* GetClipboardXML();
	static int m_nClipBoardFormatXML;
	static float m_fPasteOffsetX;
	static float m_fPasteOffsetY;

	static CStringA GenerateSelectionSubType(int nType);
protected:
	iAmdEdt_App* m_pApp;
	
};