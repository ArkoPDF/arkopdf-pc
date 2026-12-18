#pragma once

class CAmindPDFDoc;
class iAmdEdt_Document;

struct _MatchTextInfo_InShowLine_ {
	int iMatchStart;
	int iMatchEnd;
	_MatchTextInfo_InShowLine_() {
		iMatchStart = -1; iMatchEnd = -1;
	}
};
struct _ShowLineInfo {
	int iStartChar;
	int iEndChar;
	CTypedPtrArray <CPtrArray, _MatchTextInfo_InShowLine_*> m_lsMachInfos;
	_ShowLineInfo() {
		iStartChar = -1; iEndChar = -1;
	}
	~_ShowLineInfo() {
		int nInfos = m_lsMachInfos.GetSize();
		for (int i = 0; i < nInfos; i++) {
			_MatchTextInfo_InShowLine_* pInfo = m_lsMachInfos[i];
			if (pInfo) {
				delete pInfo;
			}
		}
	}
};

struct _FindResult_Item_ {
	CString m_csAbstractText;
	CTypedPtrArray <CPtrArray, PDSDK_FloatRect*> m_lsRects;
	CTypedPtrArray <CPtrArray, _ShowLineInfo*> m_lsShowLines;
	ANNNOT_HANDLER m_AnnotHandler;
	_FindResult_Item_() {
		m_nLinesHeight = 0;
		m_iPage = -1;
		m_AnnotHandler = 0;
	}
	~_FindResult_Item_();
	void CalcShowInfo(CDC* pDC, CFont* pFont, int MaxWidth, const CString& csFind);
	void Draw(CDC* pDC, CFont* pFont, BOOL bInVisPage, BOOL bHilight, int line_space, int xOffset, int yOffset);
	void DrawLine(const _ShowLineInfo* pLineInfo, CDC* pDC, CFont* pFont, BOOL bInVisPage, int xStart, int yStart, CRect& rcOut);

	CRect m_rect;
	int m_nLinesHeight;
	int m_iPage;

};
#define FINDITEM_MAXHEIGHT  80
#define WM_USR_ADDRESULT_ITEM	WM_USER+101
class CAmdEdt_FindResultView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_FindResultView)
public:
	CAmdEdt_FindResultView();
	virtual ~CAmdEdt_FindResultView();
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void CalcLayoutSize(int& width, int& height);

	
	void StartSearch(const CString& csFind, BOOL bCase, BOOL bWord, BOOL bComments);
	void CancelSearch();
	BOOL SearchInPage(int iPage, const CString csFind, BOOL bCase, BOOL bWord, BOOL bComments);
	BOOL IsSearchingCanceled() { return m_bSerchCancel; }
	CString GetFindWhat() { return m_csFind; }
	void GetFindFlags(BOOL& bCase, BOOL& bWord, BOOL& bComments) {
		bCase = m_bCase; bWord = m_bWord; bComments = m_bComments;
	}
	void ClearResults();
	
	int WaitAndGetResultCount(int nMs);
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
	CView* m_pLeftNavView;
	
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

	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	
	afx_msg LRESULT OnUserAddFindResultItem(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
protected:
	void AddSearchedItem(_FindResult_Item_* pItem);
	void SetScrolls();
	_FindResult_Item_* HitTestItem(const CPoint& point);
	CString m_csFind;
	BOOL m_bCase;
	BOOL m_bWord;
	BOOL m_bComments;
	CTypedPtrArray <CPtrArray, _FindResult_Item_*> m_lsFindItems;
	BOOL m_bSerchCancel;
	CWinThread* m_pSearchThread;
	_FindResult_Item_* m_pCurHoveringItem;
	_FindResult_Item_* m_pLBtnDownItem;

	int m_iVisItemStart;
	int m_iVisItemEnd;

	CAmindPDFDoc* m_pAmdEdtDoc;
	CFont m_fontResult;
};