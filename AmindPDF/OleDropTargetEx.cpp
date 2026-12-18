



#include "pch.h"
#include "OleDropTargetEx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define WM_PP_DRAGLEAVE WM_USER+350 
 





CPDE_OleDropInfopg::CPDE_OleDropInfopg()
{
	m_pDataObject = NULL;
	m_dwKeyState = 0;
	m_dropEffect = (DROPEFFECT)-1;
	m_dropEffectList = DROPEFFECT_NONE;
}

CPDE_OleDropInfopg::CPDE_OleDropInfopg(COleDataObject* pDataObject,DWORD dwKeyState,
				DROPEFFECT dropEffect,DROPEFFECT dropEffectList,CPoint point )
{
	m_pDataObject = pDataObject;
	m_dwKeyState = dwKeyState;
	m_dropEffect = dropEffect;
	m_dropEffectList = dropEffectList;
	m_point = point;
}

CPDE_OleDropInfopg::~CPDE_OleDropInfopg()
{
	m_pDataObject = NULL;
}



COleDropTargetExPG::COleDropTargetExPG()
{
}

COleDropTargetExPG::~COleDropTargetExPG()
{
}



DROPEFFECT COleDropTargetExPG::OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject,
			DWORD dwKeyState, CPoint point)
{
	ASSERT_VALID(this);
	ASSERT(::IsWindow(pWnd->m_hWnd));

	if (pWnd->IsKindOf(RUNTIME_CLASS(CView)))
		return COleDropTarget::OnDragEnter(pWnd,pDataObject, dwKeyState, point);

	CPDE_OleDropInfopg DropInfo( pDataObject, dwKeyState, 0, 0, point );
	
	return ::SendMessage( pWnd->GetSafeHwnd(), DROPM_DRAGENTER, (WPARAM)&DropInfo, 0 );
}

DROPEFFECT COleDropTargetExPG::OnDragOver(CWnd* pWnd, COleDataObject* pDataObject,
			DWORD dwKeyState, CPoint point)
{
	ASSERT_VALID(this);
	ASSERT(::IsWindow(pWnd->m_hWnd));

	if (pWnd->IsKindOf(RUNTIME_CLASS(CView)))
		return COleDropTarget::OnDragOver(pWnd,pDataObject, dwKeyState, point);
	
	CPDE_OleDropInfopg DropInfo( pDataObject, dwKeyState, 0, 0, point );

	return ::SendMessage( pWnd->GetSafeHwnd(), DROPM_DRAGOVER, (WPARAM)&DropInfo, 0 );
	return NULL;
}

BOOL COleDropTargetExPG::OnDrop(CWnd* pWnd, COleDataObject* pDataObject,
			DROPEFFECT dropEffect, CPoint point)
{
	ASSERT_VALID(this);
	ASSERT(::IsWindow(pWnd->m_hWnd));

	if (pWnd->IsKindOf(RUNTIME_CLASS(CView)))
		return COleDropTarget::OnDrop(pWnd, pDataObject,dropEffect,point);

	CPDE_OleDropInfopg DropInfo( pDataObject, 0, dropEffect, 0, point );

	return ::SendMessage( pWnd->GetSafeHwnd(), DROPM_DROP, (WPARAM)&DropInfo, 0 );
}

DROPEFFECT COleDropTargetExPG::OnDropEx(CWnd* pWnd, COleDataObject* pDataObject,
			DROPEFFECT dropEffect, DROPEFFECT dropEffectList, CPoint point)
{
	ASSERT_VALID(this);
	ASSERT(::IsWindow(pWnd->m_hWnd));

	if (pWnd->IsKindOf(RUNTIME_CLASS(CView)))
		return COleDropTarget::OnDropEx( pWnd, pDataObject, dropEffect, dropEffectList, point) ;

	CPDE_OleDropInfopg DropInfo( pDataObject, 0, dropEffect, dropEffectList, point );

	return ::SendMessage( pWnd->GetSafeHwnd(), DROPM_DROPEX, (WPARAM)&DropInfo, 0 );
}

void COleDropTargetExPG::OnDragLeave(CWnd* pWnd)
{
	ASSERT_VALID(this);
	ASSERT(::IsWindow(pWnd->m_hWnd));

	if (pWnd->IsKindOf(RUNTIME_CLASS(CView)))
	{
		COleDropTarget::OnDragLeave( pWnd );
		return;
	}

	::SendMessage( pWnd->GetSafeHwnd(), DROPM_DRAGLEAVE, 0, 0 );



}
