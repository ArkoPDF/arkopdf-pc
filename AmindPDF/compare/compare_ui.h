#pragma once






#include "../Resource.h"
#include "../redact/redact_ui.h"
#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"
#include "compare_engine.h"

#include <vector>

class IPDF_Document;
class IPDF_DIBitmap;

namespace compare {


#define WM_COMPARE_AI_DONE (WM_APP + 0x51)

#define WM_COMPARE_AI_PROGRESS (WM_APP + 0x53)


bool StartAiCompare(HWND hNotify, const CString& oldPath, const CString& newPath);

void CancelAiCompare(HWND hNotify);

bool TakeAiCompareResult(LPARAM lParam, AiCompareResult* out);


struct AiChange {
	CString type;        
	CString category;    
	CString oldText;
	CString newText;
	CString summary;
	CString risk;
	int pageIndex = -1;
	int region = -1;     
};

struct AiCompareResult {
	bool ok = false;
	bool cancelled = false;
	CString error;
	CString summary;
	std::vector<AiChange> changes;
	std::vector<CString> risks;
};


void MatchAiChangesToRegions(std::vector<AiChange>& changes,
	const std::vector<PageDiff>& pages);

} 



class CCompareSetupDlg : public CDialogEx
{
public:
	enum { IDD = IDD_COMPARE_SETUP };
	CCompareSetupDlg(const CString& currentDocPath, CWnd* parent = NULL);

	compare::CompareOptions m_opt;
	int m_nMode = 0;                 
	CString m_csOldPath, m_csNewPath;
	compare::AiCompareResult m_ai;

protected:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg LRESULT OnAiDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnAiProgress(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

private:
	void Layout(CDC& dc);
	void ResizeToContent();
	void HitTest(CPoint pt, int* action, int* arg) const;
	void PickDoc(BOOL bOld);
	void RefreshDocMeta();
	void StartCompare();
	void DrawDocRow(Graphics& g, CDC& dc, const CRect& rc, BOOL bOld);
	void DrawModeCards(Graphics& g, CDC& dc);

	BOOL m_bAiPending = FALSE;
	int m_nAiDone = 0;
	int m_nAiTotal = 0;
	BOOL m_bCustomModel = FALSE;
	BOOL m_bCheck[4];   
	CString m_csOldMeta, m_csNewMeta;
	int m_nHover = -1;

	CRect m_rcClose;
	CRect m_rcOldRow, m_rcNewRow;
	CRect m_rcPickOld, m_rcPickNew;
	CRect m_rcSwap;
	CRect m_rcModeBasic, m_rcModeAI;
	CRect m_rcFilter[4];
	CRect m_rcAiBuiltin, m_rcAiCustom;
	CRect m_rcCancel, m_rcStart;

	CFont m_fTitle, m_fBold, m_fBody, m_fSmall, m_fTiny;
	int m_nContentH = 0;
};



class CCompareCanvas : public CStatic
{
public:
	CCompareCanvas();
	virtual ~CCompareCanvas();

	void SetData(const CString& oldPath, const CString& newPath,
		const std::vector<compare::PageDiff>* pages, const compare::CompareOptions& opt);
	void SetViewMode(int mode);       
	void SetFilter(int filter);       
	void SetRevisions(const std::vector<compare::PageRevision>* revs);
	void ScrollBy(int dy);
	void GotoRegion(int pageIndex);
	void FocusRegion(int pageIndex, int region);

	int CurrentPage() const { return m_nPage; }

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()

private:
	void EnsureDocs();
	void ReleaseDocs();
	void ReleaseBitmaps();
	void RenderBitmaps();
	int PageCount() const;
	const compare::PageDiff* PageDiffAt(int page) const;
	float ScaleFor(int paneW, int paneH, float pageW, float pageH) const;
	void DrawPage(CDC& dc, int docIndex, int page, const CRect& pane, BOOL bOld);
	void DrawRevisionPage(CDC& dc, const CRect& pane, float scale, float pageH);
	void DrawOverlays(CDC& dc, int page, const CRect& pane, float scale, float pageH, int dropDoc);
	BOOL RectFromPdf(const compare::DiffRegion& r, const CRect& pane, float scale, float pageH, CRect* out) const;
	void ClampScroll();
	void PaintContent(CDC& dc);   

	CString m_csOldPath, m_csNewPath;
	const std::vector<compare::PageDiff>* m_pPages = NULL;
	const std::vector<compare::PageRevision>* m_pRevisions = NULL;
	compare::CompareOptions m_opt;
	int m_nView = 0;
	int m_nFilter = 0;
	int m_nPage = 0;
	int m_nFocusPage = -1;
	int m_nFocusRegion = -1;
	int m_nScrollY = 0;

	IPDF_Document* m_pOldDoc = NULL;
	IPDF_Document* m_pNewDoc = NULL;
	IPDF_DIBitmap* m_pOldBmp = NULL;
	IPDF_DIBitmap* m_pNewBmp = NULL;
	int m_nBmpPage = -1;
	int m_nBmpView = -1;
	int m_nBmpW = 0;
	int m_nBmpH = 0;
};


class CCompareChangeList : public CStatic
{
public:
	CCompareChangeList();
	virtual ~CCompareChangeList();

	void SetData(const std::vector<compare::PageDiff>* pages, const compare::CompareOptions& opt);
	void SetAiResult(const compare::AiCompareResult* ai);
	void SetFilter(int filter);
	void SetSelected(int pageIndex, int region);
	void ScrollBy(int dz);
	int GetSelectedPage() const;
	int GetSelectedRegion() const;

	
	CWnd* m_pNotify = NULL;
	UINT m_uNotifyMsg = 0;

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	DECLARE_MESSAGE_MAP()

private:
	struct Row {
		BOOL header = FALSE;
		int page = 0;
		int region = -1;   
		int focus = -1;    
		int type = 0;
		CString text;
		int height = 0;
	};
	void BuildRows();
	void NotifyParent(int page, int region, int focus);
	void PaintContent(CDC& dc);   

	const std::vector<compare::PageDiff>* m_pPages = NULL;
	const compare::AiCompareResult* m_pAi = NULL;
	compare::CompareOptions m_opt;
	int m_nFilter = 0;
	int m_nSelPage = -1;
	int m_nSelRegion = -1;
	int m_nScroll = 0;
	std::vector<Row> m_rows;
	std::vector<int> m_rowTop;
};


class CAmindPDFView;

void ShowCompareFlow(CAmindPDFView* pView, const CString& currentDocPath);
