#pragma once

#include "../floatwnd/CMyComboBox.h"

class CAmindPDFDoc;
class iAmdEdt_Document;
class CPDFRightTransPane;



class CAmdEdt_TranslateView : public CView
{

public:
	CAmdEdt_TranslateView();
	virtual ~CAmdEdt_TranslateView();
	void SetTransPageViewTool(iAmdEdt_PageView* pPageView, iAmdEdt_Tool* pTool) {
		m_pPageView = pPageView; m_pTool = pTool;
	}
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void CalcLayoutSize(int& width, int& height);
	void DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc);

public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CView* m_pLeftNavView;
	CToolTipCtrl m_TipCtrl;
protected:
	void LoadTextFont(int weight, float zoom);
protected:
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
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	
	
	
	

	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);


	afx_msg void OnEditUndo();
	afx_msg void OnEditRedo();

	afx_msg void OnCopySrc();
	afx_msg void OnCopyResult();
	afx_msg void OnCopyAll();
	afx_msg void OnLockResult();
	afx_msg void OnTransMode();
	afx_msg void OnTransZoom();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	iAmdEdt_PageView* m_pPageView;
	iAmdEdt_Tool* m_pTool;

	CFont m_fontResult;
	
	CPDFRightTransPane* m_pTransPane;
	CString m_csSrc;
	
	BOOL m_bLoceTransResult;
	float m_fZoomText;

	BOOL m_bInitUI;
	int m_iEngine;
	int m_iLanFrom;
	int m_iLanTo;
};