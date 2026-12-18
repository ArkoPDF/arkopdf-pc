



#pragma once

class CChildFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CChildFrame)
public:
	CChildFrame() noexcept;
	CString			GetPDFDocName();
	void SetAmdEdtView(CView* pView) { m_pAmdEdtView = pView; }
	CView* GetAmdEdtView() { return m_pAmdEdtView; }

protected:
	CSplitterWndEx m_wndSplitter;
	CView* m_pAmdEdtView;
public:


public:


	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual CDocument* GetActiveDocument();

public:
	virtual ~CChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual void ActivateFrame(int nCmdShow = -1);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnChildActivate();
	afx_msg void OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
	afx_msg void OnClose();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	afx_msg LRESULT OnMdiMaximize(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnDocActiveAsync(WPARAM wParam, LPARAM lParam);
};
