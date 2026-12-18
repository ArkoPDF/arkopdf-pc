

#if _MSC_VER > 1000
#pragma once
#endif 




#include <afxwin.h>         
#include <afxext.h>         
#include <afxdtctl.h>		
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			
#endif 

#include "afxole.h"

#include <afxole.h>




















#define DROPM_DRAGENTER				WM_USER + 1976
#define DROPM_DRAGOVER				WM_USER + 1977
#define DROPM_DROP					WM_USER + 1978
#define DROPM_DROPEX				WM_USER + 1979
#define DROPM_DRAGLEAVE				WM_USER + 1980




class CPDE_OleDropInfopg : public CObject
{

public:
	CPDE_OleDropInfopg();
	CPDE_OleDropInfopg(COleDataObject* pDataObject,DWORD dwKeyState,
		DROPEFFECT dropEffect,DROPEFFECT dropEffectList,CPoint point );
	virtual ~CPDE_OleDropInfopg();
	
public:
	
	COleDataObject* m_pDataObject;
	DWORD			m_dwKeyState;
	DROPEFFECT		m_dropEffect;
	DROPEFFECT		m_dropEffectList;
	CPoint			m_point;
};




class COleDropTargetExPG : public COleDropTarget
{
public:
	COleDropTargetExPG();
	virtual ~COleDropTargetExPG();

protected:


	virtual DROPEFFECT OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject,
		DWORD dwKeyState, CPoint point);
	virtual DROPEFFECT OnDragOver(CWnd* pWnd, COleDataObject* pDataObject,
		DWORD dwKeyState, CPoint point);
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject,
		DROPEFFECT dropEffect, CPoint point);
	virtual DROPEFFECT OnDropEx(CWnd* pWnd, COleDataObject* pDataObject,
		DROPEFFECT dropEffect, DROPEFFECT dropEffectList, CPoint point);
	virtual void OnDragLeave(CWnd* pWnd);
};


