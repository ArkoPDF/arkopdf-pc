#pragma once


class CImgSignWnd : public CWnd
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
public:
	CImgSignWnd();
	~CImgSignWnd();
	DECLARE_DYNCREATE(CImgSignWnd)
public:
	CImage m_image;
	void SetImage(const CString& csImg);
	
	
protected:
	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	
	DECLARE_MESSAGE_MAP()
};