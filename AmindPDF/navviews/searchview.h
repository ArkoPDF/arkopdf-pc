#pragma once
#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"
class CAmindPDFDoc;
class CAmdEdt_NavSearchingView;
class CAmdEdt_NavTitleWnd;

class CNavSearchPanel : public CDialogEx
{
public:
	CNavSearchPanel(CAmdEdt_NavSearchingView* pView, CWnd* pParent = nullptr);   
	virtual ~CNavSearchPanel();
	enum { IDD = IDD_NAVSEARCHPANEL};

	

	CAmdEdt_Edit m_edtSearchWhat;

	CAmdEdt_CheckBtn m_chckCase;
	CAmdEdt_CheckBtn m_chckWord;
	CAmdEdt_CheckBtn m_chckComment;
	HBRUSH m_hBgBrush;
	CFont m_fontItem;
	CFont m_fontItem2;
	CString m_csSearchWhat;

	BOOL m_bCase;
	BOOL m_bWord;
	BOOL m_bComments;

	CRect m_rcBtnSch;
	BOOL m_bOveringBtnSch;
	CPoint m_ptLBtnDown;
protected:
	void _CalcSchBtnPos();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnClickSearch();
	afx_msg void OnCheckCase();
	afx_msg void OnCheckWord();
	afx_msg void OnCheckComments();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

	BOOL m_bEditHovering;
	CAmdEdt_NavSearchingView* m_pSearchView;
};
struct _ReplaceParaInfo {
	CUIntArray arrCarets;
	IPDF_Paragraph* m_pPara;
};



















class CNavSearchReplacePanel : public CDialogEx
{
public:
	CNavSearchReplacePanel(CAmdEdt_NavSearchingView* pView, CWnd* pParent = nullptr);   
	virtual ~CNavSearchReplacePanel();
	enum { IDD = IDD_NAV_SRCH_REPLACE};

	void SetStartPage(int iPage);
	void ReplaceAll_Page(int iPage);
	int GetTotalReplaced() const { return m_nTotalReplaced; }
	void DoItemReplace(_ReplaceParaInfo* pItem);
	CAmdEdt_Edit m_edtSearchWhat;
	CAmdEdt_CheckBtn m_chckCase;
	CAmdEdt_CheckBtn m_chckWord;
	CAmdEdt_LoginButton m_btnFindPrev;
	CAmdEdt_LoginButton m_btnFindNext;

	CAmdEdt_Edit m_edtReplace;
	CAmdEdt_LoginButton m_btnReplace;
	CAmdEdt_LoginButton m_btnReplaceAll;
	HBRUSH m_hBgBrush;
	CFont m_fontItem;
	CFont m_fontItem2;
	CString m_csSearchWhat;
	CString m_csReplaceWith;

	BOOL m_bCase;
	BOOL m_bWord;

public:
	void SetFontInfo(const CString& csFontName, float font_size, unsigned int font_clr, int nBold, int nItalic)
	{
		m_bAuto = TRUE;
		m_csFontName = csFontName;
		m_font_size = font_size;
		m_font_clr = font_clr;
		m_nBold = nBold;
		m_nItalic = nItalic; 
	}
	afx_msg void OnBtnClickReplaceAll();
protected:
	void GetReplaceFont(const CString& csRepalce, int iStartCaret, int iEndCaret, IPDF_Paragraph* pPara);
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	afx_msg void OnCheckCase();
	afx_msg void OnCheckWord();

	afx_msg void OnBtnClickFindNext();
	afx_msg void OnBtnClickFindPrev();
	afx_msg void OnBtnClickReplace();
	
	afx_msg void OnEnChangeEditSearchwhat();
	afx_msg void OnEnChangeEditReplace();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

	BOOL m_bEditHovering;
	BOOL m_bReplaceEditHovering;
	CAmdEdt_NavSearchingView* m_pSearchView;
	int m_iPage;
	int m_iFindPos;
	IPDF_PageText* m_pTextPage;
	PDSDK_FloatRect m_rcFirst;
	PDSDK_FloatRect m_rcLast;
	int m_nTotalReplaced;
	IPDF_Font* m_pLastAddedFont;

	
	CString m_csFontName;
	float m_font_size;
	unsigned int m_font_clr;
	int m_nBold;
	int m_nItalic;
	BOOL m_bAuto;
public:
	
};
class CAmdEdt_FindResultView;
class CAmdEdt_NavSearchingView : public CView, public iAmdEdt_PageEvent
{
	DECLARE_DYNCREATE(CAmdEdt_NavSearchingView)
public:

	CAmdEdt_NavSearchingView();
	virtual ~CAmdEdt_NavSearchingView();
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
	void OnSearch(const CString& csFind, BOOL bCase, BOOL bWord, BOOL bComments);
	void OnSearchReplace(const CString& csFind, const CString& csReplace,BOOL bCase, BOOL bWord, BOOL bComments);
	void OnSearchAdvance(const CString& csFind, BOOL bCurDoc, BOOL bAllOpenDoc, const CString& csFolder);
	void OnShowSearchWnd();
	void OnShowReplaceWnd();
	
	int GetSearchResultCount(int nMs);
	
	int GetReplaceCount();
	void SetFontInfo(const CString& csFontName, float font_size, unsigned int font_clr, int nBold, int nItalic)
	{
		m_bAuto = TRUE;
		m_csFontName = csFontName;
		m_font_size = font_size;
		m_font_clr = font_clr;
		m_nBold = nBold;
		m_nItalic = nItalic; 
	}
public:
	
	virtual void OnGotoPage(int iPage);
	virtual void OnPageContentChange(iAmdEdt_Document *pDoc, const CUIntArray &arrPages);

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
	afx_msg void OnEditRedo();
	afx_msg void OnUpdateEditRedo(CCmdUI *pCmdUI);
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditUndo(CCmdUI *pCmdUI);
	DECLARE_MESSAGE_MAP()
protected:
	CAmindPDFDoc* m_pAmdEdtDoc;
	CNavSearchPanel* m_pSearchPanel;
	CNavSearchReplacePanel* m_pReplacePanel;
	CAmdEdt_FindResultView* m_pFindResultView;

	
	CString m_csFontName;
	float m_font_size;
	unsigned int m_font_clr;
	int m_nBold;
	int m_nItalic;
	BOOL m_bAuto;
};