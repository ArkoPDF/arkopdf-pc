#pragma once

#include "../Resource.h"
#include "redact_engine.h"
#include "redact_icons.h"

#include <vector>

class CAmdEdt_RedactView;
class CAmindPDFDoc;
class IPDF_Annot;
class CAmdEdt_Edit;




class CRedactPanelDlg : public CWnd
{
	DECLARE_DYNAMIC(CRedactPanelDlg)
public:
	CRedactPanelDlg(CWnd* pParent = NULL);
	virtual ~CRedactPanelDlg();

	BOOL CreatePanel(CWnd* pParent);
	void Refresh(BOOL bForce = FALSE);
	void ApplyAppearanceDlgResult(BOOL bOverlay, const CString& text, COLORREF fill, int fontSize, int align);
	void DoApply();
	void DoSearch();
	void DoAppearance();
	void MarkWholePage();

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnOverlayTextChanged();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

	CAmdEdt_RedactView* Owner();
	CAmindPDFDoc* Doc();
	iAmdEdt_Document* AmdDoc();
	IPDF_Annot* SelectedAnnot();
	RedactMarkInfo* SelectedMark();

	void RebuildMarks();
	void Layout();
	void Draw(Gdiplus::Graphics& g, CDC& dc, const CRect& rcClient);
	void DrawFillSwatches(CDC& dc, Gdiplus::Graphics& g);
	void DrawSuccess(Gdiplus::Graphics& g, const CRect& rcClient);
	int ContentHeight(int cx);
	void EnsureMarkVisible(int index);
	void SetMarksDirty();
	void SelectMark(int index);
	void ToggleOverlay(int on);
	void ApplyOverlayText(const CString& text);
	void SetFill(COLORREF fill);
	void SetOverlayTextToEdit(const CString& text);

	
	enum HitKind
	{
		HIT_NONE = 0,
		HIT_CLOSE,
		HIT_SWATCH,     
		HIT_SWATCH_CUSTOM,
		HIT_SWITCH,
		HIT_CHIP,       
		HIT_MORE,
		HIT_APPLY_ALL,
		HIT_ROW,        
		HIT_ROW_LOCATE,
		HIT_ROW_DELETE,
		HIT_EMPTY_START,
		HIT_CLEAR,
		HIT_APPLY,
		HIT_SUCCESS_REPORT,
		HIT_SUCCESS_AGAIN
	};
	struct HitInfo
	{
		int kind;
		int data;
		HitInfo() : kind(HIT_NONE), data(-1) {}
		HitInfo(int k, int d = -1) : kind(k), data(d) {}
	};
	HitInfo HitTest(const CPoint& pt);

	CAmdEdt_Edit* m_pEdit;
	std::vector<RedactMarkInfo> m_marks;
	int m_nSel;
	int m_nLastCount;
	BOOL m_bUpdating;
	BOOL m_bApplied;
	BOOL m_bTracking;
	int m_nHoverKind;
	int m_nHoverData;
	int m_nScroll;

	
	int m_nAppliedMarks;
	int m_nAppliedPages;
	int m_nAppliedObjects;
	CString m_csBackup;

	
	CRect m_rcClose;
	CRect m_rcStatus;
	CRect m_rcNote;
	CRect m_rcAppearance;
	CRect m_rcMarks;
	CRect m_rcFooter;
	CRect m_rcFill[5];
	CRect m_rcCustom;
	CRect m_rcSwitch;
	CRect m_rcChips[4];
	CRect m_rcMore;
	CRect m_rcApplyAll;
	CRect m_rcRows[256];
	CRect m_rcRowLocate[256];
	CRect m_rcRowDelete[256];
	int m_nRows;
	CRect m_rcEmptyStart;
	CRect m_rcClear;
	CRect m_rcApply;
	CRect m_rcSuccessReport;
	CRect m_rcSuccessAgain;
	int m_nContentH;
};
