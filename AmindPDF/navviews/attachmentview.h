#pragma once
class IPDF_AttachmentMgr;
class CAmindPDFDoc;
class CAmdEdt_PDFView;
class CAmdEdt_NavTitleWnd;
class CAmdEdt_AttachmentItem {
public:
	CAmdEdt_AttachmentItem(IPDF_AttachmentMgr* pMgr, int iFile);
	~CAmdEdt_AttachmentItem();
	
	void CalcItemHeight(CDC* pDC, int w, int& height);
	void SetRect(const CRect& rect) { m_rect = rect; }
	CRect GetRect() { return m_rect; }

	void DrawItem(CDC* pDC, int nOffsetY);
	BOOL PtInItem(const CPoint& point) { return m_rect.PtInRect(point); }

	void SetPressed(BOOL bPressed) { m_bPressed = bPressed; }
	BOOL IsPressed() { return m_bPressed; }
	void SetHovering(BOOL bHovering) { m_bHovering = bHovering; }
	BOOL IsHovering() { return m_bHovering; }
	void SetCheck(BOOL bCheck) { m_bCheck = bCheck; }
	BOOL IsCheck() {
		return m_bCheck;
	}

	void SetFont(CFont* pFont, CFont* pTitleFont) { m_pFont = pFont; m_pTitleFont = pTitleFont; }
	void SetIcon(IPDF_DIBitmap* pIcon) { m_pIcon = pIcon; }

	void Reset(IPDF_AttachmentMgr* pMgr, int iFile) {
		m_pAttachMgr = pMgr; m_iFile = iFile;
	}
	int GetFileIndex() { return m_iFile; }
protected:
	IPDF_AttachmentMgr* m_pAttachMgr;
	int m_iFile;
	CRect m_rect;

	BOOL m_bPressed;
	BOOL	m_bHovering;
	BOOL	m_bCheck;


	CFont* m_pFont;
	CFont* m_pTitleFont;
	IPDF_DIBitmap* m_pIcon;
};


class CAmdEdt_NavAttachmentView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_NavAttachmentView)
public:

	CAmdEdt_NavAttachmentView();
	virtual ~CAmdEdt_NavAttachmentView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	CAmdEdt_PDFView* m_pPDFView;
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pRightPanleView;
	CAmdEdt_NavTitleWnd* m_pTitleWnd;
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

	void LayoutItems();
	void DeleteAttatchment(int iFile);
	void AddAttachment();
	void OpenAttachment();
	void SaveAttachment(const CString& csPath);

	void OnNavAddAttach();
	void OnNavOpenAttach();
	void OnNavEditDescription();
	void OnNavSaveAttach();
	void OnNavDeleteAttach();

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
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	
	
	afx_msg void OnFilePrint();
	afx_msg void OnEditRedo();
	afx_msg void OnUpdateEditRedo(CCmdUI *pCmdUI);
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditUndo(CCmdUI *pCmdUI);
	DECLARE_MESSAGE_MAP()
	CAmdEdt_AttachmentItem* HiTestAttchItem(CPoint point);
public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	IPDF_AttachmentMgr* m_pFileMgr;
	CTypedPtrArray<CPtrArray, CAmdEdt_AttachmentItem*> m_lsItems;
	CAmdEdt_AttachmentItem* m_pSelItem;
	CAmdEdt_AttachmentItem* m_pHoveringItem;
	int m_nOffsetY;

	CFont m_fontItemTitle;
	CFont m_fontItemDesc;
	IPDF_DIBitmap* m_pFileIcon;
};