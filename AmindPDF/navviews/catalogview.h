#pragma once
#include "../resource.h"
#include "../AmdEdtLoginDlg.h"
#include"../widgets/treectrl.h"
class CAmindPDFDoc;
class CAmdEdt_PDFView;
class CAmdEdt_TreeCtrl2;
class CAmdEdt_NavTitleWnd;

#define WM_GOTOPAGE_BK	WM_USER + 101
#define WM_BK_ITEM_CHANGED	WM_USER + 102 
#define WM_BK_EDIT_ITEM_END WM_USER+103

class CAmdEdit_TreeCtrlEdit : public CEdit
{
public:
	CAmdEdit_TreeCtrlEdit() {};
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	
	DECLARE_MESSAGE_MAP()
};
class IPDF_Annot;
class iAmdEdt_PageView;
class iAmdEdt_UndoItem;
class CAmdEdt_SetDestDlg : public CDialogEx
{
public:
	CAmdEdt_SetDestDlg(CWnd* pParent = NULL);
	enum { IDD = IDD_SETDEST_PROMPT};
public:
	CWnd* m_pCmdTargetWnd;
	CAmdEdt_TreeCtrl2* m_pDestCtrl;
	IPDF_Annot* m_pAnnot;
	iAmdEdt_PageView* m_pPageView;
	iAmdEdt_UndoItem* m_pAnnotUndoItem;
	BOOL m_bModifyAnnot;
	int m_iDestPage;
	float m_fZoom;
	float m_xStart;
	float m_yStart;
protected:
	CAmdEdt_LoginButton m_btnOK;
	
	CAmdEdt_LoginButton m_btnCancel;
	IPDF_DIBitmap* m_pBmpIcon;
	virtual void DoDataExchange(CDataExchange* pDX);	

	
	
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
protected:
	
	afx_msg void OnDestroy();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	
	DECLARE_MESSAGE_MAP()
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();


protected:
	afx_msg void OnNcPaint();
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg BOOL OnNcActivate(BOOL bActive);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseLeave();
	afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();

	HBRUSH m_hBg;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;

	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
};









































































class CAmdEdt_NavCatalogView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_NavCatalogView)
public:

	CAmdEdt_NavCatalogView();
	virtual ~CAmdEdt_NavCatalogView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void LoadCatalog();
	IPDF_BookmarkTree* GetBookmarkTree() { return m_pBookmarkTree; }
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pRightPanleView;
	CAmdEdt_PDFView* m_pPDFView;
	CAmdEdt_NavTitleWnd* m_pTitleWnd;

	CAmdEdt_TreeCtrl2* GetTreeCtrl() { return &m_TreeCtrl; }
	void OnReOpenPDF();
	int AddBookmark(int iPage, const CString& csTitle, float x, float y, float z);
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnFilePrint();
	afx_msg LRESULT OnSelBookmarkItem(WPARAM wParam, LPARAM lParam);
	
	
	afx_msg void OnKillFocus(CWnd* pNewWnd);

	
	DECLARE_MESSAGE_MAP()
public:
	
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	

	CAmdEdt_TreeCtrl2 m_TreeCtrl;
	BOOL m_bLoadCatalog;
	IPDF_BookmarkTree* m_pBookmarkTree;

	friend class CAmdEdt_TreeCtrl2;
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};