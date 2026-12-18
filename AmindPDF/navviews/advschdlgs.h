#pragma once

#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"
class CAdvSch_SchDlg;
class CAdvSch_SchResultDlg;
class CAdvSch_ReplaceDlg;
class CAdvResultView;
class CAmdEdt_SearchTitleWnd;
class CAdvSchDlg : public CDialogEx
{
public:
	CAdvSchDlg(CWnd* pParent = nullptr);   
	virtual ~CAdvSchDlg();
	enum { IDD = IDD_ADVSEARCH};
	void SetOwnerWnd(CAmdEdt_SearchTitleWnd* pWnd) { m_pOwnerWnd = pWnd; }
	void StartSearch();
	void NewSearch();
	void OnChiledCancel();

	void Init(const CString& csFind, BOOL bCurDoc, BOOL bAllOpenDoc, const CString& csFolder)
	{
		m_csFindWhat = csFind;
		m_csFolder = csFolder;
		m_bCurDoc = bCurDoc;
		m_bAllOpenDoc = bAllOpenDoc;
		m_bAutoAiJob = TRUE;
	}
protected:
	virtual BOOL OnInitDialog();


	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()

protected:
	CAdvSch_SchDlg* m_pSchDlg;
	CAdvSch_SchResultDlg* m_pResultDlg;
	CAdvSch_ReplaceDlg* m_pReplaceDlg;
	CAmdEdt_SearchTitleWnd* m_pOwnerWnd;

	CString m_csFindWhat;
	CString m_csFolder;
	BOOL m_bCurDoc;
	BOOL m_bAllOpenDoc;
	BOOL m_bAutoAiJob;
};

class CAdvSch_SchDlg : public CDialogEx
{
public:
	CAdvSch_SchDlg(CWnd* pParent = nullptr);   
	virtual ~CAdvSch_SchDlg();
	enum { IDD = IDD_ADVSEARCH_CHILD_SEARCH};


	CAmdEdt_RadioBtn m_rdoCurDoc;
	CAmdEdt_RadioBtn m_rdoAllOpenDoc;
	CAmdEdt_RadioBtn m_rdoFolder;
	CAmdEdt_Edit m_edtFolder;
	CAmdEdt_ImgBtn m_btnBrows;
	CAmdEdt_Edit m_edtSearchWhat;
	
	CAmdEdt_CheckBtn m_chckCase;
	CAmdEdt_CheckBtn m_chckWord;
	CAmdEdt_CheckBtn m_chckComment;
	CAmdEdt_CheckBtn m_chckBm;
	CAmdEdt_CheckBtn m_chckAttch;

	CAmdEdt_LoginButton m_btnSch;
	CAmdEdt_LoginButton m_btnCancel;

	HBRUSH m_hBgBrush;
	CFont m_fontItem;
	CFont m_fontItem2;
	CString m_csSearchWhat;
	CString m_csFolder;
	BOOL m_bCase;
	BOOL m_bWord;
	BOOL m_bComments;
	BOOL m_bBm;
	BOOL m_bAttch;
	int m_nSchType;
	CString GetSchIn();
	BOOL m_bShowFolder;
	void ShowFolderEdit(BOOL bShow);
protected:
	void _CalcSchBtnPos();
	
	virtual void OnCancel();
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
	
	afx_msg void OnBtnClickBrows();
	afx_msg void OnCheckCase();
	afx_msg void OnCheckWord();
	afx_msg void OnCheckComments();
	afx_msg void OnCheckBm();
	afx_msg void OnCheckAttach();
	afx_msg void OnEnChangeEditSearchwhat();

	afx_msg void OnRdoCurDoc();
	afx_msg void OnRdoAllOpenDoc();
	afx_msg void OnRdoSelectFolder();
	DECLARE_MESSAGE_MAP()
	CRect m_rcBtnSch;
	BOOL m_bEditHovering;
	BOOL m_bSchEditHovering;
	CPoint m_ptLBtnDown;
	BOOL m_bOveringBtnSch;
	IPDF_DIBitmap* m_pBmpBrows;
public:
	afx_msg void OnBtnClickSearch();
	
};

class CAdvSch_SchResultDlg : public CDialogEx
{
public:
	CAdvSch_SchResultDlg(CWnd* pParent = nullptr);   
	virtual ~CAdvSch_SchResultDlg();
	enum { IDD = IDD_ADVSEARCH_CHILD_SEARCHRESULT};


	CAmdEdt_LoginButton m_btnNewSch;

	HBRUSH m_hBgBrush;
	CFont m_fontItem;
	CFont m_fontItem2;
	CString m_csSearchWhat;
	CString m_csSearchIn;
	BOOL m_bCase;
	BOOL m_bWord;
	BOOL m_bComments;
	BOOL m_bBm;
	BOOL m_bAttch;
	int m_nSchType;
	CWinThread* m_pSchThread;
	void StartSearch(int nType, const CString& csSchWhat, const CString& csSchIn,
		BOOL bCase, BOOL bWord, BOOL bComments, BOOL bBm, BOOL bAttach);
	void DoSearch_CurDoc();
	void DoSearch_Folder();
	void DoSearch_AllOpenDocs();
protected:
	void SearchDoc(CString& csFile, CString& csPwd);
	void TraverseFolder(const CString& folderPath);
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();

	afx_msg void OnBtnClickNewSearch();
	
	DECLARE_MESSAGE_MAP()
	CString m_csBtnTitle;
	CString m_csSchFormat;
	CString m_csSchResultFormat;
	CAdvResultView* m_pResultView;
	int m_nTotalFile;
	int m_nTotalResult;
	IPDF_DIBitmap* m_pFileIcon;
	IPDF_DIBitmap* m_pTextIcon;
	IPDF_DIBitmap* m_pExpandIcon;
	IPDF_DIBitmap* m_pColIcon;
	BOOL m_bSching;
	BOOL m_bStop;
};
struct _SchResultItem {
	int m_iPage;
	CString m_csAbstractText;
	CTypedPtrArray<CPtrArray, PDSDK_FloatRect*> m_lsRects;
	_SchResultItem() {
		m_iPage = -1; m_pIcon = NULL; m_nStates = 0;
	}
	~_SchResultItem() {
		int nItems = m_lsRects.GetSize();
		for (int i = 0; i < nItems; i++) {
			PDSDK_FloatRect* pItem = m_lsRects[i];
			if (pItem) {
				delete pItem;
			}
		}
		m_lsRects.RemoveAll();
	}
	CRect GetRect() { return m_rect; };
	void SetRect(CRect rc) { m_rect = rc; }
	void SetIcon(IPDF_DIBitmap* pBmp) { m_pIcon = pBmp; }
	virtual void CalcSize(CDC* pDC, int& w, int& h);
	virtual void DrawItem(CDC* pDC, int nOffsetY, const CString& csKey);
	BOOL IsPointIn(CPoint pt) { return m_rect.PtInRect(pt); }
	void SetStates(int n) { m_nStates = n; }
	int GetStates() { return m_nStates; }
	virtual BOOL IsDocLevel() { return FALSE; }
	IPDF_DIBitmap* m_pIcon;
protected:
	CRect m_rect;
	
	int m_nStates;
};
struct _SchResultDocItem : public _SchResultItem {
	CString m_csFile;
	CTypedPtrArray<CPtrArray, _SchResultItem*> m_lsItems;
	_SchResultDocItem() {
		m_bExpand = FALSE; m_pExpandIcon = NULL; m_pCollageIcon = NULL;
	}
	~_SchResultDocItem()
	{
		int nItems = m_lsItems.GetSize();
		for (int i = 0; i < nItems; i++) {
			_SchResultItem* pItem = m_lsItems[i];
			if (pItem) {
				delete pItem;
			}
		}
		m_lsItems.RemoveAll();
	}
	virtual void CalcSize(CDC* pDC, int& w, int& h);
	virtual void DrawItem(CDC* pDC, int nOffsetY, const CString& csKey);
	BOOL IsExpand() { return m_bExpand; }
	void SetExpand(BOOL bExpande) { m_bExpand = bExpande; }
	virtual BOOL IsDocLevel() { return TRUE; }
	void SetDropIcon(IPDF_DIBitmap*pExpand, IPDF_DIBitmap* pCol) {
		m_pExpandIcon = pExpand; m_pCollageIcon = pCol;
	}
	CRect GetDropIconArea();
	IPDF_DIBitmap* m_pExpandIcon;
	IPDF_DIBitmap* m_pCollageIcon;
protected:
	
	BOOL m_bExpand;
};
class CAdvResultView : public CWnd
{
public:
	CAdvResultView();
	~CAdvResultView();
	void AddDocItem(_SchResultDocItem* pItem);
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	void SetSchKey(CString cs) { m_csSchWhat = cs; }
	void ClearItems();
	CFont* m_pTextFont;
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	DECLARE_MESSAGE_MAP()
protected:
	_SchResultItem* HitTestItems(const CPoint& point);
	
protected:
	void LayoutItems();
	int m_nOffsetY;
	CString m_csSchWhat;
	CFont m_fontItem;
	_SchResultItem* m_pCurHovering;
	_SchResultItem* m_pCurSel;
	
	CTypedPtrArray<CPtrArray, _SchResultDocItem*> m_lsItems;
public:
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
};