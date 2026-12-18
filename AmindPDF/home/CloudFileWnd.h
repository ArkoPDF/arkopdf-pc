#pragma once
class CAmdEdt_CloudFileList;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;

class CAmdEdt_CloudFileWnd : public CWnd
{
public:
	CAmdEdt_CloudFileWnd();
	~CAmdEdt_CloudFileWnd();

	void OnAfterLogout();
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnUploadFile();
	DECLARE_MESSAGE_MAP()
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
	void CheckStarredFiles();
protected:
	CFont m_fontBlockTitle;
	CFont m_fontOpenTip;
	CRect m_rcUploadBlock;
	CRect m_rcListItems;
	BOOL m_bHovringFileOpenBlock;
	BOOL m_bClickFileOpenBlock;
	CAmdEdt_TitleBtn* m_pCurMouseOverBtn;
	IPDF_DIBitmap* m_pUpBmp;
	CAmdEdt_CloudFileList* m_pFileList;
	CAmdEdt_ToolBtnGroup* m_pUploadGroup;
};