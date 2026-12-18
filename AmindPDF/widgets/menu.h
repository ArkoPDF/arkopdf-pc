#pragma once
#include <afxwin.h>
#include <afxtempl.h>
#include "../dlg_widgets.h"


class IPDF_DIBitmap;
class CAmdEdt_ScrollBar;
class CAmdEdt_MenuItem : public CAmdEdt_DropItem
{
public:
	CAmdEdt_MenuItem();
	virtual ~CAmdEdt_MenuItem();

	void SetIcon(IPDF_DIBitmap* pBmp, BOOL bDelByItem) {
		m_pBmp = pBmp; m_bDelBmp = bDelByItem;
		UseIcon(TRUE);
	}
	void SetIconSel(IPDF_DIBitmap* pBmpSel, BOOL bDelByItem) {
		m_pBmpSel = pBmpSel; m_bDelBmpSel = bDelByItem;
		UseIcon(TRUE);
	}
	void SetCheckClrs(Color clrCheckBtn, Color clrTextSel) { m_clrCheckBtn = clrCheckBtn; m_clrTextSel = clrTextSel; }
	IPDF_DIBitmap* GetIcon() { return m_pBmp; }
	IPDF_DIBitmap* GetSubItemIcon(int i) { return ((CAmdEdt_MenuItem*)m_arrSubItems[i])->GetIcon(); }
	virtual CAmdEdt_DropItem* AddSubItems(const CString& csSub, UINT uID);
	virtual void DrawItem(CDC* pDC, int nOffsetY);
	virtual void CalcSize(CDC* pDC, int& w, int& h);
protected:
	IPDF_DIBitmap* m_pBmp;
	IPDF_DIBitmap* m_pBmpSel;
	BOOL m_bDelBmp;
	BOOL m_bDelBmpSel;
	Color m_clrCheckBtn;
	
};

class CAmdEdt_Menu : public CAmdEdt_DropWnd
{
public:
	CAmdEdt_Menu(CWnd* pParent, UINT uMenuID);
	virtual ~CAmdEdt_Menu();
	BOOL TrackPopupMenu(UINT nFlags, int x, int y,
		CWnd* pWnd, LPCRECT lpRect = 0);
	BOOL ShowPopupMenu(UINT nFlags, int x, int y,
		CWnd* pWnd, LPCRECT lpRect = 0);
	UINT EnableMenuItem(UINT nIDEnableItem, UINT nEnable);
	void DeleteMenu(UINT uID);
	void SetSubItemMinWidth(int nWidth) { m_nSubItemMinWidth = nWidth; }
	
	void SetMaxVisibleHeight(int nHeight) { m_nMaxHeight = nHeight; }
	
	void UpdateScrollBar();
	BOOL ScrollBarMessage(UINT uMsg, UINT nFlags, CPoint point);
	void SetItemIcon(UINT uID, IPDF_DIBitmap* pIcon, BOOL bDelByItem);
	void SetItemIconSel(UINT uID, IPDF_DIBitmap* pSelIcon, BOOL bDelByItem);
	void UseIcon(BOOL bUseIcon);
	void AppendMenuItem(const CString& csTitle, UINT uItemID);
	




	CAmdEdt_DropItem* InsertItem(int nIndex, const CString& csTitle);
	





	void RemoveAllTopItems();
	
	CAmdEdt_DropItem* FindTopLevelParentOfSubID(UINT uID);
	
	void AddReleaseCaptureWnd(CWnd* pWnd);
	void SetCheckClrs(Color clrCheckBtn, Color clrTextSel);

	
public:
	
		
	enum { IDD = IDD_DROPWND_BASE };
	


	virtual CAmdEdt_DropItem* AddItem(const CString& csItem);
protected:
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	CWnd* GetToReleaseCaptureWnd(CPoint point);
	BOOL DoMsgToReleaseCaptureWnd(UINT msg, UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	
	void LoadMenu();
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnCancelMode();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	
	DECLARE_MESSAGE_MAP()

public:
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
protected:
	UINT m_uMenuID;
	UINT m_nFlags;
	int m_nSubItemMinWidth;
	int m_nMaxHeight;
	CAmdEdt_ScrollBar* m_pVScrollBar;
	BOOL m_bScrollBarPressed;	
	
	CTypedPtrArray<CPtrArray, CWnd*> m_lsToReleaseWnd;
	void LoadFromMenu(CMenu* pMenu, CAmdEdt_MenuItem* pItem);
	
	
};




















































