#include "pch.h"
#include "Tool_Hand.h"
#include "AmindPDF.h"
#include "AmindPDFDoc.h"
#include "AmindPDFView.h"

CAmdEdt_MousePointHanlderMgr::CAmdEdt_MousePointHanlderMgr(){}

CAmdEdt_MousePointHanlderMgr::~CAmdEdt_MousePointHanlderMgr(){}

CStringA CAmdEdt_MousePointHanlderMgr::GetType(){
	return MPTH_NAME_BASE;
}

iAmdEdt_HandlerParam* CAmdEdt_MousePointHanlderMgr::GetObjectAtPoint(iAmdEdt_PageView *pPageView, CPoint point)
{
	
	iAmdEdt_MousePointHandler* pAnnotMpt = theApp.GetMousePointHandlerByType(MPTH_NAME_ANNOT);
	if (pAnnotMpt) {
		iAmdEdt_HandlerParam* pParam = pAnnotMpt->GetObjectAtPoint(pPageView, point);
		if (pParam) {
			return pParam;
		}
	}
	
	iAmdEdt_MousePointHandler* pLinkMpt = theApp.GetMousePointHandlerByType(MPTH_NAME_LINK);
	if (pLinkMpt) {
		iAmdEdt_HandlerParam* pParam = pLinkMpt->GetObjectAtPoint(pPageView, point);
		if (pParam) {
			return pParam;
		}
	}
	
	
















	return NULL;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_LButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_LButtonDown(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_LButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_LButtonUp(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_LButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_LButtonDblClk(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_MouseMove(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_MouseMove(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_RButtonDown(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_RButtonDown(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_RButtonUp(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_RButtonUp(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_RButtonDblClk(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_RButtonDblClk(pPageView, pParam, nFlags, point);
	}
	return FALSE;
}

BOOL CAmdEdt_MousePointHanlderMgr::MousePoint_MouseWheel(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam, UINT nFlags, short zDelta, const CPoint& point)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		return pHandler->MousePoint_MouseWheel(pPageView, pParam, nFlags, zDelta, point);
	}
	return FALSE;
}

void CAmdEdt_MousePointHanlderMgr::MousePoint_OnMouseEnter(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		pHandler->MousePoint_OnMouseEnter(pPageView, pParam);
	}
}

void CAmdEdt_MousePointHanlderMgr::MousePoint_OnMouseExit(iAmdEdt_PageView *pPageView, iAmdEdt_HandlerParam* pParam)
{
	iAmdEdt_MousePointHandler* pHandler = theApp.GetMousePointHandlerByType(pParam->GetType());
	if (pHandler) {
		pHandler->MousePoint_OnMouseExit(pPageView, pParam);
	}
}