#pragma once
#include "../titlebar/mainfrm_titlebtns.h"

class CAmindPDFDoc;
class iAmdEdt_Document;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;
class CAmdEdt_TextFormatGroup;

struct _PlaceSign_Item {
	CString m_csSignFile;
	CRect m_rcItem;

	IPDF_DIBitmap* m_pPageBmp;

	void Draw(CDC* pDC, BOOL bHilight, BOOL bSel);
	void LoadBmp();

	_PlaceSign_Item() {
		m_pPageBmp = NULL;
	}
	~_PlaceSign_Item() {
		if (m_pPageBmp) {
			m_pPageBmp->Release();
		}
	}
};

class CAmdEdt_PlaceSignView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_PlaceSignView)
public:
	CAmdEdt_PlaceSignView();
	virtual ~CAmdEdt_PlaceSignView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void CalcLayoutSize(int& width, int& height);
	void AddPlaceSign(const CString& csSign, BOOL bSetSel = FALSE);
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CFont m_fontTitle;
protected:
	void LayoutItems();
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pFindGroup);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnNewSign();
	afx_msg void OnDelSign();
	afx_msg void OnEditUndo();
	afx_msg void OnEditRedo();
	DECLARE_MESSAGE_MAP()
protected:
	void SetScrolls();
	_PlaceSign_Item* HitTestItem(const CPoint& point, int& iItem);
	CTypedPtrArray <CPtrArray, _PlaceSign_Item*> m_lsSignItems;
	_PlaceSign_Item* m_pCurHoveringItem;
	_PlaceSign_Item* m_pLBtnDownItem;
	int m_iCurSelItem;

	CAmindPDFDoc* m_pAmdEdtDoc;

	CAmdEdt_ToolBtnGroup* m_pToolGroup;
	CAmdEdt_TitleBtn* m_pCurHoveringBtn;
};

class CAmdEdt_PlaceSignBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_PlaceSignBtn();
	virtual ~CAmdEdt_PlaceSignBtn();


	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	void SetBorderInfo(BOOL bRound, BOOL bDrawBorder) { m_bRound = bRound; m_bDrawBorder = bDrawBorder; }
	
	
	

protected:
	BOOL m_bRound;
	BOOL m_bDrawBorder;
};