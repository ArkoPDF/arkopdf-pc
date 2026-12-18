#include "pch.h"
#include "plugin_widgets.h"
#include "../AmindPDF.h"                  
#include "../SkinMgr/SkinMgr.h"           
#include "../AmdEdtLoginDlg.h"            
#include "../dlg_widgets.h"               
#include "../internalSDK/iAmdEdt_DlgWidgets.h"
#include <commctrl.h>
#include <map>
#include <set>                     

#pragma comment(lib, "comctl32.lib")

CAmdEdt_PluginWidgets& CAmdEdt_PluginWidgets::Get()
{
	static CAmdEdt_PluginWidgets s_inst;
	return s_inst;
}

void CAmdEdt_PluginWidgets::FillTable(iAmdEdt_DlgWidgets* pOut)
{
	if (pOut == NULL || pOut->structSize != sizeof(iAmdEdt_DlgWidgets))
		return;
	pOut->Create  = &CreateWidget;
	pOut->Destroy = &DestroyWidget;
	pOut->SetText = &SetText;
	pOut->GetText = &GetText;
	pOut->Enable  = &Enable;
	pOut->MoveTo  = &MoveTo;
	pOut->ComboAddString = &ComboAddString;
	pOut->ComboGetSel    = &ComboGetSel;
	pOut->ComboSetSel    = &ComboSetSel;
	pOut->GetCheck       = &GetCheck;
	pOut->SetCheck       = &SetCheck;
	pOut->AddRadioSibling = &AddRadioSibling;
}


void* CAmdEdt_PluginWidgets::CreateWidget(void* parentHwnd, const iAmdEdt_WidgetDesc* pDesc,
                                          const int* rcPixels)
{
	
	AFX_MANAGE_STATE(AfxGetAppModuleState());

	if (parentHwnd == NULL || pDesc == NULL || rcPixels == NULL)
		return NULL;
	if (pDesc->structSize != sizeof(iAmdEdt_WidgetDesc))
		return NULL;
	
	if (pDesc->kind < AMDWIDGET_BUTTON || pDesc->kind > AMDWIDGET_TAB)
		return NULL;

	const HWND hParent = (HWND)parentHwnd;
	if (!::IsWindow(hParent))
		return NULL;

	const int x = rcPixels[0], y = rcPixels[1];
	int w = rcPixels[2] - rcPixels[0];
	int h = rcPixels[3] - rcPixels[1];
	if (w <= 0 || h <= 0)
		return NULL;

	CSkinMgr* p = CSkinMgr::Get();

	
	if (pDesc->kind == AMDWIDGET_COMBO)
	{
		CAmdEdt_ComboBox* pCmb = new CAmdEdt_ComboBox;
		if (!pCmb->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
		                  CRect(x, y, x + w, y + h), CWnd::FromHandle(hParent),
		                  (UINT)pDesc->id))
		{
			delete pCmb;
			return NULL;
		}
		if (p != NULL)
			pCmb->SetParentBg(p->m_clrDlgBg);

		
		if (pDesc->comboItems != NULL)
		{
			CString csAll(pDesc->comboItems);
			int i0 = 0;
			while (i0 <= csAll.GetLength())
			{
				const int iSep = csAll.Find(L';', i0);
				CString csOne = (iSep < 0) ? csAll.Mid(i0) : csAll.Mid(i0, iSep - i0);
				csOne.Trim();
				if (!csOne.IsEmpty())
					pCmb->AddString(csOne);
				if (iSep < 0)
					break;
				i0 = iSep + 1;
			}
		}
		if (pDesc->comboInitSel >= 0)
			pCmb->SetCurSel(pDesc->comboInitSel);
		if ((pDesc->flags & AMDWIDGET_F_DISABLED) != 0)
			pCmb->SetCmbEnable(FALSE);

		const HWND hCmb = pCmb->GetSafeHwnd();
		Get().m_wndExtra[hCmb] = pCmb;          
		::SetWindowSubclass(hCmb, &ChildCleanupProc, 1, 0);
		return (void*)hCmb;
	}

	
	
	
	if (pDesc->kind == AMDWIDGET_SLIDER)
	{
		HWND hSld = ::CreateWindowExW(0, TRACKBAR_CLASSW, L"",
		                              WS_CHILD | WS_VISIBLE | WS_TABSTOP | TBS_HORZ | TBS_NOTICKS,
		                              x, y, w, h, hParent,
		                              (HMENU)(UINT_PTR)pDesc->id,
		                              ::AfxGetInstanceHandle(), NULL);
		if (hSld == NULL)
			return NULL;

		CAmdEdt_Slider* pSld = new CAmdEdt_Slider;
		if (!pSld->SubclassWindow(hSld))
		{
			delete pSld;
			::DestroyWindow(hSld);
			return NULL;
		}
		if (p != NULL)
		{
			pSld->SetBgClr(p->m_clrDlgBg.ToCOLORREF());
			pSld->SetBackColor(p->m_clrDlgEditBg.ToCOLORREF());
		}
		Get().m_wndExtra[hSld] = pSld;
		::SetWindowSubclass(hSld, &ChildCleanupProc, 1, 0);
		{
			HFONT hFont = (HFONT)::SendMessage(hParent, WM_GETFONT, 0, 0);
			if (hFont != NULL)
				::SendMessage(hSld, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));
		}
		if ((pDesc->flags & AMDWIDGET_F_DISABLED) != 0)
			::EnableWindow(hSld, FALSE);
		return (void*)hSld;
	}

	
	
	const wchar_t* pszClass = (pDesc->kind == AMDWIDGET_EDIT) ? L"EDIT" : L"BUTTON";
	DWORD dwStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP;
	if (pDesc->kind == AMDWIDGET_EDIT)
		dwStyle |= ES_AUTOHSCROLL;

	HWND hWnd = ::CreateWindowExW(0, pszClass, (pDesc->text != NULL) ? pDesc->text : L"",
	                              dwStyle, x, y, w, h, hParent,
	                              (HMENU)(UINT_PTR)pDesc->id,
	                              ::AfxGetInstanceHandle(),   
	                              NULL);
	if (hWnd == NULL)
		return NULL;

	CButton* pBtn = NULL;
	CAmdEdt_Edit* pEdit = NULL;
	if (pDesc->kind == AMDWIDGET_BUTTON)
		pBtn = new CAmdEdt_LoginButton;         
	else if (pDesc->kind == AMDWIDGET_CHECK)
		pBtn = new CAmdEdt_CheckBtn;
	else if (pDesc->kind == AMDWIDGET_RADIO)
		pBtn = new CAmdEdt_RadioBtn;
	else if (pDesc->kind == AMDWIDGET_TAB)
		pBtn = new CAmdEdt_MulTabBtn;
	else
		pEdit = new CAmdEdt_Edit;

	const BOOL bSub = (pBtn != NULL) ? pBtn->SubclassWindow(hWnd) : pEdit->SubclassWindow(hWnd);
	if (!bSub)
	{
		delete pBtn;
		delete pEdit;
		::DestroyWindow(hWnd);
		return NULL;
	}

	
	if (p != NULL)
	{
		if (pDesc->kind == AMDWIDGET_BUTTON)
		{
			
			CAmdEdt_LoginButton* pOk = (CAmdEdt_LoginButton*)pBtn;
			pOk->SetBgClr(p->m_clrDlgBg);
			if ((pDesc->flags & AMDWIDGET_F_PRIMARY) != 0)
			{
				pOk->SetColors(p->m_clrDlgBtnOk, p->m_clrDlgBtnOkHov, p->m_clrDlgBtnOkDisable);
				pOk->SetBorderColors(p->m_clrDlgBtnOk, p->m_clrDlgBtnOkHov, p->m_clrDlgBtnOkDisable);
				pOk->SetTextColors(p->m_clrDlgBtnOkText, p->m_clrDlgBtnOkTextHov, p->m_clrDlgBtnOkTextDisable);
			}
			else
			{
				pOk->SetColors(p->m_clrDlgBtnCancel, p->m_clrDlgBtnCancelHov, p->m_clrDlgBtnCancelDisable);
				pOk->SetBorderColors(p->m_clrDlgBtnCancel, p->m_clrDlgBtnCancelHov, p->m_clrDlgBtnCancelDisable);
				pOk->SetTextColors(p->m_clrDlgBtnCancelText, p->m_clrDlgBtnCancelTextHov, p->m_clrDlgBtnCancelTextDisable);
			}
		}
		else if (pDesc->kind == AMDWIDGET_CHECK || pDesc->kind == AMDWIDGET_RADIO)
		{
			
			CAmdEdt_RadioBtn* pRdo = (CAmdEdt_RadioBtn*)pBtn;
			pRdo->SetBgClr(p->m_clrDlgBg);
			pRdo->LoadColorsFromSkinMgr();
		}
		else if (pDesc->kind == AMDWIDGET_TAB)
		{
			
			CAmdEdt_MulTabBtn* pTab = (CAmdEdt_MulTabBtn*)pBtn;
			pTab->SetBgClr(p->m_clrDlgBg);
			pTab->LoadColorsFromSkinMgr();
		}
		else if (pDesc->kind == AMDWIDGET_EDIT)
		{
			
			pEdit->SetVCenterText(FALSE);
			pEdit->SetHCenterText(FALSE);
			pEdit->SetClrNC(p->m_clrDlgEditBg.ToCOLORREF(), p->m_clrDlgEditBg.ToCOLORREF());
			pEdit->SetDisableBg(p->m_clrDlgEditBg.ToCOLORREF());
		}
	}
	if ((pDesc->flags & AMDWIDGET_F_DISABLED) != 0)
		::EnableWindow(hWnd, FALSE);

	
	{
		HFONT hFont = (HFONT)::SendMessage(hParent, WM_GETFONT, 0, 0);
		if (hFont != NULL)
			::SendMessage(hWnd, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));
	}

	
	CAmdEdt_PluginWidgets& self = Get();
	if (pBtn != NULL)
		self.m_objs[hWnd] = pBtn;
	else
		self.m_wndExtra[hWnd] = pEdit;          
	::SetWindowSubclass(hWnd, &ChildCleanupProc, 1, 0);
	if (self.m_parents.insert(hParent).second)
		::SetWindowSubclass(hParent, &ParentRouteProc, 2, 0);

	return (void*)hWnd;
}

void CAmdEdt_PluginWidgets::DestroyWidget(void* widgetHwnd)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd != NULL && ::IsWindow((HWND)widgetHwnd))
		::DestroyWindow((HWND)widgetHwnd);      
}

void CAmdEdt_PluginWidgets::SetText(void* widgetHwnd, const wchar_t* text)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd != NULL && ::IsWindow((HWND)widgetHwnd))
		::SetWindowTextW((HWND)widgetHwnd, (text != NULL) ? text : L"");
}

int CAmdEdt_PluginWidgets::GetText(void* widgetHwnd, wchar_t* buf, int cch)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd == NULL || buf == NULL || cch <= 0 || !::IsWindow((HWND)widgetHwnd))
		return 0;
	return ::GetWindowTextW((HWND)widgetHwnd, buf, cch);
}

void CAmdEdt_PluginWidgets::Enable(void* widgetHwnd, int bEnable)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd != NULL && ::IsWindow((HWND)widgetHwnd))
		::EnableWindow((HWND)widgetHwnd, bEnable ? TRUE : FALSE);
}

void CAmdEdt_PluginWidgets::MoveTo(void* widgetHwnd, const int* rcPixels)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd == NULL || rcPixels == NULL || !::IsWindow((HWND)widgetHwnd))
		return;
	::MoveWindow((HWND)widgetHwnd, rcPixels[0], rcPixels[1],
	             rcPixels[2] - rcPixels[0], rcPixels[3] - rcPixels[1], TRUE);
}


void CAmdEdt_PluginWidgets::ComboAddString(void* widgetHwnd, const wchar_t* text)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd == NULL || text == NULL || !::IsWindow((HWND)widgetHwnd))
		return;
	CAmdEdt_ComboBox* pCmb = (CAmdEdt_ComboBox*)Get().FindExtra((HWND)widgetHwnd);
	if (pCmb != NULL)
		pCmb->AddString(CString(text));
}
int CAmdEdt_PluginWidgets::ComboGetSel(void* widgetHwnd)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd == NULL || !::IsWindow((HWND)widgetHwnd))
		return -1;
	CAmdEdt_ComboBox* pCmb = (CAmdEdt_ComboBox*)Get().FindExtra((HWND)widgetHwnd);
	return (pCmb != NULL) ? pCmb->GetCurSelItem() : -1;
}
void CAmdEdt_PluginWidgets::ComboSetSel(void* widgetHwnd, int iSel)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd == NULL || !::IsWindow((HWND)widgetHwnd))
		return;
	CAmdEdt_ComboBox* pCmb = (CAmdEdt_ComboBox*)Get().FindExtra((HWND)widgetHwnd);
	if (pCmb != NULL)
		pCmb->SetCurSel(iSel);
}
int CAmdEdt_PluginWidgets::GetCheck(void* widgetHwnd)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd == NULL || !::IsWindow((HWND)widgetHwnd))
		return 0;
	std::map<HWND, CButton*>::iterator it = Get().m_objs.find((HWND)widgetHwnd);
	if (it == Get().m_objs.end() || it->second == NULL)
		return 0;
	return ((CAmdEdt_RadioBtn*)it->second)->GetCheck();
}
void CAmdEdt_PluginWidgets::SetCheck(void* widgetHwnd, int nCheck)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetHwnd == NULL || !::IsWindow((HWND)widgetHwnd))
		return;
	std::map<HWND, CButton*>::iterator it = Get().m_objs.find((HWND)widgetHwnd);
	if (it != Get().m_objs.end() && it->second != NULL)
		((CAmdEdt_RadioBtn*)it->second)->SetCheck(nCheck);
}

void CAmdEdt_PluginWidgets::AddRadioSibling(void* widgetA, void* widgetB)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (widgetA == NULL || widgetB == NULL)
		return;
	std::map<HWND, CButton*>& objs = Get().m_objs;
	std::map<HWND, CButton*>::iterator ia = objs.find((HWND)widgetA);
	std::map<HWND, CButton*>::iterator ib = objs.find((HWND)widgetB);
	if (ia == objs.end() || ib == objs.end() || ia->second == NULL || ib->second == NULL)
		return;
	((CAmdEdt_RadioBtn*)ia->second)->AddSibling((CAmdEdt_RadioBtn*)ib->second);
}





LRESULT CALLBACK CAmdEdt_PluginWidgets::ParentRouteProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                                        LPARAM lParam, UINT_PTR uIdSubclass,
                                                        DWORD_PTR )
{
	CAmdEdt_PluginWidgets& self = CAmdEdt_PluginWidgets::Get();

	if (uMsg == WM_DRAWITEM)
	{
		LPDRAWITEMSTRUCT pDIS = (LPDRAWITEMSTRUCT)lParam;
		std::map<HWND, CButton*>::iterator it = self.m_objs.find(pDIS->hwndItem);
		if (it != self.m_objs.end() && it->second != NULL)
		{
			
			AFX_MANAGE_STATE(AfxGetAppModuleState());
			it->second->DrawItem(pDIS);
			return TRUE;                 
		}
		return TRUE;                     
	}
	if (uMsg == WM_NCDESTROY)
	{
		self.m_parents.erase(hWnd);
		::RemoveWindowSubclass(hWnd, &ParentRouteProc, uIdSubclass);
	}

	return ::DefSubclassProc(hWnd, uMsg, wParam, lParam);
}




LRESULT CALLBACK CAmdEdt_PluginWidgets::ChildCleanupProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                                          LPARAM lParam, UINT_PTR uIdSubclass,
                                                          DWORD_PTR )
{
	const LRESULT lr = ::DefSubclassProc(hWnd, uMsg, wParam, lParam);

	if (uMsg == WM_NCDESTROY)
	{
		CAmdEdt_PluginWidgets& self = CAmdEdt_PluginWidgets::Get();
		std::map<HWND, CButton*>::iterator it = self.m_objs.find(hWnd);
		if (it != self.m_objs.end())
		{
			delete it->second;           
			self.m_objs.erase(it);
		}
		std::map<HWND, CWnd*>::iterator it2 = self.m_wndExtra.find(hWnd);
		if (it2 != self.m_wndExtra.end())
		{
			delete it2->second;
			self.m_wndExtra.erase(it2);
		}
		::RemoveWindowSubclass(hWnd, &ChildCleanupProc, uIdSubclass);
	}
	return lr;
}

void CAmdEdt_PluginWidgets::DestroyAll()
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	
	std::map<HWND, CButton*>::iterator it = m_objs.begin();
	while (it != m_objs.end())
	{
		HWND h = it->first;
		++it;
		if (::IsWindow(h))
			::DestroyWindow(h);
	}
	m_objs.clear();
	m_parents.clear();
}
