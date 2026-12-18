#pragma once
#include "internalSDK/iAmdEdt_Document.h"
class iAmdEdt_Document;

class CAmdEdt_GroupUndoItem : public iAmdEdt_UndoItem
{
public:
	CAmdEdt_GroupUndoItem(const CString& csDesc);
	virtual ~CAmdEdt_GroupUndoItem();
	virtual void Undo();
	virtual void Redo();
	virtual CString GetDescr();
	virtual void Release();

	int Count() { return m_Items.GetSize(); }
	void Empty();

	void							AddUndoItem(iAmdEdt_UndoItem* pUndoItem);
	iAmdEdt_UndoItem*				GetUndoItem(int index);

public:
	

private:
	CString m_csDesc;
	CTypedPtrArray <CPtrArray, iAmdEdt_UndoItem*>m_Items;
};

class CAmdEdt_DocUndoImpl : public iAmdEdt_Undo
{
public:
	CAmdEdt_DocUndoImpl(iAmdEdt_Document* pAmdDoc);
	virtual ~CAmdEdt_DocUndoImpl();

	virtual void AddItem(iAmdEdt_UndoItem* pUndoItem);
	virtual void Reset();

	virtual iAmdEdt_UndoItem*	BeginGroup(const CString& csDesc, BOOL bGroupSingle = TRUE);
	virtual void EndGroup();
	virtual BOOL CanUndo();
	virtual BOOL CanRedo();
	virtual void Undo();
	virtual void Redo();
	virtual void Enable(BOOL bEnabled);
	virtual BOOL IsEnabled();
	
	virtual void RemoveFromTail();
	virtual void RemoveLast();
	virtual int  GetCount();
	virtual void TruncateTo(int count);
	void RemoveFromHeader();
	void UpdateItems();
protected:
	iAmdEdt_Document* m_pAmdDoc;
	CAmdEdt_GroupUndoItem*					m_pTempGroupItem;
	BOOL m_bGroupSingle;
	BOOL m_bEnabled;
	int m_nGroupCount;
	int m_nCurUndoPos;
	int m_nBufSize;
	BOOL m_bModified;
	CTypedPtrArray <CPtrArray, iAmdEdt_UndoItem*> m_UndoItemStack;
	BOOL									m_bVirgin;

};