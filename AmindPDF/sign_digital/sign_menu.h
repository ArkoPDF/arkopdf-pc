#pragma once

#include "../Resource.h"


class CSignatureMenuPane : public CWnd
{
public:
	CSignatureMenuPane();
	virtual ~CSignatureMenuPane();

	BOOL CreatePane(CWnd* pParent);

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnCancelMode();
	DECLARE_MESSAGE_MAP()

	int HitTest(const CPoint& pt) const;
	CRect ItemRect(int nIndex) const;
	void HidePane();

	int m_nHover;
	BOOL m_bTracking;
};
