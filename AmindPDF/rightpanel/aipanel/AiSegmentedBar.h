#pragma once

#include <afxwin.h>
#include <vector>






























namespace aipanel
{


class ISegmentHost
{
public:
	virtual ~ISegmentHost() {}
	
	virtual void OnSegmentClick(int nIndex) = 0;
};

class SegmentedBar : public CWnd
{
public:
	enum {
		ITEM_CHAT = 0,      
		ITEM_PDFCHAT = 1,   
		ITEM_SUMMARY = 2,   
		ITEM_MINDMAP = 3,   
		ITEM_COUNT = 4,
		
		SPLIT_AFTER = 2,
	};

	SegmentedBar();
	virtual ~SegmentedBar();

	BOOL Create(CWnd* pParent, UINT nId);
	void SetHost(ISegmentHost* pHost) { m_pHost = pHost; }

	


	void SetCurrent(int nIndex);

	
	void SetLabels(const CString* pLabels, int nCount);

	
	int CalcHeight(int nWidth) const;

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()

private:
	
	void Layout();
	
	int  HitTest(CPoint pt) const;

	CString       m_csClassName;   
	ISegmentHost* m_pHost;
	int           m_nCurrent;
	int           m_nHover;       
	BOOL          m_bPressed;
	CString       m_labels[ITEM_COUNT];
	std::vector<CRect> m_rcItems;
	CRect         m_rcSplit;       
	BOOL          m_bShowLabels;
	BOOL          m_bSplitVisible;
	int           m_nRowH;
};

} 
