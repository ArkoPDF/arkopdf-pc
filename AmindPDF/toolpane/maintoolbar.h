#pragma once
#include "../resource.h"
#include "../titlebar/mainfrm_titlebtns.h"
class CAmdEdt_MainToolGroup;
class CAmdEdt_MainToolBtn;
class CRedactMenuPane;
class CSignatureMenuPane;
namespace softshadow { class CShadowWnd; }

class CMainToolbar : public CWnd
{
public:
	CMainToolbar() noexcept;
	~CMainToolbar();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	BOOL LoadBtns(int iGroup);
	
	void RefreshTheme();
	
	void HideShadow();
	void ShowShadow();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
		
		
	
	
	void CalcSize(int&w, int& h);
	void LayoutBtns();

	







































	BOOL ApplySpaceFit(int nAvailWidth);

	









	void SetBtnBmps(int cmdID, IPDF_DIBitmap* pNormal, IPDF_DIBitmap* pSelBmp);
	void RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar);
	CAmdEdt_MainToolBtn* GetBtn(int iBtn);
	CAmdEdt_MainToolBtn* GetBtnByCmdID(int cmdID);
	void SetMenuProc(int cmdID, _ShowBtnMenu proc);
	void SetBtnBmp(int cmdID, IPDF_DIBitmap* pBmp);
	void UpdateBtn(int cmdID, BOOL bHov, BOOL bSel);
	void RemoveToolTip(int iGroup);
	void UpdateToolTip(int iGroup);
	UINT GetCurrentGroupBtnID();
	
	
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	
	
protected:
	BOOL PreTranslateMessage(MSG* pMsg);
	
	
	CAmdEdt_MainToolBtn* HitTestBtn(CPoint point);
	CAmdEdt_MainToolBtn* GetHoveringBtn();

public:
	



















	void LoadReadTools(CAmdEdt_MainToolGroup* pGroup);
	void LoadEditTools(CAmdEdt_MainToolGroup* pGroup);
	void LoadPagesTools(CAmdEdt_MainToolGroup* pGroup);
	void LoadAnnotTools(CAmdEdt_MainToolGroup* pGroup);
	void LoadProtectTools(CAmdEdt_MainToolGroup* pGroup);
	void LoadConvertTools(CAmdEdt_MainToolGroup* pGroup);

	void LoadToolTools(CAmdEdt_MainToolGroup* pGroup);

	
protected:
	


	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	
	
	DECLARE_MESSAGE_MAP()
protected:
	
	CTypedPtrArray<CPtrArray, CAmdEdt_MainToolGroup*> m_arrToolGroups;
	CRedactMenuPane* m_pRedactMenu;
	CSignatureMenuPane* m_pSignatureMenu;
	int m_iGroup;

	








	CUIntArray m_arrSpaceHiddenIDs;
	
	CMFCToolTipCtrl m_TipCtrl;
	CMFCToolTipInfo m_TipInfo;

	





	softshadow::CShadowWnd* m_pShadow;

	
	void SyncShadow();
};





BOOL AmdToolbarLabelFromCmd(UINT uCmdID, CString& csOut);






BOOL AmdToolbarMenuIconFromCmd(UINT uCmdID, int* pnFamily, int* pnIcon);
