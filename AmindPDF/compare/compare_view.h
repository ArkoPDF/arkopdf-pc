#pragma once





#include "../Resource.h"
#include "compare_ui.h"
#include "compare_engine.h"

#include <vector>

class CAmindPDFView;


#define WM_COMPARE_CLOSE (WM_APP + 0x60)

class CAmdEdt_CompareView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_CompareView)
public:
	CAmdEdt_CompareView();
	virtual ~CAmdEdt_CompareView();

	void SetBackTarget(CWnd* pBack) { m_pBack = pBack; }
	void SetResult(const CString& oldPath, const CString& newPath,
		const std::vector<compare::PageDiff>* pages,
		const std::vector<compare::PageRevision>* revisions,
		const compare::CompareOptions& opt,
		const compare::AiCompareResult* ai);

	void RefreshLayout();
	void ScrollCanvas(int dy);

	virtual void OnDraw(CDC* ) {}

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClose();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg LRESULT OnListSel(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

private:
	void LayoutChildren();
	void UpdateSelection();
	void StepRegion(int dir);
	void ExportReport();
	void ExportMergedPdf();
	void ExportTextReport();
	void ApplyFilter(int filter);

	
	void DrawToolbar(CDC& dc);
	void DrawPanelChrome(CDC& dc);
	void HitTest(int x, int y, int* action, int* arg) const;

	CWnd* m_pBack = NULL;
	CString m_csOldPath, m_csNewPath;
	std::vector<compare::PageDiff> m_pages;
	std::vector<compare::PageRevision> m_revisions;
	compare::CompareOptions m_opt;
	compare::AiCompareResult m_ai;
	BOOL m_bHasAi = FALSE;

	CCompareCanvas* m_pCanvas = NULL;
	CCompareChangeList* m_pList = NULL;

	int m_nView = 0;    
	int m_nFilter = 0;  
	int m_nSelPage = -1;
	int m_nSelRegion = -1;
	int m_nHover = -1;

	CFont m_fontUi;     
	CFont m_fontBold;   
	CFont m_fontSmall;  

	
	CRect m_rcSeg[3];
	CRect m_rcPrev;
	CRect m_rcNext;
	CRect m_rcExport;
	CRect m_rcClose;
	CRect m_rcChip[4];
	int m_nChipBase = 0;
};
