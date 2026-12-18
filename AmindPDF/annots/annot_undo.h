#pragma once
#include "../internalSDK/iAmdEdt_Document.h"
#include "../PDSDK/include/ipdf_base.h"		
class iAmdEdt_Document;
class CAmdEdt_AnnotUndo_Create : public iAmdEdt_UndoItem
{
public:
	CAmdEdt_AnnotUndo_Create(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict);
	virtual ~CAmdEdt_AnnotUndo_Create();

	virtual void Release();
	virtual CString	GetDescr();
	virtual void Undo();
	virtual void Redo();

protected:
	iAmdEdt_Document* m_pAmdDoc;
	void* m_pPageDict;
	void* m_pAnnotDict;
	void* m_pPopupDict;
	int m_iPage;
	CString m_csDesc;
};


class CAmdEdt_AnnotUndo_Delete : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_Delete(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict);
	virtual ~CAmdEdt_AnnotUndo_Delete();

	virtual void Release();
	virtual void Undo();
	virtual void Redo();
};

class CAmdEdt_AnnotUndo_Move : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_Move(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict);
	virtual ~CAmdEdt_AnnotUndo_Move();

	virtual void Release();
	virtual void Undo();
	virtual void Redo();

	float m_dx;
	float m_dy;
};


class CAmdEdt_AnnotUndo_Resize : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_Resize(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict);
	virtual ~CAmdEdt_AnnotUndo_Resize();

	virtual void Release();
	virtual void Undo();
	virtual void Redo();

	int m_nPoints;
	PDSDK_FloatPoint** m_pOldPoints;
	PDSDK_FloatPoint** m_pCurPoints;
};

class CAmdEdt_AnnotUndo_SetBorderWidth : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_SetBorderWidth(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict);
	virtual ~CAmdEdt_AnnotUndo_SetBorderWidth();

	virtual void Release();
	virtual void Undo();
	virtual void Redo();

	int m_nAnnotType;
	int m_fOldWidth;
	int m_fCurWidth;
};

class CAmdEdt_AnnotUndo_SetBorderColor : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_SetBorderColor(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict);
	virtual ~CAmdEdt_AnnotUndo_SetBorderColor();

	virtual void Release();
	virtual void Undo();
	virtual void Redo();

	int m_nAnnotType;
	unsigned int  m_clrOld;
	unsigned int m_clrCur;
};

class CAmdEdt_AnnotUndo_SetFillColor : public CAmdEdt_AnnotUndo_SetBorderColor
{
public:
	CAmdEdt_AnnotUndo_SetFillColor(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict, void* pAnnotDict, void* pPopupDict);
	virtual ~CAmdEdt_AnnotUndo_SetFillColor();

	virtual void Release();
	virtual void Undo();
	virtual void Redo();

};










class CAmdEdt_AnnotUndo_FreeTextText : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_FreeTextText(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict,
		void* pAnnotDict, void* pStateBefore, void* pStateAfter);
	virtual ~CAmdEdt_AnnotUndo_FreeTextText();

	virtual void Release();
	virtual CString GetDescr();
	virtual void Undo();
	virtual void Redo();

	int m_iCaretBefore;		
	int m_iCaretAfter;		

protected:
	void Apply(void* pState, int iCaret);
	void* m_pStateBefore;
	void* m_pStateAfter;
};








class CAmdEdt_AnnotUndo_FreeTextStyle : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_FreeTextStyle(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict,
		void* pAnnotDict, void* pStateBefore, void* pStateAfter);
	virtual ~CAmdEdt_AnnotUndo_FreeTextStyle();

	virtual void Release();
	virtual CString GetDescr();
	virtual void Undo();
	virtual void Redo();

	BOOL			m_bColor;
	unsigned int	m_clrOld;
	unsigned int	m_clrCur;

	BOOL			m_bFill;
	unsigned int	m_clrFillOld;		
	unsigned int	m_clrFillCur;

	BOOL			m_bOpacity;
	float			m_fOpOld;
	float			m_fOpCur;

	BOOL			m_bWidth;			
	int				m_nWidthOld;
	int				m_nWidthCur;

protected:
	void Apply(void* pState, BOOL bColor, unsigned int clr,
		BOOL bFill, unsigned int clrFill, BOOL bOpacity, float fOp,
		BOOL bWidth = FALSE, int nWidth = 0);
	void* m_pStateBefore;
	void* m_pStateAfter;
};







class CAmdEdt_AnnotUndo_FreeTextGeometry : public CAmdEdt_AnnotUndo_Create
{
public:
	CAmdEdt_AnnotUndo_FreeTextGeometry(iAmdEdt_Document* pAmdDoc, int iPage, void* pPageDict,
		void* pAnnotDict, const CString& csDescr);
	virtual ~CAmdEdt_AnnotUndo_FreeTextGeometry();

	virtual void Release();
	virtual CString GetDescr();
	virtual void Undo();
	virtual void Redo();

	PDSDK_FloatRect m_rcBefore;
	PDSDK_FloatRect m_rcAfter;
	BOOL m_bHasCallout;
	PDSDK_FloatPoint m_ptCLBefore;
	PDSDK_FloatPoint m_ptCLAfter;

protected:
	void Apply(const PDSDK_FloatRect& rc, const PDSDK_FloatPoint& ptCL);
};