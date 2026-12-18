#include "pch.h"
#include "Amd_UndoImpl.h"

CAmdEdt_GroupUndoItem::CAmdEdt_GroupUndoItem(const CString& csDesc)
{
	m_csDesc = csDesc;
}
CAmdEdt_GroupUndoItem::~CAmdEdt_GroupUndoItem()
{
	int nItems = m_Items.GetSize();
	for (int i = 0; i < nItems; i++){
		iAmdEdt_UndoItem* p = m_Items[i];
		if (p) {
			p->Release();
		}
		
	}
	m_Items.RemoveAll();
}
void CAmdEdt_GroupUndoItem::Undo()
{
	for (int i = m_Items.GetSize() - 1; i >= 0; i--){
		iAmdEdt_UndoItem* pUndoItem = m_Items[i];
		if (pUndoItem) {
			pUndoItem->Undo();
		}
	}
}
void CAmdEdt_GroupUndoItem::Redo()
{
	int nItems = m_Items.GetSize();
	for (int i = 0; i < nItems; i++) {
		iAmdEdt_UndoItem* p = m_Items[i];
		if (p) {
			p->Redo();
		}
	}
}
CString CAmdEdt_GroupUndoItem::GetDescr()
{
	return m_csDesc;
}
void CAmdEdt_GroupUndoItem::Release()
{
	delete this;
}
void CAmdEdt_GroupUndoItem::Empty()
{
	m_Items.RemoveAll();
}
void CAmdEdt_GroupUndoItem::AddUndoItem(iAmdEdt_UndoItem* pUndoItem)
{
	m_Items.Add(pUndoItem);
	if (m_csDesc.IsEmpty()) {
		m_csDesc = pUndoItem->GetDescr();
	}	
}
iAmdEdt_UndoItem* CAmdEdt_GroupUndoItem::GetUndoItem(int index)
{
	return m_Items[index];
}




CAmdEdt_DocUndoImpl::CAmdEdt_DocUndoImpl(iAmdEdt_Document* pAmdDoc)
{
	m_pAmdDoc = pAmdDoc;
	m_pTempGroupItem = NULL;
	m_bGroupSingle = TRUE;
	m_bEnabled = TRUE;
	m_nGroupCount = 0;

	m_nBufSize = 1000;
	m_nCurUndoPos = 0;
	m_bModified = FALSE;
	m_bVirgin = FALSE;
}
CAmdEdt_DocUndoImpl::~CAmdEdt_DocUndoImpl()
{
	this->Reset();
}

void CAmdEdt_DocUndoImpl::AddItem(iAmdEdt_UndoItem* pUndoItem)
{
	if (m_pTempGroupItem)
		m_pTempGroupItem->AddUndoItem(pUndoItem);
	else
	{
		if (m_nCurUndoPos < m_UndoItemStack.GetSize())
			RemoveFromTail();
		if (m_UndoItemStack.GetSize() >= m_nBufSize)
		{
			RemoveFromHeader();
			m_bVirgin = FALSE;
		}

		m_UndoItemStack.Add(pUndoItem);
		m_nCurUndoPos = m_UndoItemStack.GetSize();

		m_bModified = (m_nCurUndoPos != 0);
	}
}
void CAmdEdt_DocUndoImpl::Reset()
{
	int nItems = m_UndoItemStack.GetSize();
	for (int i = 0; i < nItems; i++){
		iAmdEdt_UndoItem * pItem = m_UndoItemStack.GetAt(i);
		if (pItem) {
			pItem->Release();
		}
	}
	m_nCurUndoPos = 0;
	m_UndoItemStack.RemoveAll();
}

iAmdEdt_UndoItem*	CAmdEdt_DocUndoImpl::BeginGroup(const CString& csDesc, BOOL bGroupSingle)
{
	if (0 == m_nGroupCount){
		m_pTempGroupItem = new CAmdEdt_GroupUndoItem(csDesc);
		m_bGroupSingle = bGroupSingle;
	}
	m_nGroupCount++;
	return m_pTempGroupItem;
}
void CAmdEdt_DocUndoImpl::EndGroup()
{
	m_nGroupCount--;
	if (m_nGroupCount > 0) {
		return;
	}
		

	int nCount = m_pTempGroupItem->Count();
	if (nCount > 0){
		CAmdEdt_GroupUndoItem* pGroupItem = m_pTempGroupItem;
		m_pTempGroupItem = NULL;
		AddItem(pGroupItem);
		
	}
	else
	{
		if (m_pTempGroupItem) {
			m_pTempGroupItem->Release();
		}
		
		m_pTempGroupItem = NULL;
		m_nGroupCount = 0;
	}
}
BOOL CAmdEdt_DocUndoImpl::CanUndo()
{
	return m_nCurUndoPos > 0;
}
BOOL CAmdEdt_DocUndoImpl::CanRedo()
{
	return m_nCurUndoPos < m_UndoItemStack.GetSize();
}
void CAmdEdt_DocUndoImpl::Undo()
{
	if (m_nCurUndoPos > 0){
		iAmdEdt_UndoItem * pItem = m_UndoItemStack.GetAt(m_nCurUndoPos - 1);
		if (pItem) {
		pItem->Undo();
		}
	 
		m_nCurUndoPos--;
		m_bModified = (m_nCurUndoPos != 0);
		




		if (m_pAmdDoc) {
			m_pAmdDoc->SetChanged(TRUE);
		}
	}
}
void CAmdEdt_DocUndoImpl::Redo()
{
	int  nStackSize = m_UndoItemStack.GetSize();
	if (m_nCurUndoPos < nStackSize) {
		iAmdEdt_UndoItem * pItem = m_UndoItemStack.GetAt(m_nCurUndoPos);
		if (pItem) {
			pItem->Redo();
		}

		m_nCurUndoPos++;
		m_bModified = (m_nCurUndoPos != 0);
		
		if (m_pAmdDoc) {
			m_pAmdDoc->SetChanged(TRUE);
		}
	}
}
void CAmdEdt_DocUndoImpl::Enable(BOOL bEnabled)
{
	m_bEnabled = bEnabled;
}
BOOL CAmdEdt_DocUndoImpl::IsEnabled() {
	return m_bEnabled;
}
void CAmdEdt_DocUndoImpl::RemoveFromTail()
{
	for (int i = m_UndoItemStack.GetSize() - 1; i >= m_nCurUndoPos; i--){
		iAmdEdt_UndoItem* pItem = m_UndoItemStack.GetAt(i);
		if (pItem) {
			pItem->Release();
		}
		m_UndoItemStack.RemoveAt(i);
	}
}






void CAmdEdt_DocUndoImpl::RemoveLast()
{
	if (m_nCurUndoPos <= 0) {
		return;
	}
	int i = m_nCurUndoPos - 1;
	iAmdEdt_UndoItem* pItem = m_UndoItemStack.GetAt(i);
	if (pItem) {
		pItem->Release();
	}
	m_UndoItemStack.RemoveAt(i);
	m_nCurUndoPos--;
	m_bModified = (m_nCurUndoPos != 0);
}


int CAmdEdt_DocUndoImpl::GetCount()
{
	return m_UndoItemStack.GetSize();
}





void CAmdEdt_DocUndoImpl::TruncateTo(int count)
{
	if (count < 0) {
		count = 0;
	}
	while (m_UndoItemStack.GetSize() > count) {
		int i = m_UndoItemStack.GetSize() - 1;
		iAmdEdt_UndoItem* pItem = m_UndoItemStack.GetAt(i);
		if (pItem) {
			pItem->Release();
		}
		m_UndoItemStack.RemoveAt(i);
	}
	if (m_nCurUndoPos > count) {
		m_nCurUndoPos = count;
	}
	m_bModified = (m_nCurUndoPos != 0);
}

void CAmdEdt_DocUndoImpl::RemoveFromHeader()
{
	iAmdEdt_UndoItem* pItem = m_UndoItemStack.GetAt(0);
	if (pItem) {
		pItem->Release();
	}
	
	m_UndoItemStack.RemoveAt(0);
}

void CAmdEdt_DocUndoImpl::UpdateItems()
{
	int nItems = m_UndoItemStack.GetSize();
	for (int i = 0; i < nItems; i++) {
		m_UndoItemStack[i]->UpdateUndoData();
	}
}