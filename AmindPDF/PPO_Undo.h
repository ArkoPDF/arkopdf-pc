#pragma once

#include "internalSDK/iAmdEdt_Document.h"
class iAmdEdt_Document;

class CAmdEdt_AnnotUndo_DeletPages : public iAmdEdt_UndoItem
{
public:
	CAmdEdt_AnnotUndo_DeletPages(iAmdEdt_Document* pAmdDoc, int iStart, int Count);
	virtual ~CAmdEdt_AnnotUndo_DeletPages();

	virtual void Release();
	virtual CString	GetDescr();
	virtual void Undo();
	virtual void Redo();

	virtual void ClonePageDicts();

protected:
	CString m_csDesc;
	int m_iStart;
	int m_nCount;
	iAmdEdt_Document* m_pAmdDoc;
	CTypedPtrArray<CPtrArray, PDF_PageHandler> m_arrPageDicts;
};

class CAmdEdt_AnnotUndo_ReplacePages : public CAmdEdt_AnnotUndo_DeletPages
{
public:
	CAmdEdt_AnnotUndo_ReplacePages(iAmdEdt_Document* pAmdDoc, int iStart, int Count);
	virtual ~CAmdEdt_AnnotUndo_ReplacePages();

	virtual void Undo();
	virtual void Redo();

	void ClonePageDicts_ReplacedPages();
protected:
	CTypedPtrArray<CPtrArray, PDF_PageHandler> m_arrPageDictsReplaced;
};

class CAmdEdt_AnnotUndo_InsertPages : public CAmdEdt_AnnotUndo_DeletPages
{
public:
	CAmdEdt_AnnotUndo_InsertPages(iAmdEdt_Document* pAmdDoc, int iStart, int Count);
	virtual ~CAmdEdt_AnnotUndo_InsertPages();

	virtual void Undo();
	virtual void Redo();

};

class CAmdEdt_AnnotUndo_RotatePage : public iAmdEdt_UndoItem
{
public:
	CAmdEdt_AnnotUndo_RotatePage(iAmdEdt_Document* pAmdDoc, int iPage, int nCurRotate);
	virtual ~CAmdEdt_AnnotUndo_RotatePage();

	virtual void Release();
	virtual CString	GetDescr();
	virtual void Undo();
	virtual void Redo();
	int m_nCurRotate;
	int m_nOldRotate;

protected:
	CString m_csDesc;
	int m_iPage;
	iAmdEdt_Document* m_pAmdDoc;

};

class CAmdEdt_AnnotUndo_MovePages : public CAmdEdt_AnnotUndo_DeletPages
{
public:
	CAmdEdt_AnnotUndo_MovePages(iAmdEdt_Document* pAmdDoc, int iInsertAt, int iStart, int Count);
	virtual ~CAmdEdt_AnnotUndo_MovePages();

	virtual void Undo();
	virtual void Redo();
protected:
	int m_iInsertAt;
};


class CAmdEdt_AnnotUndo_CropPages : public CAmdEdt_AnnotUndo_DeletPages
{
public:
	CAmdEdt_AnnotUndo_CropPages(iAmdEdt_Document* pAmdDoc, CUIntArray& arrPages);
	virtual ~CAmdEdt_AnnotUndo_CropPages();

	virtual void Undo();
	virtual void Redo();

	virtual void ClonePageDicts();
	void ClonePageDicts_Croped();
	CUIntArray m_arrPages;
	CTypedPtrArray<CPtrArray, PDF_PageHandler> m_arrPageDictsCroped;
};