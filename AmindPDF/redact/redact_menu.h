#pragma once

#include "../Resource.h"





#define ID_REDACT_MENU_PAGE       33128
#define ID_REDACT_MENU_APPLY      33129
#define ID_REDACT_MENU_SEARCH     33130
#define ID_REDACT_MENU_APPEARANCE 33131
#define ID_REDACT_MENU_TOGGLE     33132

class CRedactMenuPane : public CWnd
{
public:
	CRedactMenuPane();
	virtual ~CRedactMenuPane();

	BOOL CreatePane(CWnd* pParent);
	void SetMarkCount(int nCount);

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnCancelMode();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()

	int HitTest(const CPoint& pt) const;
	CRect ItemRect(int nIndex) const;
	void HidePane();

	int m_nHover;
	int m_nCount;
	BOOL m_bTracking;
};
