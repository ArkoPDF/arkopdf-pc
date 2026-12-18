#pragma once

class IPDF_ParaUndoItem;

class CAmdEdt_PageObjUndo_Create : public iAmdEdt_UndoItem
{
public:
	CAmdEdt_PageObjUndo_Create(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj);
	virtual ~CAmdEdt_PageObjUndo_Create();

	virtual void Release();
	virtual CString	GetDescr();
	virtual void Undo();
	virtual void Redo();
	virtual void UpdateUndoData();
protected:
	iAmdEdt_Document* m_pAmdDoc;
	int m_iPage;
	int m_iObj;
	IPDF_PageObject* m_pCurUsedObj;
	IPDF_PageObject* m_pCreatedClone;

	CString m_csDesc;
};

class CAmdEdt_PageObjUndo_Delete : public CAmdEdt_PageObjUndo_Create
{
public:
	CAmdEdt_PageObjUndo_Delete(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj);
	virtual ~CAmdEdt_PageObjUndo_Delete();

	virtual void Undo();
	virtual void Redo();
};


class CAmdEdt_PageObjUndo_Move : public CAmdEdt_PageObjUndo_Create
{
public:
	CAmdEdt_PageObjUndo_Move(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj);
	virtual ~CAmdEdt_PageObjUndo_Move();

	void CloneCurObj(IPDF_PageObject* pPageObj);
	virtual void Undo();
	virtual void Redo();

protected:
	IPDF_PageObject* m_pCurPageObjClone;
};

#define _SEND_BACK_IMG		1
#define _BRING_TOP_IMG		2
class CAmdEdt_PageObjUndo_TopBack : public CAmdEdt_PageObjUndo_Create
{
public:
	CAmdEdt_PageObjUndo_TopBack(iAmdEdt_Document* pAmdDoc, int iPage, int iObj, IPDF_PageObject* pCreatedObj);
	virtual ~CAmdEdt_PageObjUndo_TopBack();

	virtual void Undo();
	virtual void Redo();
	virtual void UpdateUndoData();

	int m_nBackOrTop;
	int m_iCurObjIndex;
};

#define UNDOITEM_TYPE_UNKNOW	-1
#define UNDOITEM_TYPE_SDKITEM	0 
#define UNDOITEM_TYPE_NEWPARA	1 

class CAmdEdt_ParaUndo : public iAmdEdt_UndoItem
{
public:
	CAmdEdt_ParaUndo(iAmdEdt_Document* pAmdDoc, int iPage);
	virtual ~CAmdEdt_ParaUndo();
	virtual void Release();
	virtual CString	GetDescr();
	virtual void Undo();
	virtual void Redo();
	virtual void UpdateUndoData() {}

	IPDF_ParaUndoItem* CreateSDKUndoItem(int nType);

protected:
	iAmdEdt_Document* m_pAmdDoc;
	IPDF_ParaUndoItem* m_pSDKUndoItem;
	CString m_csDesc;
	int m_iPage;
	int m_iUndoType;
};

class CAmdEdt_NewParaUndo : public iAmdEdt_UndoItem
{
public:
	CAmdEdt_NewParaUndo(iAmdEdt_Document* pAmdDoc, int iPage);
	virtual ~CAmdEdt_NewParaUndo();
	virtual void Release();
	virtual CString	GetDescr();
	virtual void Undo();
	virtual void Redo();
	void SetUndoInfo(iAmdEdt_Tool* pTool, const PDSDK_FloatPoint& ptNewAt, int iPara, float width, float height);
protected:
	iAmdEdt_Document* m_pAmdDoc;
	int m_iPage;

	iAmdEdt_Tool* m_pTool;
	int m_iPara;
	PDSDK_FloatPoint m_ptNewAt;
	float m_width;
	float m_height;
};